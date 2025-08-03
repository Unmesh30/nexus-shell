#include "nexus.h"
#include "ai_config.h"
#include <time.h>

// HTTP response callback for curl
size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, http_response_t *response) {
    size_t realsize = size * nmemb;
    char *ptr = realloc(response->memory, response->size + realsize + 1);
    
    if(!ptr) {
        printf("Not enough memory (realloc returned NULL)\n");
        return 0;
    }
    
    response->memory = ptr;
    memcpy(&(response->memory[response->size]), contents, realsize);
    response->size += realsize;
    response->memory[response->size] = 0;
    
    return realsize;
}

int ai_init(void) {
    // Initialize curl for HTTP requests
    curl_global_init(CURL_GLOBAL_DEFAULT);
    
    printf(COLOR_CYAN "🤖 AI Assistant initialized with Ollama\n" COLOR_RESET);
    printf(COLOR_YELLOW "💡 Use 'ai [query]' to interact with Nexus Shell's AI\n" COLOR_RESET);
    
    return 0;
}

void ai_cleanup(void) {
    curl_global_cleanup();
}

int send_ollama_request_with_model(const char *prompt, const char *model_name, char **response) {
    CURL *curl;
    CURLcode res;
    http_response_t chunk;
    
    chunk.memory = malloc(1);
    chunk.size = 0;
    
    curl = curl_easy_init();
    if(!curl) {
        free(chunk.memory);
        return -1;
    }
    
    // Create JSON payload
    json_object *json = json_object_new_object();
    json_object *model = json_object_new_string(model_name ? model_name : "llama3.2:1b");
    json_object *prompt_obj = json_object_new_string(prompt);
    json_object *stream = json_object_new_boolean(0);
    
    json_object_object_add(json, "model", model);
    json_object_object_add(json, "prompt", prompt_obj);
    json_object_object_add(json, "stream", stream);
    
    const char *json_string = json_object_to_json_string(json);
    
    // Set curl options
    curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:11434/api/generate");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_string);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
    
    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    
    // Perform the request
    res = curl_easy_perform(curl);
    
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
        json_object_put(json);
        free(chunk.memory);
        return -1;
    }
    
    // Parse JSON response
    json_object *response_json = json_tokener_parse(chunk.memory);
    json_object *response_text;
    
    if(json_object_object_get_ex(response_json, "response", &response_text)) {
        const char *response_str = json_object_get_string(response_text);
        *response = strdup(response_str);
    } else {
        *response = strdup("Failed to parse AI response");
    }
    
    // Cleanup
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    json_object_put(json);
    json_object_put(response_json);
    free(chunk.memory);
    
    return 0;
}

ai_response_t *ai_query(const char *query, const char *context) {
    ai_response_t *ai_resp = malloc(sizeof(ai_response_t));
    
    // Enhanced prompt for shell assistance
    char enhanced_prompt[2048];
    snprintf(enhanced_prompt, sizeof(enhanced_prompt),
        "You are Nexus Shell, an intelligent shell assistant. "
        "You are integrated into a terminal shell and your job is to help users with:\n"
        "1. Explaining commands and their options\n"
        "2. Suggesting command corrections\n"
        "3. Generating code and scripts\n"
        "4. Debugging errors\n"
        "5. File operations guidance\n"
        "6. Project setup and build assistance\n\n"
        "Current context: %s\n"
        "User query: %s\n\n"
        "Provide a helpful, concise response. If suggesting commands, explain what they do.",
        context ? context : "Terminal session",
        query
    );
    
    char *response;
    if(send_ollama_request(enhanced_prompt, &response) == 0) {
        ai_resp->content = response;
        ai_resp->is_command = 0; // Default to non-command
        ai_resp->needs_confirmation = 0;
        
        // Simple heuristic to detect if response contains commands
        if(strstr(response, "sudo ") || strstr(response, "rm ") || 
           strstr(response, "git ") || strstr(response, "make ") ||
           strstr(response, "chmod ") || strstr(response, "chown ")) {
            ai_resp->needs_confirmation = 1;
        }
    } else {
        ai_resp->content = strdup("Failed to get AI response. Make sure Ollama is running.");
        ai_resp->is_command = 0;
        ai_resp->needs_confirmation = 0;
    }
    
    return ai_resp;
}

void ai_learn_command(const char *command, int success) {
    // Store command usage patterns for learning
    // This could be enhanced to improve AI suggestions over time
    time_t now = time(NULL);
    
    // For now, just log successful commands
    if(success) {
        // Could store in a file or database for persistence
        printf(COLOR_GREEN "✓ Command executed successfully\n" COLOR_RESET);
    }
}

// Backward compatibility function
int send_ollama_request(const char *prompt, char **response) {
    return send_ollama_request_with_model(prompt, "llama3.2:1b", response);
}

// Detect query type and choose best model
char* detect_query_type(const char *query) {
    if (strstr(query, "code") || strstr(query, "programming") || strstr(query, "script") || 
        strstr(query, "function") || strstr(query, "algorithm") || strstr(query, "debug")) {
        return "coding";
    }
    if (strstr(query, "math") || strstr(query, "calculate") || strstr(query, "equation") ||
        strstr(query, "formula") || strstr(query, "solve")) {
        return "math";
    }
    if (strstr(query, "build") || strstr(query, "compile") || strstr(query, "project") ||
        strstr(query, "error") || strstr(query, "fix")) {
        return "coding";
    }
    return "general";
}


// Enhanced AI query with automatic model selection
ai_response_t *ai_query_enhanced(const char *query, const char *context) {
    ai_response_t *ai_resp = malloc(sizeof(ai_response_t));
    
    // Always use Llama3.2 for all queries
    char enhanced_prompt[4096];
    snprintf(enhanced_prompt, sizeof(enhanced_prompt),
        "You are Nexus Shell, an intelligent shell assistant. "
        "You help users with terminal operations, file management, system administration, and coding.\n\n"
        "Current context: %s\n"
        "User query: %s\n\n"
        "Provide helpful, concise responses with command examples and code if relevant.",
        context ? context : "Terminal session",
        query
    );
    
    char *response;
    if(send_ollama_request_with_model(enhanced_prompt, "llama3.2:1b", &response) == 0) {
        ai_resp->content = response;
        ai_resp->is_command = 0;
        ai_resp->needs_confirmation = 0;
        
        // Enhanced command detection
        if(strstr(response, "sudo ") || strstr(response, "rm ") || 
           strstr(response, "git ") || strstr(response, "make ") ||
           strstr(response, "chmod ") || strstr(response, "chown ") ||
           strstr(response, "curl ") || strstr(response, "wget ")) {
            ai_resp->needs_confirmation = 1;
        }
    } else {
        ai_resp->content = strdup("Failed to get AI response. Make sure Ollama is running.");
        ai_resp->is_command = 0;
        ai_resp->needs_confirmation = 0;
    }
    
    return ai_resp;
}

char *ai_suggest_command(const char *partial) {
    char prompt[1024];
    snprintf(prompt, sizeof(prompt),
        "The user typed: '%s' in a shell. "
        "Suggest a complete command or fix any typos. "
        "Respond with just the corrected command, no explanation.",
        partial
    );
    
    char *response;
    if(send_ollama_request_with_model(prompt, "llama3.2:1b", &response) == 0) {
        return response;
    }
    
    return NULL;
}

// Project building AI functions
char* ai_create_project_structure(const char *description, const char *path) {
    char prompt[2048];
    snprintf(prompt, sizeof(prompt),
        "Create a complete project structure for: %s\n"
        "Target path: %s\n\n"
        "Provide:\n"
        "1. Directory structure\n"
        "2. Main files to create\n"
        "3. Build system (Makefile, package.json, etc.)\n"
        "4. Dependencies and setup instructions\n"
        "5. Basic implementation code\n\n"
        "Respond with specific file contents and shell commands to set up the project.",
        description, path
    );
    
    char *response;
    if(send_ollama_request_with_model(prompt, "llama3.2:1b", &response) == 0) {
        return response;
    }
    
    return strdup("Failed to generate project structure");
}

char* ai_debug_build_error(const char *error_output, const char *project_type) {
    char prompt[2048];
    snprintf(prompt, sizeof(prompt),
        "Debug this build error for a %s project:\n\n"
        "Error output:\n%s\n\n"
        "Provide:\n"
        "1. Root cause analysis\n"
        "2. Specific fix commands\n"
        "3. Code changes needed\n"
        "4. Prevention tips\n\n"
        "Focus on actionable solutions.",
        project_type, error_output
    );
    
    char *response;
    if(send_ollama_request_with_model(prompt, "llama3.2:1b", &response) == 0) {
        return response;
    }
    
    return strdup("Failed to debug build error");
}

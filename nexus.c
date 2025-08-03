#include "nexus.h"

// Built-in command strings
char *builtin_str[] = {
    "cd",
    "help",
    "exit",
    "history",
    "alias",
    "ai",
    "pwd",
    "env",
    "build",
    "create",
    "debug",
    "models"
};

// Function pointers for built-in commands
int (*builtin_func[])(char **) = {
    &nexus_cd,
    &nexus_help,
    &nexus_exit,
    &nexus_history,
    &nexus_alias,
    &nexus_ai,
    &nexus_pwd,
    &nexus_env,
    &nexus_build,
    &nexus_create,
    &nexus_debug,
    &nexus_models
};

// Number of built-in commands
int num_builtins = sizeof(builtin_str) / sizeof(char *);

// Global shell state
shell_state_t *shell_state = NULL;

int main(int argc, char **argv) {
    (void)argc; // Suppress unused parameter warning
    (void)argv; // Suppress unused parameter warning
    
    // Initialize the shell
    nexus_init();
    
    // Main loop
    nexus_loop();

    // Cleanup
    nexus_cleanup();

    return EXIT_SUCCESS;
}

void nexus_init(void) {
    // Allocate and initialize shell state
    shell_state = (shell_state_t *)malloc(sizeof(shell_state_t));
    shell_state->history = (char **)malloc(MAX_HISTORY * sizeof(char *));
    shell_state->history_count = 0;
    shell_state->commands = NULL;
    shell_state->command_count = 0;
    shell_state->aliases = (char **)malloc(MAX_ALIASES * sizeof(char *));
    shell_state->alias_count = 0;
    shell_state->current_dir = getcwd(NULL, 0);
    shell_state->ai_enabled = 1; // Enable AI by default
    shell_state->ai_model = "ollama"; // Default AI model

    // Initialize AI system
    ai_config_init();
    ai_init();

    // Load history
    load_history();

    // Print banner
    print_banner();
}

void nexus_cleanup(void) {
    // Save history
    save_history();

    // Cleanup AI system
    ai_cleanup();

    // Free shell state
    free(shell_state->current_dir);
    for(int i = 0; i < shell_state->history_count; i++) {
        free(shell_state->history[i]);
    }
    free(shell_state->history);
    free(shell_state->aliases);
    if(shell_state->commands) {
        free(shell_state->commands);
    }
    free(shell_state);
}

void nexus_loop(void) {
    char *line;
    char **args;
    int status;

    do {
        printf("%s", COLOR_GREEN);
        char *prompt = get_prompt();
        printf("%s", prompt);
        printf("%s", COLOR_RESET);

        line = nexus_read_line();
        if(line == NULL) continue;

        add_to_history(line);

        args = nexus_split_line(line);
        if(args != NULL) {
            status = nexus_execute(args);
            free(args);
        }

        free(line);
    } while (status);
}

char *nexus_read_line(void) {
    char *line = readline("");
    if(line && *line) {
        add_history(line);
        return line;
    }
    return NULL;
}

char **nexus_split_line(char *line) {
    int bufsize = MAX_ARGS, position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    if(!tokens) {
        fprintf(stderr, "nexus-shell: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, " \t\n");
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if(position >= bufsize) {
            bufsize += MAX_ARGS;
            tokens = realloc(tokens, bufsize * sizeof(char*));
            if(!tokens) {
                fprintf(stderr, "nexus-shell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, " \t\n");
    }
    tokens[position] = NULL;
    return tokens;
}

int nexus_execute(char **args) {
    if(args[0] == NULL) {
        // Empty command
        return 1;
    }

    for(int i = 0; i < num_builtins; i++) {
        if(strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }

    return nexus_launch(args);
}

int nexus_launch(char **args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if(pid == 0) {
        // Child process
        if(execvp(args[0], args) == -1) {
            perror("anisha");
        }
        exit(EXIT_FAILURE);
    } else if(pid < 0) {
        // Error forking
        perror("anisha");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

// Built-in command implementations 

int nexus_cd(char **args) {
    if(args[1] == NULL) {
        fprintf(stderr, "nexus-shell: expected argument to \"cd\"\n");
    } else {
        if(chdir(args[1]) != 0) {
            perror("anisha");
        }
    }
    return 1;
}

int nexus_help(char **args) {
    (void)args; // Suppress unused parameter warning
    printf("Nexus Shell, version %s\n", NEXUS_VERSION);
    printf("These shell commands are defined internally. Type 'help' to see this list.\n");
    printf("Type 'ai [query]' for AI assistance with any task.\n");

    for(int i = 0; i < num_builtins; i++) {
        printf("  %s\n", builtin_str[i]);
    }

    return 1;
}

int nexus_exit(char **args) {
    (void)args; // Suppress unused parameter warning
    return 0;
}

int nexus_history(char **args) {
    (void)args; // Suppress unused parameter warning
    for(int i = 0; i < shell_state->history_count; i++) {
        printf("%d: %s\n", i + 1, shell_state->history[i]);
    }
    return 1;
}

int nexus_alias(char **args) {
    (void)args; // Suppress unused parameter warning
    // TODO: Implement alias feature
    printf("Alias feature is not yet implemented.\n");
    return 1;
}

int nexus_ai(char **args) {
    if(!shell_state->ai_enabled) {
        printf("AI is not enabled in this shell.\n");
        return 1;
    }

    // Join args into a single query
    char query[MAX_LINE];
    memset(query, 0, sizeof(query));
    for(int i = 1; args[i] != NULL; i++) {
        strcat(query, args[i]);
        if(args[i+1] != NULL) {
            strcat(query, " ");
        }
    }

    if(strlen(query) == 0) {
        printf("Usage: ai [command]\n");
        return 1;
    }

    printf("Querying AI with: %s\n", query);
    char *ai_response;
    if(send_ollama_request(query, &ai_response) == 0) {
        printf("AI: %s", ai_response);
        free(ai_response);
    } else {
        printf("Failed to get AI response\n");
    }

    return 1;
}


int nexus_pwd(char **args) {
    (void)args; // Suppress unused parameter warning
    printf("%s\n", shell_state->current_dir);
    return 1;
}

int nexus_env(char **args) {
    (void)args; // Suppress unused parameter warning
    extern char **environ;
    for(char **env = environ; *env != 0; env++) {
        char *this_env = *env;
        printf("%s\n", this_env);
    }
    return 1;
}

// New enhanced command implementations

int nexus_build(char **args) {
    if(args[1] == NULL) {
        printf("🔨 Building current project...\n");
        // Auto-detect project and build
        char *build_output = ai_debug_build_error("Auto-building project in current directory", "auto");
        printf("%s", build_output);
        free(build_output);
    } else {
        printf("🔨 Building project: %s\n", args[1]);
        // Build specific project
        char prompt[512];
        snprintf(prompt, sizeof(prompt), "Build project at path: %s", args[1]);
        char *build_output = ai_debug_build_error(prompt, "auto");
        printf("%s", build_output);
        free(build_output);
    }
    return 1;
}

int nexus_create(char **args) {
    if(args[1] == NULL) {
        printf("Usage: create [project description]\n");
        printf("Example: create 'a Python web scraper using BeautifulSoup'\n");
        return 1;
    }
    
    // Join args into project description
    char description[MAX_LINE];
    memset(description, 0, sizeof(description));
    for(int i = 1; args[i] != NULL; i++) {
        strcat(description, args[i]);
        if(args[i+1] != NULL) {
            strcat(description, " ");
        }
    }
    
    printf("🚀 Creating project: %s\n", description);
    printf("📁 Target directory: %s\n", shell_state->current_dir);
    
    char *project_structure = ai_create_project_structure(description, shell_state->current_dir);
    printf("\n%s AI Project Structure:\n%s", COLOR_CYAN, COLOR_RESET);
    printf("%s\n", project_structure);
    
    free(project_structure);
    return 1;
}

int nexus_debug(char **args) {
    if(args[1] == NULL) {
        printf("Usage: debug [error message or 'last']\n");
        printf("Example: debug 'compilation failed with undefined reference'\n");
        return 1;
    }
    
    // Join args into error description
    char error_desc[MAX_LINE];
    memset(error_desc, 0, sizeof(error_desc));
    for(int i = 1; args[i] != NULL; i++) {
        strcat(error_desc, args[i]);
        if(args[i+1] != NULL) {
            strcat(error_desc, " ");
        }
    }
    
    printf("🐛 Debugging error: %s\n", error_desc);
    
    char *debug_output = ai_debug_build_error(error_desc, "auto");
    printf("\n%s🔍 AI Debug Analysis:%s\n", COLOR_YELLOW, COLOR_RESET);
    printf("%s\n", debug_output);
    
    free(debug_output);
    return 1;
}

int nexus_models(char **args) {
    extern ai_model_config_t ai_models[];
    extern int ai_model_count;
    extern ai_system_config_t ai_system;
    
    if(args[1] != NULL && strcmp(args[1], "switch") == 0 && args[2] != NULL) {
        printf("%s🔄 Switching to model: %s%s\n", COLOR_CYAN, args[2], COLOR_RESET);
        if(ai_switch_model(args[2]) == 0) {
            printf("%s✅ Successfully switched to model: %s%s\n", COLOR_GREEN, args[2], COLOR_RESET);
        } else {
            printf("%s❌ Model not found: %s%s\n", COLOR_RED, args[2], COLOR_RESET);
            printf("%s💡 Use 'models' command to see available models%s\n", COLOR_YELLOW, COLOR_RESET);
        }
        return 1;
    }
    
    printf("%s🤖 Available AI Models:%s\n", COLOR_CYAN, COLOR_RESET);
    printf("┌─────────────────────────────────────────────────────────────┐\n");
    printf("│ Model Name        │ Type        │ Optimized For        │\n");
    printf("├─────────────────────────────────────────────────────────────┤\n");
    
    // Display all available models
    for(int i = 0; i < ai_model_count; i++) {
        const char *current = (ai_system.current_model == &ai_models[i]) ? "✓ " : "  ";
        const char *type = "Ollama";
        char optimized[64] = "";
        
        if(ai_models[i].optimization_flags & AI_OPTIMIZATION_CODING) {
            strcat(optimized, "Coding, ");
        }
        if(ai_models[i].optimization_flags & AI_OPTIMIZATION_MATH) {
            strcat(optimized, "Math, ");
        }
        if(ai_models[i].optimization_flags == AI_OPTIMIZATION_NONE) {
            strcat(optimized, "General, ");
        }
        
        // Add performance characteristic based on model size
        if(ai_models[i].max_tokens <= 2048) {
            strcat(optimized, "Fast");
        } else {
            strcat(optimized, "Balanced");
        }
        
        printf("│ %s%-16s │ %-11s │ %-20s │\n", 
               current, ai_models[i].name, type, optimized);
        
        if(i < ai_model_count - 1) {
            printf("├─────────────────────────────────────────────────────────────┤\n");
        }
    }
    
    printf("└─────────────────────────────────────────────────────────────┘\n");
    printf("\n%s💡 Usage:%s\n", COLOR_YELLOW, COLOR_RESET);
    printf("  models              - Show this list\n");
    printf("  models switch <name> - Switch active model\n");
    
    // Display current model info
    if(ai_system.current_model) {
        printf("\n%s🎯 Current Model:%s %s (%s)\n", 
               COLOR_GREEN, COLOR_RESET, 
               ai_system.current_model->name, 
               ai_system.current_model->description);
        
        // Display optimization information
        printf("%s🔍 Optimizations:%s ", COLOR_CYAN, COLOR_RESET);
        if(ai_system.current_model->optimization_flags & AI_OPTIMIZATION_CODING) {
            printf("%sCoding%s ", COLOR_GREEN, COLOR_RESET);
        }
        if(ai_system.current_model->optimization_flags & AI_OPTIMIZATION_MATH) {
            printf("%sMath%s ", COLOR_GREEN, COLOR_RESET);
        }
        if(ai_system.current_model->optimization_flags == AI_OPTIMIZATION_NONE) {
            printf("%sGeneral Purpose%s ", COLOR_YELLOW, COLOR_RESET);
        }
        printf("\n");
    }
    
    return 1;
}

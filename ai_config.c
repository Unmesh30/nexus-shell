#include "ai_config.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// Define the available AI models
ai_model_config_t ai_models[] = {
    {
        "llama3.2:1b",
        "Llama 3.2 1B - Fast, lightweight model for general use",
        AI_PROVIDER_OLLAMA,
        "http://localhost:11434/api/generate",
        0,
        4096,
        0.7,
        AI_OPTIMIZATION_NONE
    },
    {
        "phi3:mini",
        "Phi-3 Mini 3.8B - Balanced model with good coding abilities",
        AI_PROVIDER_OLLAMA,
        "http://localhost:11434/api/generate",
        1,
        4096,
        0.7,
        AI_OPTIMIZATION_CODING
    },
    {
        "gemma:2b",
        "Gemma 2B - Lightweight model optimized for mathematics",
        AI_PROVIDER_OLLAMA,
        "http://localhost:11434/api/generate",
        2,
        4096,
        0.7,
        AI_OPTIMIZATION_MATH
    },
    {
        "tinyllama:1.1b",
        "TinyLlama 1.1B - Very lightweight model for constrained systems",
        AI_PROVIDER_OLLAMA,
        "http://localhost:11434/api/generate",
        3,
        2048,
        0.7,
        AI_OPTIMIZATION_NONE
    }
};

int ai_model_count = sizeof(ai_models) / sizeof(ai_models[0]);
ai_system_config_t ai_system;

int ai_config_init(void) {
    // Initialize AI system configuration
    ai_system.current_model = &ai_models[0];  // Default to first model (llama3.2:1b)
    ai_system.fallback_model = &ai_models[0]; // First model is fallback
    ai_system.model_count = ai_model_count;
    ai_system.available_models = ai_models;  // This is an array, not a pointer to pointer
    ai_system.online_mode = 0; // Offline by default
    ai_system.api_key = getenv("OPENAI_API_KEY") ? strdup(getenv("OPENAI_API_KEY")) : NULL;
    
    printf("AI system initialized with %d models suitable for 8GB MacBook Pro\n", ai_model_count);
    printf("Default model: %s\n", ai_system.current_model->name);
    
    return 0;
}

void ai_config_cleanup(void) {
    if (ai_system.api_key) {
        free(ai_system.api_key);
    }
}

int ai_switch_model(const char *model_name) {
    for (int i = 0; i < ai_model_count; i++) {
        if (strcmp(ai_models[i].name, model_name) == 0) {
            ai_system.current_model = &ai_models[i];
            printf("Switched to model: %s\n", ai_models[i].name);
            return 0;
        }
    }
    fprintf(stderr, "Model not found: %s\n", model_name);
    return -1;
}

int ai_toggle_online_mode(void) {
    ai_system.online_mode = !ai_system.online_mode;
    return ai_system.online_mode;
}

ai_model_config_t* ai_get_best_model_for_task(int task_flags) {
    // Find a model optimized for the specific task
    for (int i = 0; i < ai_system.model_count; i++) {
        if (ai_models[i].optimization_flags & task_flags) {
            printf("Selected %s for task with flags %d\n", 
                   ai_models[i].name, task_flags);
            return &ai_models[i];
        }
    }
    
    // If no specialized model found, return current model
    printf("No specialized model found for task flags %d, using %s\n", 
           task_flags, ai_system.current_model->name);
    return ai_system.current_model;
}

#ifndef AI_CONFIG_H
#define AI_CONFIG_H

// AI Provider types
typedef enum {
    AI_PROVIDER_OLLAMA,
    AI_PROVIDER_OPENAI,
    AI_PROVIDER_ANTHROPIC,
    AI_PROVIDER_GROQ
} ai_provider_t;

// AI Optimization flags
#define AI_OPTIMIZATION_NONE  0
#define AI_OPTIMIZATION_CODING (1 << 0)
#define AI_OPTIMIZATION_MATH   (1 << 1)

// AI Model configurations
typedef struct {
    char *name;
    char *description;
    ai_provider_t provider;
    char *endpoint;
    int id;
    int max_tokens;
    float temperature;
    int optimization_flags;
} ai_model_config_t;

// AI system configuration
typedef struct {
    ai_model_config_t *current_model;
    ai_model_config_t *fallback_model;
    ai_model_config_t *available_models; // This is an array, not a pointer to pointer
    int model_count;
    int online_mode;
    char *api_key;
} ai_system_config_t;

// Available models
extern ai_model_config_t ai_models[];
extern int ai_model_count;

// Function declarations
int ai_config_init(void);
void ai_config_cleanup(void);
int ai_switch_model(const char *model_name);
int ai_toggle_online_mode(void);
ai_model_config_t* ai_get_best_model_for_task(int task_flags);

#endif // AI_CONFIG_H

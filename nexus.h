#ifndef NEXUS_H
#define NEXUS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <curl/curl.h>
#include <json-c/json.h>
#include <pthread.h>
#include "ai_config.h"

#define MAX_LINE 1024
#define MAX_ARGS 64
#define MAX_HISTORY 1000
#define MAX_ALIASES 100
#define NEXUS_VERSION "1.0.0"

// Color codes for terminal output
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"
#define COLOR_BOLD    "\033[1m"

// AI Response structure
typedef struct {
    char *content;
    int is_command;
    int needs_confirmation;
} ai_response_t;

// Command structure
typedef struct {
    char *name;
    char *description;
    int usage_count;
    time_t last_used;
} command_info_t;

// Shell state structure
typedef struct {
    char *current_dir;
    char **history;
    int history_count;
    command_info_t *commands;
    int command_count;
    char **aliases;
    int alias_count;
    int ai_enabled;
    char *ai_model;
} shell_state_t;

// HTTP response structure for AI requests
typedef struct {
    char *memory;
    size_t size;
} http_response_t;

// Function declarations
void nexus_init(void);
void nexus_cleanup(void);
void nexus_loop(void);
char *nexus_read_line(void);
char **nexus_split_line(char *line);
int nexus_execute(char **args);
int nexus_launch(char **args);

// Built-in commands
int nexus_cd(char **args);
int nexus_help(char **args);
int nexus_exit(char **args);
int nexus_history(char **args);
int nexus_alias(char **args);
int nexus_ai(char **args);
int nexus_pwd(char **args);
int nexus_env(char **args);
int nexus_build(char **args);
int nexus_create(char **args);
int nexus_debug(char **args);
int nexus_models(char **args);

// AI functions
int ai_init(void);
ai_response_t *ai_query(const char *query, const char *context);
void ai_learn_command(const char *command, int success);
char *ai_suggest_command(const char *partial);
void ai_cleanup(void);

// HTTP functions for AI communication
size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, http_response_t *response);
int send_ollama_request(const char *prompt, char **response);
int send_ollama_request_with_model(const char *prompt, const char *model_name, char **response);

// Enhanced AI functions
ai_response_t *ai_query_enhanced(const char *query, const char *context);
char* ai_create_project_structure(const char *description, const char *path);
char* ai_debug_build_error(const char *error_output, const char *project_type);
char* detect_query_type(const char *query);

// Utility functions
void add_to_history(const char *command);
void save_history(void);
void load_history(void);
void learn_from_command(const char *command, int success);
char *get_prompt(void);
void print_banner(void);
int is_builtin(char *command);

// Global variables
extern shell_state_t *shell_state;
extern char *builtin_str[];
extern int (*builtin_func[])(char **);
extern int num_builtins;

#endif // NEXUS_H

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
    "env"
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
    &nexus_env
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
    ai_response_t *ai_resp = ai_query_enhanced(query, shell_state->current_dir);
    if(ai_resp) {
        printf("AI: %s", ai_resp->content);
        free(ai_resp->content);
        free(ai_resp);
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



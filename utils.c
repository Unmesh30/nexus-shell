#include "nexus.h"

void add_to_history(const char *command) {
    if(shell_state->history_count < MAX_HISTORY) {
        shell_state->history[shell_state->history_count] = strdup(command);
        shell_state->history_count++;
    } else {
        // Remove oldest entry and shift
        free(shell_state->history[0]);
        for(int i = 0; i < MAX_HISTORY - 1; i++) {
            shell_state->history[i] = shell_state->history[i + 1];
        }
        shell_state->history[MAX_HISTORY - 1] = strdup(command);
    }
}

void save_history(void) {
    char *home = getenv("HOME");
    if(!home) return;
    
    char history_file[512];
    snprintf(history_file, sizeof(history_file), "%s/.nexus_history", home);
    
    FILE *fp = fopen(history_file, "w");
    if(!fp) return;
    
    for(int i = 0; i < shell_state->history_count; i++) {
        fprintf(fp, "%s\n", shell_state->history[i]);
    }
    
    fclose(fp);
}

void load_history(void) {
    char *home = getenv("HOME");
    if(!home) return;
    
    char history_file[512];
    snprintf(history_file, sizeof(history_file), "%s/.nexus_history", home);
    
    FILE *fp = fopen(history_file, "r");
    if(!fp) return;
    
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), fp) && shell_state->history_count < MAX_HISTORY) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;
        shell_state->history[shell_state->history_count] = strdup(line);
        shell_state->history_count++;
    }
    
    fclose(fp);
}

void learn_from_command(const char *command, int success) {
    // Update shell state with command usage
    // This could be expanded for better AI learning
    if(success) {
        ai_learn_command(command, 1);
    }
}

char *get_prompt(void) {
    static char prompt[512];
    char *user = getenv("USER");
    char hostname[256];
    gethostname(hostname, sizeof(hostname));
    
    // Update current directory
    free(shell_state->current_dir);
    shell_state->current_dir = getcwd(NULL, 0);
    
    // Get basename of current directory
    char *basename_dir = strrchr(shell_state->current_dir, '/');
    if(basename_dir) {
        basename_dir++;
    } else {
        basename_dir = shell_state->current_dir;
    }
    
    // Get current AI model for display
    extern ai_system_config_t ai_system;
    const char *current_model = "llama3.2:1b"; // default
    const char *model_icon = "⚡"; // default icon
    
    if(ai_system.current_model) {
        current_model = ai_system.current_model->name;
        if(strstr(current_model, "deepseek")) {
            model_icon = "🔥";
        } else if(strstr(current_model, "qwen")) {
            model_icon = "🧮";
        }
    }
    
    snprintf(prompt, sizeof(prompt), 
        "%s%s %s🤖 %s@%s:%s$ %s", 
        COLOR_BOLD,
        model_icon,
        COLOR_GREEN,
        user ? user : "nexus",
        hostname,
        basename_dir,
        COLOR_RESET
    );
    
    return prompt;
}

void print_banner(void) {
    printf("%s", COLOR_CYAN);
    printf("\n");
    printf("    ╔═══════════════════════════════════════╗\n");
    printf("    ║            NEXUS SHELL                ║\n");
    printf("    ║        AI-Powered Terminal            ║\n");
    printf("    ║            Version %s             ║\n", NEXUS_VERSION);
    printf("    ╚═══════════════════════════════════════╝\n");
    printf("\n");
    printf("%s", COLOR_RESET);
    
    printf("%s", COLOR_YELLOW);
    printf("🚀 Welcome to Nexus Shell - Your AI-powered shell!\n");
    printf("💡 Type 'help' for available commands\n");
    printf("🤖 Type 'ai [query]' to interact with AI assistant\n");
    printf("⚡ Ready for commands!\n");
    printf("%s\n", COLOR_RESET);
}

int is_builtin(char *command) {
    for(int i = 0; i < num_builtins; i++) {
        if(strcmp(command, builtin_str[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

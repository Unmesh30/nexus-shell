#include "anisha.h"
#include <termios.h>

// Terminal control functions
void enable_raw_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disable_raw_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag |= (ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void clear_screen() {
    printf("\033[2J\033[H");
}

void move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

void hide_cursor() {
    printf("\033[?25l");
}

void show_cursor() {
    printf("\033[?25h");
}

int show_model_selector_gui() {
    extern ai_system_config_t ai_system;
    extern ai_model_config_t ai_models[];
    extern int ai_model_count;
    
    int selected = 0;
    int current_model_index = 0;
    
    // Find current model index
    for(int i = 0; i < ai_model_count; i++) {
        if(ai_system.current_model && strcmp(ai_models[i].name, ai_system.current_model->name) == 0) {
            current_model_index = i;
            selected = i;
            break;
        }
    }
    
    enable_raw_mode();
    hide_cursor();
    
    while(1) {
        clear_screen();
        
        // Header
        printf("%s", COLOR_CYAN);
        printf("╔══════════════════════════════════════════════════════════════╗\n");
        printf("║                    🤖 ANISHA MODEL SELECTOR                  ║\n");
        printf("╠══════════════════════════════════════════════════════════════╣\n");
        printf("%s", COLOR_RESET);
        
        // Instructions
        printf("%s", COLOR_YELLOW);
        printf("║  Use ↑/↓ arrows to navigate, ENTER to select, ESC to cancel ║\n");
        printf("%s", COLOR_CYAN);
        printf("╠══════════════════════════════════════════════════════════════╣\n");
        printf("%s", COLOR_RESET);
        
        // Model list
        for(int i = 0; i < ai_model_count; i++) {
            const char* icon = "⚡";
            const char* color = COLOR_WHITE;
            
            if(strstr(ai_models[i].name, "deepseek")) {
                icon = "🔥";
                color = COLOR_RED;
            } else if(strstr(ai_models[i].name, "qwen")) {
                icon = "🧮";
                color = COLOR_BLUE;
            }
            
            if(i == selected) {
                printf("%s%s", COLOR_BOLD, COLOR_GREEN);
                printf("║ ► %s %-20s %s%s", icon, ai_models[i].name, 
                       (i == current_model_index) ? "(CURRENT) " : "          ",
                       COLOR_RESET);
            } else {
                printf("║   %s %-20s %s          ", icon, ai_models[i].name,
                       (i == current_model_index) ? "(CURRENT) " : "");
            }
            
            printf("%s", COLOR_RESET);
            printf("║\n");
            
            // Description line
            if(i == selected) {
                printf("%s%s", COLOR_BOLD, COLOR_YELLOW);
                printf("║   📝 %-52s ║\n", ai_models[i].description);
                printf("%s", COLOR_RESET);
            } else {
                printf("║      %-52s ║\n", ai_models[i].description);
            }
            
            if(i < ai_model_count - 1) {
                printf("║                                                              ║\n");
            }
        }
        
        printf("%s", COLOR_CYAN);
        printf("╚══════════════════════════════════════════════════════════════╝\n");
        printf("%s", COLOR_RESET);
        
        // Performance info
        printf("\n%s💡 Performance Tips:%s\n", COLOR_YELLOW, COLOR_RESET);
        printf("   🔥 DeepSeek: Best for coding, debugging, and complex programming\n");
        printf("   🧮 Qwen2.5: Excellent for mathematics and advanced algorithms\n");
        printf("   ⚡ Llama3.2: Fastest for general queries and quick responses\n");
        
        // Get user input
        char c = getchar();
        
        switch(c) {
            case 27: // ESC key
                {
                    char next1 = getchar();
                    if(next1 == '[') {
                        char next2 = getchar();
                        switch(next2) {
                            case 'A': // Up arrow
                                selected = (selected - 1 + ai_model_count) % ai_model_count;
                                break;
                            case 'B': // Down arrow
                                selected = (selected + 1) % ai_model_count;
                                break;
                        }
                    } else {
                        // ESC pressed (cancel)
                        disable_raw_mode();
                        show_cursor();
                        clear_screen();
                        return -1;
                    }
                }
                break;
            case '\n': // Enter key
            case '\r':
                disable_raw_mode();
                show_cursor();
                clear_screen();
                return selected;
            case 'q':
            case 'Q':
                disable_raw_mode();
                show_cursor();
                clear_screen();
                return -1;
        }
    }
}

int anisha_model_gui(char **args) {
    (void)args; // Suppress unused parameter warning
    
    printf("%s🤖 Opening Model Selector GUI...%s\n", COLOR_CYAN, COLOR_RESET);
    
    int selected_model = show_model_selector_gui();
    
    if(selected_model == -1) {
        printf("%s❌ Model selection cancelled.%s\n", COLOR_RED, COLOR_RESET);
        return 1;
    }
    
    extern ai_model_config_t ai_models[];
    extern ai_system_config_t ai_system;
    
    // Switch to selected model
    ai_system.current_model = &ai_models[selected_model];
    
    printf("%s✅ Model switched to: %s%s\n", COLOR_GREEN, ai_models[selected_model].name, COLOR_RESET);
    printf("%s📝 Description: %s%s\n", COLOR_YELLOW, ai_models[selected_model].description, COLOR_RESET);
    
    // Show capabilities
    if(ai_models[selected_model].is_coding_optimized) {
        printf("%s🔧 Optimized for coding and debugging%s\n", COLOR_BLUE, COLOR_RESET);
    }
    if(ai_models[selected_model].is_math_optimized) {
        printf("%s🧮 Optimized for mathematics and calculations%s\n", COLOR_MAGENTA, COLOR_RESET);
    }
    
    return 1;
}

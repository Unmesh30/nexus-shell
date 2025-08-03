CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -I/opt/homebrew/include -I/opt/homebrew/opt/curl/include -I/opt/homebrew/opt/readline/include
LDFLAGS = -L/opt/homebrew/lib -L/opt/homebrew/opt/curl/lib -L/opt/homebrew/opt/readline/lib
LIBS = -lreadline -lcurl -ljson-c -lpthread
TARGET = nexus-shell
SOURCES = nexus.c ai.c utils.c ai_config.c
OBJECTS = $(SOURCES:.c=.o)

# Installation directories
PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

# Default target
all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $(TARGET) $(LIBS)

# Build object files
%.o: %.c nexus.h
	$(CC) $(CFLAGS) -c $< -o $@

# Install the shell
install: $(TARGET)
	@echo "Installing Nexus Shell to $(BINDIR)..."
	@sudo cp $(TARGET) $(BINDIR)/
	@sudo chmod +x $(BINDIR)/$(TARGET)
	@echo "Nexus Shell installed successfully!"
	@echo "You can now run 'nexus-shell' from anywhere."

# Uninstall the shell
uninstall:
	@echo "Removing Nexus Shell from $(BINDIR)..."
	@sudo rm -f $(BINDIR)/$(TARGET)
	@echo "Nexus Shell uninstalled successfully!"

# Clean build files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Check dependencies
deps-check:
	@echo "Checking dependencies..."
	@which gcc > /dev/null || (echo "❌ GCC not found. Install with: xcode-select --install" && exit 1)
	@echo "✅ GCC found"
	@PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:/opt/homebrew/opt/curl/lib/pkgconfig" pkg-config --exists libcurl || (echo "❌ libcurl not found. Install with: brew install curl" && exit 1)
	@echo "✅ libcurl found"
	@PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig" pkg-config --exists json-c || (echo "❌ json-c not found. Install with: brew install json-c" && exit 1)
	@echo "✅ json-c found"
	@test -f /usr/local/lib/libreadline.dylib || test -f /opt/homebrew/opt/readline/lib/libreadline.dylib || (echo "❌ readline not found. Install with: brew install readline" && exit 1)
	@echo "✅ readline found"
	@echo "All dependencies satisfied!"

# Install dependencies on macOS
deps-install:
	@echo "Installing dependencies with Homebrew..."
	@which brew > /dev/null || (echo "❌ Homebrew not found. Install from https://brew.sh" && exit 1)
	brew install curl json-c readline
	@echo "Dependencies installed!"

# Setup Ollama and download optimal model for M1 Mac
setup-ai:
	@echo "Setting up AI components..."
	@which ollama > /dev/null || (echo "Installing Ollama..." && curl -fsSL https://ollama.ai/install.sh | sh)
	@echo "Starting Ollama service..."
	@ollama serve > /dev/null 2>&1 &
	@sleep 3
	@echo "Downloading optimal model for M1 Mac (llama3.2:1b - lightweight and fast)..."
	@ollama pull llama3.2:1b
	@echo "🤖 AI setup complete! Using llama3.2:1b for optimal M1 performance."

# Alternative: Setup with CodeLlama for coding tasks
setup-ai-code:
	@echo "Setting up AI with CodeLlama for enhanced coding assistance..."
	@which ollama > /dev/null || (echo "Installing Ollama..." && curl -fsSL https://ollama.ai/install.sh | sh)
	@ollama serve > /dev/null 2>&1 &
	@sleep 3
	@echo "Downloading CodeLlama 7B (optimized for coding)..."
	@ollama pull codellama:7b
	@echo "🤖 CodeLlama setup complete!"

# Test the build
test: $(TARGET)
	@echo "Running basic tests..."
	@echo "help" | ./$(TARGET) || true
	@echo "Tests completed!"

# Full setup: dependencies + build + AI
setup: deps-install setup-ai all
	@echo ""
	@echo "🎉 Nexus Shell setup complete!"
	@echo "To use Nexus Shell:"
	@echo "  1. Run: ./nexus-shell"
	@echo "  2. Or install globally: make install"
	@echo ""
	@echo "AI Commands:"
	@echo "  ai help me with git commands"
	@echo "  ai how do I compile a C program"
	@echo "  ai explain this error message"
	@echo ""

# Development: build and run
dev: $(TARGET)
	./$(TARGET)

# Create alias for easy access
create-alias:
	@echo "Creating alias for Nexus Shell..."
	@echo "alias nexus-shell='$(PWD)/$(TARGET)'" >> ~/.zshrc
	@echo "Alias created! Restart your terminal or run: source ~/.zshrc"

.PHONY: all clean install uninstall deps-check deps-install setup-ai setup-ai-code test setup dev create-alias

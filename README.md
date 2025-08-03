# Nexus Shell 🚀

<div align="center">
  <img src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExZ3hpZ3pyd2Q1d2t6c2l6cTJtYjVqY2JvZ3Z6ZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZzZg/g/pax/25/giphy.gif" alt="Nexus Shell Demo" width="600"/>
</div>

A modern, AI-enhanced command-line shell built in C that integrates large language models directly into your terminal experience. Nexus Shell combines the power of traditional Unix shells with intelligent AI assistance for programming, system administration, and command-line tasks.

---

## ✨ Key Features

### 🔧 **Full Unix Shell Compatibility**
- Complete shell functionality with command execution, I/O redirection, and process management
- Command history with persistent storage
- Built-in commands: `cd`, `pwd`, `help`, `exit`, `history`, and more
- Standard Unix command support (`ls`, `grep`, `find`, etc.)

### 🤖 **Integrated AI Assistant**
- **Simple AI Queries**: `ai explain tar command`
- **Code Generation**: `ai write a python script to sort files`
- **Debugging Help**: `ai why am I getting segmentation fault?`
- **System Administration**: `ai how to configure nginx reverse proxy`

### 🏠 **Local & Private**
- Powered by Ollama for complete local execution
- No data sent to external servers
- Optimized for `llama3.2:1b` - fast and lightweight
- Works offline once models are downloaded

### ⚡ **High Performance**
- Written entirely in C for maximum speed
- Minimal memory footprint
- Efficient model selection based on system resources
- Color-coded interface with professional aesthetics

---

## 🛠️ Technologies Used

*   **C**: Core language for the shell implementation.
*   **Ollama**: For local AI model execution.
*   **readline**: For command history and line editing.
*   **libcurl**: For making HTTP requests to the Ollama API.
*   **json-c**: For parsing JSON responses from the Ollama API.
*   **Makefile**: For build automation.

---

## 🚀 Quick Start

### Prerequisites
- **macOS** (optimized for macOS with Homebrew)
- **GCC** (Install with: `xcode-select --install`)
- **Homebrew** (Install from: [brew.sh](https://brew.sh))

### One-Command Setup
```bash
git clone https://github.com/Unmesh30/nexus-shell.git
cd nexus-shell
make setup
```

This will:
1. Install all dependencies (`curl`, `json-c`, `readline`)
2. Set up Ollama and download the AI model
3. Build Nexus Shell
4. Ready to use!

### Manual Installation
```bash
# 1. Install dependencies
make deps-install

# 2. Setup AI components
make setup-ai

# 3. Build the shell
make all

# 4. Run Nexus Shell
./nexus-shell
```

### Global Installation
```bash
make install
# Now you can run 'nexus-shell' from anywhere!
```

---

## 💡 Usage Examples

### Basic Shell Operations
```bash
🤖 user@hostname:nexus-shell$ ls -la
🤖 user@hostname:nexus-shell$ cd /path/to/project
🤖 user@hostname:nexus-shell$ pwd
```

### AI Assistant
```bash
# Get command explanations
🤖 user@hostname:nexus-shell$ ai explain the find command with examples

# Generate code
🤖 user@hostname:nexus-shell$ ai write a bash script to backup my home directory

# Debug issues
🤖 user@hostname:nexus-shell$ ai my python script crashes with ImportError

# System administration
🤖 user@hostname:nexus-shell$ ai how to check disk usage on macOS
```

### Available Commands
- `help` - Show available commands
- `ai [query]` - Ask the AI assistant
- `history` - Show command history
- `models` - List available AI models
- `exit` - Exit Nexus Shell

---

## 🏗️ Project Structure

```
nexus-shell/
├── nexus.c           # Core shell implementation
├── nexus.h           # Header file with data structures
├── ai.c              # AI integration with Ollama
├── ai_config.c       # AI model configuration
├── utils.c           # Utility functions (history, prompt)
├── Makefile          # Build and installation automation
├── README.md         # This file
└── LICENSE           # Project license
```

---

## 🛠️ Development

### Building for Development
```bash
make dev  # Build and run immediately
```

### Clean Build
```bash
make clean && make all
```

### Available Make Targets
- `make all` - Build Nexus Shell
- `make install` - Install globally
- `make clean` - Clean build files
- `make setup` - Complete setup (deps + AI + build)
- `make deps-install` - Install dependencies
- `make setup-ai` - Setup AI models
- `make uninstall` - Remove global installation

---

## 🎯 AI Model Configuration

Nexus Shell automatically selects the best model for your system:

| System RAM | Selected Model | Purpose |
|------------|----------------|---------|
| ≤ 4GB | `tinyllama:1.1b` | Ultra-lightweight |
| ≤ 8GB | `llama3.2:1b` | Balanced (default) |
| > 8GB | `phi3:mini` | Enhanced coding |

### Manual Model Selection
You can manually specify which model to use by configuring Ollama:
```bash
# Download and use specific models
ollama pull phi3:mini
ollama pull tinyllama:1.1b

# Set default model in AI configuration
ai models  # List available models
```

---

## 🔧 Advanced Features

### AI Model Switching
Switch between different AI models for different tasks:
```bash
# Use lightweight model for simple queries
🤖 user@hostname:nexus-shell$ ai models list

# Get help with complex coding tasks
🤖 user@hostname:nexus-shell$ ai help me optimize this algorithm

# System administration assistance
🤖 user@hostname:nexus-shell$ ai show me network troubleshooting steps
```

### Command History & Shortcuts
```bash
# View command history
🤖 user@hostname:nexus-shell$ history

# Use previous AI queries
🤖 user@hostname:nexus-shell$ ai !ai  # Repeat last AI command
```

---

## 🚨 Troubleshooting

### Common Issues

**1. Ollama Connection Error**
```bash
# Start Ollama service
ollama serve

# Check if model exists
ollama list
```

**2. Permission Denied**
```bash
# Fix executable permissions
chmod +x nexus-shell
```

**3. Dependencies Missing**
```bash
# Reinstall dependencies
make deps-install
```

**4. AI Model Not Found**
```bash
# Download default model
ollama pull llama3.2:1b
```

### Getting Help
- Use `help` command within Nexus Shell
- Check build with `make deps-check`
- Verify AI setup with `ai test connection`

---

## 📊 Performance & Requirements

### System Requirements
- **OS**: macOS 10.15+ (optimized)
- **RAM**: 4GB minimum, 8GB recommended
- **Storage**: 2GB for models
- **Network**: Required for initial model download

### Performance Metrics
- **Startup time**: < 2 seconds
- **AI response**: 1-5 seconds (depending on model)
- **Memory usage**: 50-200MB (depending on model)
- **CPU usage**: Minimal when idle

---

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a pull request.

### Development Setup
```bash
git clone https://github.com/Unmesh30/nexus-shell.git
cd nexus-shell
make setup
make dev
```

### Code Style
- Follow C99 standard
- Use descriptive variable names
- Comment complex logic
- Test with `make clean && make all`

---

## 📄 License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

---

## 🎉 Why Nexus Shell?

- **🔒 Privacy-First**: All AI processing happens locally
- **⚡ Performance**: C-based implementation for speed
- **🤖 Intelligence**: Integrated AI assistance for development and system tasks
- **🛠️ Professional**: Built for developers and system administrators
- **🔧 Extensible**: Modular design for easy customization
- **📱 Modern**: Contemporary interface with classic Unix power

---

*Nexus Shell - Where traditional shell meets modern AI.* 🚀

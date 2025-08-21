# Auto-Interviewing Console Application

A C++ console application that provides an AI-powered interview experience with automated question generation, answer verification, feedback, and scoring.

## Features

### 🤖 AI-Powered Features
- **Question Generation**: Automatically generates relevant technical interview questions
- **Answer Verification**: AI-powered verification of user answers with detailed feedback
- **Intelligent Scoring**: Automated scoring system (1-10 scale) based on answer quality
- **Constructive Feedback**: Detailed feedback to help improve interview skills

### 📊 Enhanced Analytics
- **Detailed Summary**: Comprehensive performance analysis with category and difficulty breakdown
- **Quick Summary**: Instant overview of interview performance
- **Performance Tracking**: Track scores by question category and difficulty level
- **Grade Assessment**: Overall performance evaluation with actionable insights

### 🎯 Interview Categories
- **Object-Oriented Programming (OOP)**: Classes, objects, polymorphism, inheritance
- **Memory Management**: Stack vs heap, garbage collection, memory allocation
- **Design Patterns**: Dependency injection, singleton patterns, architectural concepts
- **Web Development**: REST APIs, GraphQL, modern web technologies
- **Algorithms & Data Structures**: Time complexity, search algorithms, data structures

## Demo Mode

The application includes a **Demo Mode** that works without requiring a large language model:
- 5 pre-loaded technical questions covering various topics
- Intelligent answer analysis based on keyword detection
- Realistic scoring and feedback system
- Full summary functionality

## Requirements

### System Requirements
- **OS**: Windows 10/11, Linux, or macOS
- **Compiler**: C++17 compatible compiler (MSVC, GCC, Clang)
- **Build System**: CMake 3.16 or higher
- **Memory**: 4GB RAM minimum (8GB recommended)

### Dependencies
- **llama.cpp**: Included as submodule for AI functionality
- **CMake**: For build configuration
- **C++17 Standard Library**: For core functionality

## Installation & Build

### Prerequisites
1. Install CMake (3.16 or higher)
2. Install a C++17 compatible compiler
3. Clone the repository with submodules

### Build Instructions

```bash
# Clone the repository with submodules
git clone --recursive https://github.com/yourusername/Auto-interviewing.git
cd Auto-interviewing

# Create build directory
mkdir build_console
cd build_console

# Configure with CMake
cmake ..

# Build the application
cmake --build . --config Release
```

### Running the Application

```bash
# Navigate to build directory
cd build_console/Release

# Run the application
./auto_interviewing_console.exe
```

## Usage

### Starting the Interview
1. Launch the application
2. The system will attempt to load an AI model
3. If no model is available, it will run in **Demo Mode**

### Answering Questions
1. Read the presented question
2. Type your answer in the console
3. Press Enter to submit
4. Review AI verification and feedback
5. See your score (1-10 scale)

### Navigation Options
- **Option 1**: Next question
- **Option 2**: Previous question  
- **Option 3**: Show detailed summary
- **Option 4**: Show quick summary
- **Option 5**: Exit application

### Demo Mode Questions
The application includes 5 pre-loaded questions:
1. **OOP**: Difference between class and object
2. **OOP**: Polymorphism concepts
3. **Memory Management**: Stack vs heap memory
4. **Memory Management**: Garbage collection in Java
5. **Design Patterns**: Dependency injection

## AI Model Integration

### Using with Real AI Model
To use the full AI capabilities:
1. Download a GGUF format model (e.g., Llama-2-7B-Chat)
2. Place the model file in the `models/` directory
3. Update the model path in `src/main_console.cpp`
4. Rebuild the application

### Model Requirements
- **Format**: GGUF (recommended)
- **Size**: 7B parameters or smaller for reasonable performance
- **Type**: Chat-tuned models work best for interview questions

## Project Structure

```
Auto-interviewing/
├── src/
│   ├── main_console.cpp      # Main application source
│   └── main.cpp              # Original Qt GUI version
├── llama.cpp/                # AI library (submodule)
├── models/                   # Model files directory
├── build_console/           # Build output directory
├── CMakeLists.txt           # Main build configuration
├── .gitignore              # Git ignore rules
└── README.md               # This file
```

## Features in Detail

### AI Verification System
- Analyzes answer completeness and accuracy
- Provides specific feedback on technical concepts
- Uses keyword detection for demo mode
- Supports full LLM integration for advanced analysis

### Scoring Algorithm
- **Length-based scoring**: Considers answer detail level
- **Keyword recognition**: Identifies relevant technical terms
- **Content analysis**: Evaluates answer quality and completeness
- **Adaptive scoring**: Adjusts based on question difficulty

### Summary Reports
- **Detailed Summary**: Complete breakdown with category analysis
- **Quick Summary**: Essential statistics and overall score
- **Performance Metrics**: Average scores by category and difficulty
- **Grade Assessment**: Overall performance evaluation

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- **llama.cpp**: For providing the AI inference library
- **CMake**: For the build system
- **C++ Community**: For best practices and standards

## Support

For issues and questions:
1. Check the existing issues in the repository
2. Create a new issue with detailed description
3. Include system information and error messages

## Roadmap

- [ ] GUI version with Qt
- [ ] Support for more AI models
- [ ] Custom question sets
- [ ] Export results to PDF
- [ ] Multi-language support
- [ ] Interview practice modes
- [ ] Performance analytics dashboard

---

**Note**: This application is designed for educational and practice purposes. The AI feedback should be used as a learning tool, not as a definitive assessment of interview performance. 
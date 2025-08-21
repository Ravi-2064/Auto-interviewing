# Auto-Interviewing Desktop App (C++/Llama.cpp)

## Overview
This is a C++ desktop application that runs full interview rounds using a local LLM (Llama.cpp). No internet or external APIs required.

## Features
- Local LLM inference (Llama.cpp)
- Multi-round interview simulation
- Desktop UI (Qt recommended)
- All data and models run locally

## Setup

### 1. Clone Llama.cpp
```
git clone https://github.com/ggerganov/llama.cpp.git
```

### 2. Build Llama.cpp as a library
```
cd llama.cpp
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### 3. Integrate Llama.cpp into your C++ project
- Add `llama.cpp` as a submodule or copy the built library and headers.
- Link against the llama library in your CMakeLists.txt or build system.

### 4. Download a Llama model
- Place your model (e.g., `ggml-model-q4_0.bin`) in a `models/` directory.

### 5. Build and Run the App
- Build your C++ app (see `CMakeLists.txt` for example).
- Run the executable. The app will use the local Llama model for all AI tasks.

## Example Llama.cpp Usage (C++)
```cpp
#include "llama.h"

llama_model *model = llama_load_model_from_file("models/ggml-model-q4_0.bin", params);
llama_context *ctx = llama_new_context_with_model(model, ctx_params);
// ...
```

## Requirements
- C++17 or later
- CMake
- Qt (for UI)
- Llama.cpp

---

For more details, see the [llama.cpp repo](https://github.com/ggerganov/llama.cpp). 
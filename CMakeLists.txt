





cmake_minimum_required(VERSION 3.16)
project(AutoInterviewingConsole LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add Llama.cpp as a subdirectory
set(BUILD_SHARED_LIBS OFF)
add_subdirectory(llama.cpp)

# Console app source
add_executable(auto_interviewing_console
    src/main_console.cpp
)

target_include_directories(auto_interviewing_console PRIVATE llama.cpp)
target_link_libraries(auto_interviewing_console PRIVATE llama)

if(MSVC)
    target_compile_options(auto_interviewing_console PRIVATE /Zc:__cplusplus)
endif()
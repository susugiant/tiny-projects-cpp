cmake_minimum_required(VERSION 3.10)
project(LinearSystem)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Source files
set(SOURCES
    src/Vector.cpp
    src/Matrix.cpp
    src/LinearSystem.cpp
    src/PosSymLinSystem.cpp
    src/LinearRegression.cpp
    main.cpp
)

# Add executable
add_executable(linear_system_solver ${SOURCES})

# Set output directory
set_target_properties(linear_system_solver PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ====================================================================
# ĐOẠN THÊM VÀO: Bật cảnh báo để phát hiện code vô nghĩa từ Copilot
# ====================================================================
if(MSVC)
    # Nếu bạn dùng trình biên dịch MSVC trên Windows (Visual Studio Studio Build Tools)
    target_compile_options(linear_system_solver PRIVATE /W4)
else()
    # Nếu bạn dùng GCC / Clang (MinGW trên Windows, hoặc trên Linux / macOS)
    target_compile_options(linear_system_solver PRIVATE -Wall -Wextra -Wunused -Wshadow)
endif()

cmake_minimum_required(VERSION 3.10)
project(MySDL3Project)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)

# 设置 SDL3 的安装路径
set(SDL3_DIR "C:/SDL3-devel-3.2.24-vc/SDL3-3.2.24/cmake")
set(SDL3_Root ${SDL3_DIR}/../)

# 启用 UTF-8 编码
add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")


# 使用 find_package 查找 SDL3
find_package(SDL3 REQUIRED)

# 添加源代码目录
add_executable(MySDL3App main.cpp)

add_subdirectory(games)

# 链接 SDL3 库 和 GameLib
target_link_libraries(MySDL3App SDL3::SDL3 GameLib)

# 设置运行时输出目录
set_target_properties(MySDL3App PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 复制 SDL3.dll
add_custom_command(TARGET MySDL3App POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${SDL3_Root}/lib/x64/SDL3.dll
    $<TARGET_FILE_DIR:MySDL3App>
)


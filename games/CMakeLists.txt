find_package(SDL3 REQUIRED)


add_library(GameLib
    Game.hpp
    Game.cpp
)

# 链接 SDL3 库
target_link_libraries(GameLib SDL3::SDL3)

# 设置 C++ 标准
target_compile_features(GameLib PRIVATE cxx_std_17)

# 确保包含目录正确设置
target_include_directories(GameLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

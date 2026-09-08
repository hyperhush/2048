cmake_minimum_required(VERSION 3.20)
project(raylib_2048 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 保持原有布局：可执行文件输出到项目根/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# raylib 由 vcpkg 提供（见 vcpkg.json / vcpkg-configuration.json，与 Reclaimed 同 baseline）
find_package(raylib CONFIG REQUIRED)

add_executable(main src/main.cpp)
# 注: vcpkg 的 raylib port 导出非命名空间 target 'raylib'
target_link_libraries(main PRIVATE raylib)

# vcpkg 动态库(raylib.dll 及其依赖 glfw3.dll)复制到 main.exe 旁
set(VCPKG_BIN_DIR "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")
add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${VCPKG_BIN_DIR}" "$<TARGET_FILE_DIR:main>"
    VERBATIM
)

cmake_minimum_required(VERSION 3.10.0)
project(Summer_practice VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_PREFIX_PATH "C:/msys64/ucrt64")

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(Summer_practice main.cpp)
target_link_libraries(Summer_practice PRIVATE SFML::Graphics SFML::Window SFML::System)

add_custom_command(TARGET Summer_practice POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_RUNTIME_DLLS:Summer_practice>
    $<TARGET_FILE_DIR:Summer_practice>
    COMMAND_EXPAND_LISTS
)

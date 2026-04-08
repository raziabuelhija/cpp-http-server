cmake_minimum_required(VERSION 3.20)
project(cpp_http_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp_http_server src/main.cpp src/http_parser.cpp src/http_io.cpp src/router.cpp src/http_response.cpp src/connection_handler.cpp src/thread_pool.cpp)

target_include_directories(cpp_http_server PRIVATE include)
if (WIN32)
  target_link_libraries(cpp_http_server PRIVATE ws2_32)
endif()

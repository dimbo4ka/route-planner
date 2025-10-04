cmake_minimum_required(VERSION 3.5.0)

project(
    labwork6
    VERSION 1.0
    DESCRIPTION "C++ Year 2025 labwork6"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
 
include(FetchContent)
FetchContent_Declare(
    cpr
    GIT_REPOSITORY https://github.com/libcpr/cpr.git                     
    GIT_TAG 2b2b16989708d81d4fe062240e085a2f5a61f74a
)
FetchContent_MakeAvailable(cpr)

FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

FetchContent_Declare(
    labwork4-dimbo4ka
    GIT_REPOSITORY https://github.com/is-itmo-c-24/labwork4-dimbo4ka.git
    GIT_TAG main
)
FetchContent_MakeAvailable(labwork4-dimbo4ka)

add_subdirectory(bin)
add_subdirectory(lib)

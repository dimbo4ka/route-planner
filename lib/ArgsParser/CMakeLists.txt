add_library(
    ArgsParser 
    STATIC 
    ArgsParser.hpp ArgsParser.cpp
    Date.hpp Date.cpp
)

target_include_directories(ArgsParser PUBLIC ${PROJECT_SOURCE_DIR})
target_include_directories(ArgsParser PUBLIC ${labwork4-dimbo4ka_SOURCE_DIR})
target_link_libraries(ArgsParser PRIVATE argparser argument)

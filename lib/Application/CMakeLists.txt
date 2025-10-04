add_library(Application STATIC Application.hpp Application.cpp)

target_include_directories(Application PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(
    Application
    PRIVATE
    ArgsParser
    Presenter
    RouteManager
)
target_link_libraries(
    Application 
    PUBLIC 
    nlohmann_json::nlohmann_json
    cpr::cpr
)
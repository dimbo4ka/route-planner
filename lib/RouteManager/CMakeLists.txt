add_library(
    RouteManager
    STATIC
    RouteManager.hpp RouteManager.cpp
)

target_include_directories(RouteManager PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(
    RouteManager 
    PRIVATE 
    HttpClient 
    CacheService
    )

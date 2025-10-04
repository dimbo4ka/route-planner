add_library(
    CacheService
    STATIC
    CacheService.hpp CacheService.cpp
)

target_include_directories(CacheService PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(
    CacheService 
    PRIVATE
    nlohmann_json::nlohmann_json 
    RouteConfig
)

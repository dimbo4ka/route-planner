add_library(
    Presenter
    STATIC
    Ipresenter.hpp
    ConsolePresenter.hpp ConsolePresenter.cpp
)

target_include_directories(Presenter PUBLIC ${CMAKE_SOURCE_DIR})
target_include_directories(Presenter PUBLIC ${ftxui_SOURCE_DIR}/include)
target_link_libraries(
    Presenter 
    PRIVATE 
    nlohmann_json::nlohmann_json 
    ftxui::dom ftxui::screen
)

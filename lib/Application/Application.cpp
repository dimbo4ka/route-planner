#include "Application.hpp"

#include <optional>
#include <iostream>

#include "nlohmann/json.hpp"

#include "lib/Presenter/ConsolePresenter.hpp"
#include "lib/RouteManager/RouteManager.hpp"

void Application::Run(int argc, char** argv) {
    if (!parser_.Parse(argc, argv)) {
        return;
    }

    RouteManager manager{parser_.api_key, parser_.cache_directory};
    std::optional<nlohmann::json> first_schedule = manager.Handle(
            parser_.first_city,
            parser_.second_city,
            parser_.date.GetStr()
        );

    if (!first_schedule.has_value())    
        return;
    
    ConsolePresenter presenter{};
    std::cout 
        << "Transfers "
        << "from " << parser_.first_city 
        << " to " << parser_.second_city
        << ":\n";
    presenter.Draw(first_schedule.value());

    std::optional<nlohmann::json> second_schedule = manager.Handle(
            parser_.second_city,
            parser_.first_city,
            parser_.date.GetStr()
        );
    if (!second_schedule.has_value())    
        return;

    std::cout 
        << "Transfers "
        << "from " << parser_.second_city 
        << " to " << parser_.first_city
        << ":\n";
    presenter.Draw(second_schedule.value());
}

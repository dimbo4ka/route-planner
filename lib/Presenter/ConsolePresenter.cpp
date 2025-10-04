#include "ConsolePresenter.hpp"

#include <iostream>

#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/screen.hpp"
#include "nlohmann/json.hpp"

ftxui::Element ConsolePresenter::GetRow(
        const std::string& left,
        const std::string& right, 
        ftxui::Color clr
    ) {
    using namespace ftxui;
    const size_t FIRST_COLUMN_WIDTH = 10;
    return 
        hbox({
            paragraph(left) | size(WIDTH, EQUAL, FIRST_COLUMN_WIDTH),
            separator() | color(Color::Black),
            text(right)
        }) | color(clr) | bold;
}

bool ConsolePresenter::PrintOneTransfer(const nlohmann::json& segment) {
    using namespace ftxui;
    ftxui::Element window = ftxui::window(
        text("Route") | center | bold,
        vbox({
            hbox({
                text("\n")
            }),
            separator(),
            GetRow(
                "Departure", 
                segment["departure"].get<std::string>()
            ),
            separator(),
            GetRow(
                "Arrival", 
                segment["arrival"].get<std::string>()
            ),
            separator(),
            GetRow(
                "From"
                , segment["from"]["title"].get<std::string>()
            ),
            separator(),
            GetRow(
                "To", 
                segment["to"]["title"].get<std::string>()
            ),
            separator(),
            GetRow(
                "Carrier", 
                segment["thread"]["carrier"]["title"].get<std::string>()
            ),
            separator(),
            GetRow(
                "Transport type",
                segment["thread"]["transport_type"].get<std::string>()
            )
        })
    ) | color(Color::DarkRed);
    Screen screen = Screen::Create(
        Dimension::Fit(window), 
        Dimension::Fit(window)
    );
    Render(screen, window);
    screen.Print();
    std::cout << '\n';
    return true;
}

std::optional<ftxui::Element> ConsolePresenter::CreateDetailWindow(
        const nlohmann::json& detail) {
    using namespace ftxui;
    if (!detail.contains("thread") || !detail["thread"].contains("title"))
        return std::nullopt;
    
    if (!detail["thread"].contains("transport_type"))
        return std::nullopt;

    if (!detail["thread"].contains("carrier") 
        || !detail["thread"]["carrier"].contains("title")) {
        return std::nullopt;
    }

    if (!detail.contains("departure") || !detail.contains("arrival"))
        return std::nullopt;

    return 
        ftxui::window(
            text("Transfer\n") | bold | center,
            vbox({
                separator(),
                GetRow("Route", detail["thread"]["title"].get<std::string>()),
                separator(),
                GetRow("Departure", detail["departure"].get<std::string>()),
                separator(),
                GetRow("Arrival", detail["arrival"].get<std::string>()),
                separator(),
                GetRow(
                    "Carrier", 
                    detail["thread"]["carrier"]["title"].get<std::string>()
                ),
                separator(),
                GetRow(
                    "Transport"
                    , detail["thread"]["transport_type"].get<std::string>()
                )
            })
        ) | color(Color::DarkRed);
}

bool ConsolePresenter::PrintTwoTransfers(const nlohmann::json& segment) {
    using namespace ftxui;
    ftxui::Elements transfers;
    if (!segment.contains("details"))
        return false;

    for (const auto& detail: segment["details"]) {
        if (detail.contains("is_transfer"))
            continue;

        std::optional<ftxui::Element> detail_window
            = CreateDetailWindow(detail);     
        if (!detail_window.has_value())
            continue;

        transfers.push_back(detail_window.value());
    }

    ftxui::Element window = ftxui::window(
        text("Route") | center | bold | color(Color::DarkRed),
        hbox(transfers)
    );
    auto screen = Screen::Create(Dimension::Fit(window), Dimension::Fit(window));
    Render(screen, window);
    screen.Print();
    std::cout << '\n';
    return true;
}

bool ConsolePresenter::Draw(const nlohmann::json& schedule) {
    if (!schedule.contains("segments"))
        return false;

    for (const auto& segment : schedule["segments"]) {
        bool has_transfers = false;
        if (segment.contains("has_transfers"))
            has_transfers = segment["has_transfers"];

        if (!has_transfers) {
            if (!PrintOneTransfer(segment))
                return false;

            std::cout << '\n';
            continue;
        }
        const int MAX_TRANSFERS = 1;
        if (segment["transfers"].size() > MAX_TRANSFERS)
            continue;
        if (!PrintTwoTransfers(segment))
            return false;

        std::cout << '\n';
    }

    return true;
}

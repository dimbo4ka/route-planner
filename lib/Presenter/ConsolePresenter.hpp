#pragma once

#include <optional>
#include <string>

#include "ftxui/screen/screen.hpp"
#include "ftxui/dom/elements.hpp"
#include "nlohmann/json.hpp"

#include "IPresenter.hpp"

class ConsolePresenter : public IPresenter {
public:
    bool Draw(const nlohmann::json&) override;
private:
    bool PrintOneTransfer(const nlohmann::json&);
    bool PrintTwoTransfers(const nlohmann::json&);
    ftxui::Element GetRow(
        const std::string&,
        const std::string&,
        ftxui::Color = ftxui::Color::SpringGreen1
    );
    std::optional<ftxui::Element> CreateDetailWindow(const nlohmann::json&);
};

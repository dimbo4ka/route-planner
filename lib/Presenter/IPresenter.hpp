#pragma once

#include "nlohmann/json.hpp"

class IPresenter {
public:
    virtual bool Draw(const nlohmann::json&) = 0;
    virtual ~IPresenter() = default;
};

#pragma once

#include <chrono>
#include <optional>
#include <string>

namespace scaffold::model {

struct Example {
    std::string id;
    std::string name;
    std::chrono::system_clock::time_point created_at;
};

}  // namespace scaffold::model

#pragma once

#include <crow.h>
#include <nlohmann/json.hpp>

#include <string>

namespace scaffold::errors {

// Shared error envelope used across every problem's API contract.
// See docs/api-spec-guidelines.md in the repo root.
inline crow::response make_error_response(int status, const std::string& code,
                                           const std::string& message) {
    nlohmann::json body = {{"error", {{"code", code}, {"message", message}, {"details", nlohmann::json::object()}}}};
    crow::response res(status, body.dump());
    res.set_header("Content-Type", "application/json");
    return res;
}

}  // namespace scaffold::errors

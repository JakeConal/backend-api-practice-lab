#include "scaffold/controllers/example_controller.hpp"

#include <nlohmann/json.hpp>

#include <chrono>

#include "scaffold/errors/http_error.hpp"

namespace scaffold::controllers {

namespace {

nlohmann::json to_json(const model::Example& item) {
    auto created_at_epoch_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(item.created_at.time_since_epoch()).count();
    return {
        {"id", item.id},
        {"name", item.name},
        {"created_at_epoch_ms", created_at_epoch_ms},
    };
}

}  // namespace

void register_example_routes(crow::SimpleApp& app, services::ExampleService& service) {
    CROW_ROUTE(app, "/examples").methods(crow::HTTPMethod::GET)([&service] {
        nlohmann::json items = nlohmann::json::array();
        for (const auto& item : service.list()) {
            items.push_back(to_json(item));
        }
        return crow::response(200, items.dump());
    });

    CROW_ROUTE(app, "/examples/<string>").methods(crow::HTTPMethod::GET)(
        [&service](const std::string& id) -> crow::response {
            auto item = service.find(id);
            if (!item) {
                return errors::make_error_response(404, "NOT_FOUND", "Resource with id " + id + " not found");
            }
            return crow::response(200, to_json(*item).dump());
        });

    CROW_ROUTE(app, "/examples").methods(crow::HTTPMethod::POST)(
        [&service](const crow::request& req) -> crow::response {
            auto body = nlohmann::json::parse(req.body, nullptr, false);
            if (body.is_discarded() || !body.contains("name") || !body["name"].is_string() ||
                body["name"].get<std::string>().empty()) {
                return errors::make_error_response(400, "VALIDATION_ERROR", "name is required");
            }
            auto created = service.create(body["name"].get<std::string>());
            crow::response res(201, to_json(created).dump());
            res.set_header("Content-Type", "application/json");
            return res;
        });

    CROW_ROUTE(app, "/examples/<string>").methods(crow::HTTPMethod::DELETE)(
        [&service](const std::string& id) -> crow::response {
            if (!service.remove(id)) {
                return errors::make_error_response(404, "NOT_FOUND", "Resource with id " + id + " not found");
            }
            return crow::response(204);
        });
}

}  // namespace scaffold::controllers

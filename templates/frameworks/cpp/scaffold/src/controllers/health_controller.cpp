#include "scaffold/controllers/health_controller.hpp"

namespace scaffold::controllers {

void register_health_routes(crow::SimpleApp& app) {
    CROW_ROUTE(app, "/health")([] {
        crow::json::wvalue body;
        body["status"] = "ok";
        return body;
    });
}

}  // namespace scaffold::controllers

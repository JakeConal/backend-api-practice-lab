#include <crow.h>

#include "scaffold/controllers/example_controller.hpp"
#include "scaffold/controllers/health_controller.hpp"
#include "scaffold/services/example_service.hpp"

int main() {
    crow::SimpleApp app;

    scaffold::services::ExampleService example_service;

    scaffold::controllers::register_health_routes(app);
    scaffold::controllers::register_example_routes(app, example_service);

    app.port(8080).multithreaded().run();
    return 0;
}

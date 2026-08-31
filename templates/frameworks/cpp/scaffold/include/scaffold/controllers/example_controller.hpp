#pragma once

#include <crow.h>

#include "scaffold/services/example_service.hpp"

namespace scaffold::controllers {

// Registers /examples routes on the given Crow app, delegating to the
// given ExampleService. Kept as a free function (rather than a class) to
// match Crow's routing style; swap for a class-based controller if a
// problem needs shared per-request state.
void register_example_routes(crow::SimpleApp& app, services::ExampleService& service);

}  // namespace scaffold::controllers

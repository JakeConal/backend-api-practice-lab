#include <catch2/catch_test_macros.hpp>

#include "scaffold/services/example_service.hpp"

using scaffold::services::ExampleService;

TEST_CASE("ExampleService create and find round-trips", "[example_service]") {
    ExampleService service;

    auto created = service.create("test");
    REQUIRE_FALSE(created.id.empty());
    REQUIRE(created.name == "test");

    auto found = service.find(created.id);
    REQUIRE(found.has_value());
    REQUIRE(found->id == created.id);
}

TEST_CASE("ExampleService find returns nullopt for unknown id", "[example_service]") {
    ExampleService service;
    REQUIRE_FALSE(service.find("does-not-exist").has_value());
}

TEST_CASE("ExampleService list reflects created items", "[example_service]") {
    ExampleService service;
    service.create("a");
    service.create("b");

    auto items = service.list();
    REQUIRE(items.size() == 2);
}

TEST_CASE("ExampleService remove deletes an existing item", "[example_service]") {
    ExampleService service;
    auto created = service.create("to-delete");

    REQUIRE(service.remove(created.id));
    REQUIRE_FALSE(service.find(created.id).has_value());
}

TEST_CASE("ExampleService remove returns false for unknown id", "[example_service]") {
    ExampleService service;
    REQUIRE_FALSE(service.remove("does-not-exist"));
}

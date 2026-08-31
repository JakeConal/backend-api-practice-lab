#pragma once

#include <stdexcept>
#include <string>

namespace scaffold::errors {

// Thrown when a requested resource does not exist. Mapped to a 404 with
// the shared error envelope at the HTTP layer (see errors/http_error.hpp).
class NotFoundError : public std::runtime_error {
public:
    explicit NotFoundError(const std::string& message) : std::runtime_error(message) {}
};

// Thrown for request validation failures. Mapped to a 400.
class ValidationError : public std::runtime_error {
public:
    explicit ValidationError(const std::string& message) : std::runtime_error(message) {}
};

}  // namespace scaffold::errors

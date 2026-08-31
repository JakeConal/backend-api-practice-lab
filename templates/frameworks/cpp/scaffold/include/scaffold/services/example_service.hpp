#pragma once

#include "scaffold/model/example.hpp"

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace scaffold::services {

// In-memory example service. Swap the backing map for a real repository
// (libpqxx, etc.) once a problem needs real persistence — keep the same
// public interface so controllers don't need to change.
class ExampleService {
public:
    std::vector<model::Example> list() const;
    std::optional<model::Example> find(const std::string& id) const;
    model::Example create(const std::string& name);
    bool remove(const std::string& id);

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, model::Example> items_;
};

}  // namespace scaffold::services

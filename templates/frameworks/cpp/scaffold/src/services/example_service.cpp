#include "scaffold/services/example_service.hpp"

#include <random>
#include <sstream>

namespace scaffold::services {

namespace {

// Minimal UUIDv4 generator - sufficient for scaffold/demo purposes.
// Swap for a proper UUID library (e.g. stduuid) in a real implementation.
std::string generate_id() {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    static std::uniform_int_distribution<int> dist(0, 15);

    const char* hex = "0123456789abcdef";
    std::ostringstream oss;
    const std::string pattern = "xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx";
    for (char c : pattern) {
        if (c == 'x') {
            oss << hex[dist(gen)];
        } else if (c == 'y') {
            oss << hex[(dist(gen) & 0x3) | 0x8];
        } else {
            oss << c;
        }
    }
    return oss.str();
}

}  // namespace

std::vector<model::Example> ExampleService::list() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<model::Example> result;
    result.reserve(items_.size());
    for (const auto& [id, item] : items_) {
        result.push_back(item);
    }
    return result;
}

std::optional<model::Example> ExampleService::find(const std::string& id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = items_.find(id);
    if (it == items_.end()) {
        return std::nullopt;
    }
    return it->second;
}

model::Example ExampleService::create(const std::string& name) {
    std::lock_guard<std::mutex> lock(mutex_);
    model::Example item{generate_id(), name, std::chrono::system_clock::now()};
    items_[item.id] = item;
    return item;
}

bool ExampleService::remove(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    return items_.erase(id) > 0;
}

}  // namespace scaffold::services

#pragma once
#include <concepts>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace hotel {
template<class T>
concept Identifiable = requires(const T& item) {
    { item.id() } -> std::convertible_to<std::string>;
};

template<Identifiable T>
class Repository {
    std::map<std::string, T> data_;
public:
    void save(T value) {
        const std::string id = value.id();
        data_.insert_or_assign(id, std::move(value));
    }
    std::vector<T> all() const {
        std::vector<T> values;
        for (const auto& entry : data_) values.push_back(entry.second);
        return values;
    }
};
}

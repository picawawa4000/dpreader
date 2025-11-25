#ifndef DPREADER_REGISTRY_TYPES_HPP
#define DPREADER_REGISTRY_TYPES_HPP

#include <string>
#include <unordered_map>
#include <ostream>
#include <iomanip>

/// @brief A single registry for a given type.
/// @note While it may at first look like there can only ever be one registry of any type,
/// the template keyword actually guarantees that there will only ever be one registry per
/// type `T`. This also means that a registry for `T` is only instantiated the first time
/// `Registry::get<T>()` is called.
template <typename T> struct Registry {
    Registry<T>(Registry<T>&) = delete;
    Registry<T>(Registry<T>&&) = delete;
    void operator=(Registry<T>&) = delete;

    T& get(const std::string& id) {
        return this->map.at(id);
    }

    void put(const std::string& id, const T& value) {
        this->map[id] = value;
    }

    void clear() {
        this->map.clear();
    }

    static Registry<T>& get() {
        static Registry<T> instance;
        return instance;
    }

    void print_keys(std::ostream& log) {
        log << std::setw(4) << "Registry<?> {" << std::endl;
        for (const auto& [key, value] : this->map) {
            log << "\t" << key << std::endl;
        }
        log << "}" << std::endl;
    }
    void print_keys(std::ostream& log, const std::string& type_name) {
        log << std::setw(4) << "Registry<" << type_name << "> {" << std::endl;
        for (const auto& [key, value] : this->map) {
            log << "\t" << key << std::endl;
        }
        log << "}" << std::endl;
    }

    void for_each(const std::function<void(std::pair<std::string, T>&)>& f) {
        std::for_each(this->map.begin(), this->map.end(), f);
    }

private:
    Registry<T>() = default;

    std::unordered_map<std::string, T> map;
};

#endif
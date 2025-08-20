#include <iostream>

#include "registry.hpp"

// DEBUG

template <class T> void print_keys(Registry<T> * registry) {
    for (const auto& [key, value] : *registry) {
        std::cout << key << std::endl;
    }
}

// test code

int main() {
    std::filesystem::path dproot = "/Users/owenk/yarn-1.21.7";
    RegistryManager manager;
    manager.load(dproot);
    print_keys(manager.configured_feature.get());

    return 0;
}
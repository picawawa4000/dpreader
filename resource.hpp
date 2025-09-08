#ifndef RESOURCE_HPP
#define RESOURCE_HPP

#include <vector>
#include <memory>

/// @brief Interface for objects which need to be reset independently of the seed.
/// The most common usage are caches (e.g. in density functions).
struct ResetableResource {
    virtual void reset() = 0;
};

/// @brief Singleton that manages resources.
struct ResourceManager {
    /// TODO: there may be a better way to track object lifetimes than weak_ptrs
    /// (maybe ptr-to-ptr where the second pointer is null if the object has expired?)
    /// then again, premature optimisation is the root of all evil...
    // this is a place where C++26 hives would help a lot
    std::vector<std::weak_ptr<ResetableResource>> resetable_resources;

    ResourceManager(ResourceManager const&) = delete;
    ResourceManager(ResourceManager&&) = delete;
    void operator=(ResourceManager const&) = delete;

    static ResourceManager& get() {
        static ResourceManager instance;
        return instance;
    }

    void reset_resources() {
        // remove expired resources
        this->resetable_resources.erase(
            std::remove_if(
                this->resetable_resources.begin(),
                this->resetable_resources.end(),
                [](std::weak_ptr<ResetableResource> resource) {
                    return resource.expired();
                }),
            this->resetable_resources.end()
        );

        // reset remaining resources
        for (std::weak_ptr<ResetableResource>& resource : resetable_resources) {
            std::shared_ptr<ResetableResource> mutable_resource = resource.lock();
            mutable_resource->reset();
        }
    }

    void add_resource(std::weak_ptr<ResetableResource> ptr) {
        this->resetable_resources.push_back(ptr);
    }

private:
    ResourceManager() = default;
};

#endif
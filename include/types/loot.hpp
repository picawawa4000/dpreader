#ifndef LOOT_TYPES_HPP
#define LOOT_TYPES_HPP

#include "dploader_fwd.hpp"

#include "common.hpp"
#include "predicate.hpp"

#include <type_traits>

template <typename T>
concept LootNumberType = std::is_integral<T>::value || std::is_floating_point<T>::value;

template <LootNumberType R> struct LootNumberProvider {
    explicit LootNumberProvider(R value) {}
};

struct ItemModifier {};

struct LootEntry {
    std::string type;
    std::vector<Predicate> conditions = {};
    std::vector<ItemModifier> functions = {};
    int32_t weight = 1, quality = 0;
};

struct LootPool {
    std::vector<Predicate> conditions = {};
    std::vector<ItemModifier> functions = {};
    LootNumberProvider<int32_t> rolls;
    LootNumberProvider<float> bonus_rolls{0.};
    std::vector<LootEntry> entries;
};

struct LootTable {
    std::string type = "generic", random_sequence = "";
    std::vector<ItemModifier> functions = {};
    std::vector<LootPool> pools = {};
};

#endif
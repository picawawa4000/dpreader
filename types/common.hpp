#ifndef COMMON_TYPES_HPP
#define COMMON_TYPES_HPP

#include <variant>

#include "../include/nlohmann/json.hpp"

/// @brief Removes the default `minecraft:` namespace, if present.
/// TODO: this can be more efficient
inline void checkns(std::string& type) {
    if (type.substr(0, 10) == "minecraft:") type = type.substr(10);
}

/// TODO: rework Properties to be more like item components
struct BlockState { std::string Name; std::map<std::string, std::string> Properties = {}; };
struct SoundEvent { std::string sound_id; float range; };
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SoundEvent, sound_id, range)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockState, Name, Properties)

namespace detail {
    template <typename T> concept JsonSerializable = requires(T t, nlohmann::json json) {
        json = t;
        json.get<T>();
    };

    template <JsonSerializable T> struct StringOr { std::variant<std::string, T> data; StringOr() : data("") {} };
    template <JsonSerializable T> void to_json(nlohmann::json& json, const StringOr<T>& data) {
        if (std::holds_alternative<std::string>(data.data)) json = std::get<std::string>(data.data);
        else /* T */ json = std::get<T>(data.data);
    }
    template <JsonSerializable T> void from_json(const nlohmann::json& json, StringOr<T>& data) {
        if (json.is_string()) data.data = json.get<std::string>();
        else data.data = json.get<T>();
    }

    struct MinAndMax {
        std::array<float, 2> min_and_max;
    };
    void to_json(nlohmann::json& json, const MinAndMax& data) {
        json = {{"min", data.min_and_max[0]}, {"max", data.min_and_max[1]}};
    }
    void from_json(const nlohmann::json& json, MinAndMax& data) {
        if (json.is_object()) {
            data.min_and_max[0] = json["min"];
            data.min_and_max[1] = json["max"];
        } else if (json.is_array()) {
            data.min_and_max[0] = json[0];
            data.min_and_max[1] = json[1];
        } else if (json.is_number()) {
            data.min_and_max[0] = json;
            data.min_and_max[1] = std::numeric_limits<float>::quiet_NaN();
        } else throw std::runtime_error((std::string)"type mismatch: expecting object or array or number, got " + json.type_name());
    }

    struct DoubleMinAndMax { double min, max; };
    void to_json(nlohmann::json& j, const DoubleMinAndMax& v) {
        if (v.max == std::numeric_limits<double>::quiet_NaN()) j = v.min;
        else {
            j["min"] = v.min;
            j["max"] = v.max;
        }
    }
    void from_json(const nlohmann::json& j, DoubleMinAndMax& v) {
        if (j.is_number()) {
            v.min = j.get<double>();
            v.max = std::numeric_limits<double>::quiet_NaN();
        } else {
            v.min = j.at("min").get<double>();
            // may not contain max
            if (j.contains("max")) v.max = j.at("max").get<double>();
            else v.max = std::numeric_limits<double>::quiet_NaN();
        }
    }

    struct SoundEventOrId { std::variant<std::string, SoundEvent> data; };
    void to_json(nlohmann::json& j, const SoundEventOrId& v) {
        if (std::holds_alternative<std::string>(v.data)) {
            j = std::get<std::string>(v.data);
        } else {
            j = std::get<SoundEvent>(v.data);
        }
    }
    void from_json(const nlohmann::json& j, SoundEventOrId& v) {
        if (j.is_string()) {
            v.data = j.get<std::string>();
        } else {
            v.data = j.get<SoundEvent>();
        }
    }
};

namespace detail { struct IntProvider$Base { virtual const char* get_typename() const = 0; virtual ~IntProvider$Base(){} }; }
struct IntProvider { /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::IntProvider$Base> provider; };
namespace detail {
    struct IntProvider$Constant : IntProvider$Base { int32_t value; IntProvider$Constant(int32_t value) : value(value){}; IntProvider$Constant() = default; virtual const char* get_typename() const {return "constant";} };
    struct IntProvider$Uniform : IntProvider$Base { int32_t min_inclusive; int32_t max_inclusive; virtual const char* get_typename() const {return "uniform";} IntProvider$Uniform() = default; IntProvider$Uniform(int32_t min_inclusive, int32_t max_inclusive) : min_inclusive(min_inclusive), max_inclusive(max_inclusive) {} };
    struct IntProvider$BiasedToBottom : IntProvider$Base { int32_t min_inclusive; int32_t max_inclusive; virtual const char* get_typename() const {return "biased_to_bottom";} };
    struct IntProvider$Clamped : IntProvider$Base { int32_t min_inclusive; int32_t max_inclusive; IntProvider source; virtual const char* get_typename() const {return "clamped";} };
    struct IntProvider$ClampedNormal : IntProvider$Base { float mean; float deviation; int32_t min_inclusive; int32_t max_inclusive; virtual const char* get_typename() const {return "clamped_normal";} };
    struct IntProvider$WeightedList$Entry { int32_t weight; IntProvider data; };
    struct IntProvider$WeightedList : IntProvider$Base { std::vector<IntProvider$WeightedList$Entry> distribution; virtual const char* get_typename() const {return "weighted_list";} };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$Constant, value)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$Uniform, min_inclusive, max_inclusive)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$BiasedToBottom, min_inclusive, max_inclusive)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$Clamped, min_inclusive, max_inclusive, source)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$ClampedNormal, min_inclusive, max_inclusive, mean, deviation)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$WeightedList$Entry, data, weight)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(IntProvider$WeightedList, distribution)
}
void to_json(nlohmann::json& j, const IntProvider& v) {
    const char * type = v.provider->get_typename();
    if (!strcmp(type, "constant")) {
        // use shorthand {"intprovider" = N} instead of {"intprovider" = {"type" = "constant", "value" = N}}
        j = reinterpret_cast<detail::IntProvider$Constant*>(v.provider.get())->value;
        return;
    } else if (!strcmp(type, "uniform")) {
        j = *reinterpret_cast<detail::IntProvider$Uniform*>(v.provider.get());
    } else if (!strcmp(type, "biased_to_bottom")) {
        j = *reinterpret_cast<detail::IntProvider$BiasedToBottom*>(v.provider.get());
    } else if (!strcmp(type, "clamped")) {
        j = *reinterpret_cast<detail::IntProvider$Clamped*>(v.provider.get());
    } else if (!strcmp(type, "clamped_normal")) {
        j = *reinterpret_cast<detail::IntProvider$ClampedNormal*>(v.provider.get());
    } else if (!strcmp(type, "weighted_list")) {
        j = *reinterpret_cast<detail::IntProvider$WeightedList*>(v.provider.get());
    } else throw std::runtime_error((std::string)"Error in serialization of IntProvider: unknown provider type " + type);
    j["type"] = type;
}
void from_json(const nlohmann::json& j, IntProvider& v) {
    // basic constant
    if (j.is_number()) {
        v.provider = std::make_unique<detail::IntProvider$Constant>(j.get<int32_t>());
        return;
    }
    std::string type = j.at("type").get<std::string>();
    if (type == "constant" || type == "minecraft::constant") {
        v.provider = std::make_unique<detail::IntProvider$Constant>();
        j.get_to(*reinterpret_cast<detail::IntProvider$Constant*>(v.provider.get()));
    } else if (type == "uniform" || type == "minecraft:uniform") {
        v.provider = std::make_unique<detail::IntProvider$Uniform>();
        j.get_to(*reinterpret_cast<detail::IntProvider$Uniform*>(v.provider.get()));
    } else if (type == "biased_to_bottom" || type == "minecraft:biased_to_bottom") {
        v.provider = std::make_unique<detail::IntProvider$BiasedToBottom>();
        j.get_to(*reinterpret_cast<detail::IntProvider$BiasedToBottom*>(v.provider.get()));
    } else if (type == "clamped" || type == "minecraft:clamped") {
        v.provider = std::make_unique<detail::IntProvider$Clamped>();
        j.get_to(*reinterpret_cast<detail::IntProvider$Clamped*>(v.provider.get()));
    } else if (type == "clamped_normal" || type == "minecraft:clamped_normal") {
        v.provider = std::make_unique<detail::IntProvider$ClampedNormal>();
        j.get_to(*reinterpret_cast<detail::IntProvider$ClampedNormal*>(v.provider.get()));
    } else if (type == "weighted_list" || type == "minecraft:weighted_list") {
        v.provider = std::make_unique<detail::IntProvider$WeightedList>();
        j.get_to(*reinterpret_cast<detail::IntProvider$WeightedList*>(v.provider.get()));
    } else throw std::runtime_error("Error in deserialization of IntProvider: unknown provider type " + type);
}

namespace detail {
    struct FloatProvider$Base { virtual const char* get_typename() const = 0; virtual ~FloatProvider$Base(){} };
    struct FloatProvider$Constant : FloatProvider$Base { float value; virtual const char* get_typename() const {return "constant";}; FloatProvider$Constant(float value) : value(value){}; FloatProvider$Constant() = default; };
    struct FloatProvider$Uniform : FloatProvider$Base { float min_inclusive; float max_exclusive; virtual const char* get_typename() const {return "uniform";} };
    struct FloatProvider$ClampedNormal : FloatProvider$Base { float mean; float deviation; float min; float max; virtual const char* get_typename() const {return "clamped_normal";} };
    struct FloatProvider$Trapezoid : FloatProvider$Base { float min; float max; float plateau; virtual const char* get_typename() const {return "trapezoid";} };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FloatProvider$Constant, value)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FloatProvider$Uniform, min_inclusive, max_exclusive)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FloatProvider$ClampedNormal, mean, deviation, min, max)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FloatProvider$Trapezoid, min, max, plateau)
};
struct FloatProvider { /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::FloatProvider$Base> provider; };
void to_json(nlohmann::json& j, const FloatProvider& v) {
    const char * type = v.provider->get_typename();
    if (!strcmp(type, "constant")) {
        // shorthand
        j = reinterpret_cast<detail::FloatProvider$Constant*>(v.provider.get())->value;
        return;
    } else if (!strcmp(type, "uniform")) {
        j = *reinterpret_cast<detail::FloatProvider$Uniform*>(v.provider.get());
    } else if (!strcmp(type, "clamped_normal")) {
        j = *reinterpret_cast<detail::FloatProvider$ClampedNormal*>(v.provider.get());
    } else if (!strcmp(type, "trapezoid")) {
        j = *reinterpret_cast<detail::FloatProvider$Trapezoid*>(v.provider.get());
    } else throw std::runtime_error((std::string)"Error in serialization of FloatProvider: unknown provider type " + type);
    j["type"] = type;
}
void from_json(const nlohmann::json& j, FloatProvider& v) {
    if (j.is_number()) {
        v.provider = std::make_unique<detail::FloatProvider$Constant>(j.get<float>());
        return;
    }
    std::string type = j.at("type").get<std::string>();
    if (type == "constant" || type == "minecraft:constant") {
        v.provider = std::make_unique<detail::FloatProvider$Constant>();
        j.get_to(*reinterpret_cast<detail::FloatProvider$Constant*>(v.provider.get()));
    } else if (type == "uniform" || type == "minecraft:uniform") {
        v.provider = std::make_unique<detail::FloatProvider$Uniform>();
        j.get_to(*reinterpret_cast<detail::FloatProvider$Uniform*>(v.provider.get()));
    } else if (type == "clamped_normal" || type == "minecraft:clamped_normal") {
        v.provider = std::make_unique<detail::FloatProvider$ClampedNormal>();
        j.get_to(*reinterpret_cast<detail::FloatProvider$ClampedNormal*>(v.provider.get()));
    } else if (type == "trapezoid" || type == "minecraft:trapezoid") {
        v.provider = std::make_unique<detail::FloatProvider$Trapezoid>();
        j.get_to(*reinterpret_cast<detail::FloatProvider$Trapezoid*>(v.provider.get()));
    } else throw std::runtime_error("Error in deserialization of FloatProvider: unknown provider type " + type);
}

/// TODO: unimplemented types: noise_provider, dual_noise_provider, noise_threshold_provider
namespace detail { struct BlockStateProvider$Base { virtual const char* get_typename() const = 0; virtual ~BlockStateProvider$Base(){} }; };
struct BlockStateProvider { /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::BlockStateProvider$Base> provider; };
namespace detail {
    struct BlockStateProvider$SimpleStateProvider : BlockStateProvider$Base { BlockState state; virtual const char* get_typename() const {return "simple_state_provider";} };
    struct BlockStateProvider$RotatedBlockProvider : BlockStateProvider$Base { BlockState state; virtual const char* get_typename() const {return "rotated_block_provider";} };
    struct BlockStateProvider$WeightedStateProvider$Entry { BlockState data; int32_t weight; };
    struct BlockStateProvider$WeightedStateProvider : BlockStateProvider$Base { std::vector<BlockStateProvider$WeightedStateProvider$Entry> entries; virtual const char* get_typename() const {return "weighted_state_provider";} };
    struct BlockStateProvider$RandomizedIntStateProvider : BlockStateProvider$Base { std::string property; IntProvider values; BlockStateProvider source; virtual const char* get_typename() const {return "randomized_int_state_provider";} };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockStateProvider$SimpleStateProvider, state)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockStateProvider$RotatedBlockProvider, state)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockStateProvider$WeightedStateProvider$Entry, data, weight)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockStateProvider$WeightedStateProvider, entries)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockStateProvider$RandomizedIntStateProvider, property, values, source)
};
void to_json(nlohmann::json& j, const BlockStateProvider& v) {
    // optimisation (?): compare get_typename funcptr with funcptr of get_typename in each subclass
    // or statically store the typename somewhere and store a pointer to it in every object
    const char * type = v.provider->get_typename();
    if (!strcmp(type, "simple_state_provider")) {
        j = *reinterpret_cast<detail::BlockStateProvider$SimpleStateProvider*>(v.provider.get());
    } else if (!strcmp(type, "rotated_block_provider")) {
        j = *reinterpret_cast<detail::BlockStateProvider$RotatedBlockProvider*>(v.provider.get());
    } else if (!strcmp(type, "weighted_state_provider")) {
        j = *reinterpret_cast<detail::BlockStateProvider$WeightedStateProvider*>(v.provider.get());
    } else if (!strcmp(type, "randomized_int_state_provider")) {
        j = *reinterpret_cast<detail::BlockStateProvider$RandomizedIntStateProvider*>(v.provider.get());
    } else throw std::runtime_error((std::string)"Error in serialization of BlockStateProvider: unknown provider type " + type);
    j["type"] = type;
}
void from_json(const nlohmann::json& j, BlockStateProvider& v) {
    std::string type = j.at("type").get<std::string>();
    if (type == "simple_state_provider" || type == "minecraft:simple_state_provider") {
        v.provider = std::make_unique<detail::BlockStateProvider$SimpleStateProvider>();
        j.get_to(*reinterpret_cast<detail::BlockStateProvider$SimpleStateProvider*>(v.provider.get()));
    } else if (type == "rotated_block_provider" || type == "minecraft:rotated_block_provider") {
        v.provider = std::make_unique<detail::BlockStateProvider$RotatedBlockProvider>();
        j.get_to(*reinterpret_cast<detail::BlockStateProvider$RotatedBlockProvider*>(v.provider.get()));
    } else if (type == "weighted_state_provider" || type == "minecraft:weighted_state_provider") {
        v.provider = std::make_unique<detail::BlockStateProvider$WeightedStateProvider>();
        j.get_to(*reinterpret_cast<detail::BlockStateProvider$WeightedStateProvider*>(v.provider.get()));
    } else if (type == "randomized_int_state_provider" || type == "minecraft:randomized_int_state_provider") {
        v.provider = std::make_unique<detail::BlockStateProvider$RandomizedIntStateProvider>();
        j.get_to(*reinterpret_cast<detail::BlockStateProvider$RandomizedIntStateProvider*>(v.provider.get()));
    } else throw std::runtime_error("Error in deserialization of BlockStateProvider: unknown provider type " + type);
}

namespace detail { struct HeightProvider$Base { virtual const char* get_typename() const = 0; virtual ~HeightProvider$Base(){} }; }
struct HeightProvider { /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::HeightProvider$Base> provider; };
namespace detail {
    enum struct HeightProvider$VerticalAnchor$Type { ABSOLUTE, ABOVE_BOTTOM, BELOW_TOP };
    struct HeightProvider$VerticalAnchor { float value; HeightProvider$VerticalAnchor$Type type; };
    void to_json(nlohmann::json& j, const HeightProvider$VerticalAnchor& v) {
        if (v.type == HeightProvider$VerticalAnchor$Type::ABSOLUTE) j["absolute"] = v.value;
        else if (v.type == HeightProvider$VerticalAnchor$Type::ABOVE_BOTTOM) j["above_bottom"] = v.value;
        else if (v.type == HeightProvider$VerticalAnchor$Type::BELOW_TOP) j["below_top"] = v.value;
        else throw std::runtime_error("Error in serializing HeightProvider$VerticalAnchor: invalid type");
    }
    bool try_from_json(const nlohmann::json& j, HeightProvider$VerticalAnchor& v) {
        if (j.contains("absolute")) {
            v.type = HeightProvider$VerticalAnchor$Type::ABSOLUTE;
            v.value = j.at("absolute");
        } else if (j.contains("above_bottom")) {
            v.type = HeightProvider$VerticalAnchor$Type::ABOVE_BOTTOM;
            v.value = j.at("above_bottom");
        } else if (j.contains("below_top")) {
            v.type = HeightProvider$VerticalAnchor$Type::BELOW_TOP;
            v.value = j.at("below_top");
        } else return false;
        return true;
    }
    void from_json(const nlohmann::json& j, HeightProvider$VerticalAnchor& v) {
        if (try_from_json(j, v)) return;
        throw std::runtime_error("Error in deserializing HeightProvider$VerticalAnchor: no valid anchor type found");
    }
    struct HeightProvider$Constant : public HeightProvider$Base { HeightProvider$VerticalAnchor value; virtual const char* get_typename() const {return "constant";}; HeightProvider$Constant(HeightProvider$VerticalAnchor value) : value(value) {}; HeightProvider$Constant() = default; };
    struct HeightProvider$Uniform : public HeightProvider$Base { HeightProvider$VerticalAnchor min_inclusive; HeightProvider$VerticalAnchor max_inclusive; virtual const char* get_typename() const {return "uniform";} };
    struct HeightProvider$BiasedToBottom : public HeightProvider$Base { HeightProvider$VerticalAnchor min_inclusive; HeightProvider$VerticalAnchor max_inclusive; int32_t inner = 1; virtual const char* get_typename() const {return "biased_to_bottom";} };
    struct HeightProvider$VeryBiasedToBottom : public HeightProvider$Base { HeightProvider$VerticalAnchor min_inclusive; HeightProvider$VerticalAnchor max_inclusive; int32_t inner = 1; virtual const char* get_typename() const {return "very_biased_to_bottom";} };
    struct HeightProvider$Trapezoid : public HeightProvider$Base { HeightProvider$VerticalAnchor min_inclusive; HeightProvider$VerticalAnchor max_inclusive; int32_t plateau = 0; virtual const char* get_typename() const {return "trapezoid";} };
    struct HeightProvider$WeightedList$Entry { HeightProvider data; int32_t weight; };
    struct HeightProvider$WeightedList : public HeightProvider$Base { std::vector<HeightProvider$WeightedList$Entry> distribution; virtual const char* get_typename() const {return "weighted_list";} };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeightProvider$Constant, value)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeightProvider$Uniform, min_inclusive, max_inclusive)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(HeightProvider$BiasedToBottom, min_inclusive, max_inclusive, inner)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(HeightProvider$VeryBiasedToBottom, min_inclusive, max_inclusive, inner)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(HeightProvider$Trapezoid, min_inclusive, max_inclusive, plateau)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeightProvider$WeightedList$Entry, data, weight)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeightProvider$WeightedList, distribution)
}
void to_json(nlohmann::json& j, const HeightProvider& v) {
    const char * type = v.provider->get_typename();
    if (!strcmp(type, "constant")) {
        // shorthand
        j = reinterpret_cast<detail::HeightProvider$Constant*>(v.provider.get())->value;
        return;
    } else if (!strcmp(type, "uniform")) {
        j = *reinterpret_cast<detail::HeightProvider$Uniform*>(v.provider.get());
    } else if (!strcmp(type, "biased_to_bottom")) {
        j = *reinterpret_cast<detail::HeightProvider$BiasedToBottom*>(v.provider.get());
    } else if (!strcmp(type, "very_biased_to_bottom")) {
        j = *reinterpret_cast<detail::HeightProvider$VeryBiasedToBottom*>(v.provider.get());
    } else if (!strcmp(type, "trapezoid")) {
        j = *reinterpret_cast<detail::HeightProvider$Trapezoid*>(v.provider.get());
    } else if (!strcmp(type, "weighted_list")) {
        j = *reinterpret_cast<detail::HeightProvider$WeightedList*>(v.provider.get());
    } else throw std::runtime_error((std::string)"Error in serialization of HeightProvider: unknown provider type " + type);
    j["type"] = type;
}
void from_json(const nlohmann::json& j, HeightProvider& v) {
    detail::HeightProvider$VerticalAnchor va;
    if (detail::try_from_json(j, va)) {
        // written using shorthand
        v.provider = std::make_unique<detail::HeightProvider$Constant>(va);
        return;
    }
    std::string type = j.at("type").get<std::string>();
    if (type == "constant" || type == "minecraft:constant") {
        v.provider = std::make_unique<detail::HeightProvider$Constant>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$Constant*>(v.provider.get()));
    } else if (type == "uniform" || type == "minecraft:uniform") {
        v.provider = std::make_unique<detail::HeightProvider$Uniform>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$Uniform*>(v.provider.get()));
    } else if (type == "biased_to_bottom" || type == "minecraft:biased_to_bottom") {
        v.provider = std::make_unique<detail::HeightProvider$BiasedToBottom>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$BiasedToBottom*>(v.provider.get()));
    } else if (type == "very_biased_to_bottom" || type == "minecraft:very_biased_to_bottom") {
        v.provider = std::make_unique<detail::HeightProvider$VeryBiasedToBottom>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$VeryBiasedToBottom*>(v.provider.get()));
    } else if (type == "trapezoid" || type == "minecraft:trapezoid") {
        v.provider = std::make_unique<detail::HeightProvider$Trapezoid>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$Trapezoid*>(v.provider.get()));
    } else if (type == "weighted_list" || type == "minecraft:weighted_list") {
        v.provider = std::make_unique<detail::HeightProvider$WeightedList>();
        j.get_to(*reinterpret_cast<detail::HeightProvider$WeightedList*>(v.provider.get()));
    } else throw std::runtime_error("Error in deserialization of HeightProvider: unknown provider type " + type);
}

namespace detail { struct BlockPredicate$Base { virtual const char * get_typename() = 0; virtual ~BlockPredicate$Base() {} }; }
struct BlockPredicate { /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::BlockPredicate$Base> predicate; };
namespace detail {
    struct BlockPredicate$True : public BlockPredicate$Base { virtual const char * get_typename() {return "true";} };
    void to_json(nlohmann::json& j, const BlockPredicate$True& v) {}
    void from_json(const nlohmann::json& j, BlockPredicate$True& v) {}
    struct BlockPredicate$AllOf : public BlockPredicate$Base { std::vector<BlockPredicate> predicates; virtual const char * get_typename() {return "all_of";} };
    struct BlockPredicate$AnyOf : public BlockPredicate$Base { std::vector<BlockPredicate> predicates; virtual const char * get_typename() {return "any_of";} };
    struct BlockPredicate$Not : public BlockPredicate$Base { BlockPredicate predicate; virtual const char * get_typename() {return "not";} };
    struct BlockPredicate$HasSturdyFace : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; std::string direction; virtual const char * get_typename() {return "has_sturdy_face";} };
    struct BlockPredicate$InsideWorldBounds : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; virtual const char * get_typename() {return "inside_world_bounds";} };
    struct BlockPredicate$MatchingBlockTag : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; std::string tag; virtual const char * get_typename() {return "matching_block_tag";} };
    struct BlockPredicate$MatchingBlocks : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; StringOr<std::vector<std::string>> blocks; virtual const char * get_typename() {return "matching_blocks";} };
    struct BlockPredicate$MatchingFluids : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; StringOr<std::vector<std::string>> fluids; virtual const char * get_typename() {return "matching_fluids";} };
    struct BlockPredicate$Replaceable : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; virtual const char * get_typename() {return "replaceable";} };
    struct BlockPredicate$Solid : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; virtual const char * get_typename() {return "solid";} };
    struct BlockPredicate$WouldSurvive : public BlockPredicate$Base { std::array<int32_t, 3> offset = {0, 0, 0}; BlockState block; virtual const char * get_typename() {return "would_survive";} };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockPredicate$AllOf, predicates)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockPredicate$AnyOf, predicates)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BlockPredicate$Not, predicate)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$HasSturdyFace, offset, direction)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$InsideWorldBounds, offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$MatchingBlockTag, offset, tag)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$MatchingBlocks, offset, blocks)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$MatchingFluids, offset, fluids)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$Replaceable, offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$Solid, offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(BlockPredicate$WouldSurvive, offset, block)
};
void to_json(nlohmann::json& j, const BlockPredicate& v) {
    const char * type = v.predicate->get_typename();
    if (!strcmp(type, "all_of")) {
        j = *reinterpret_cast<detail::BlockPredicate$AllOf*>(v.predicate.get());
    } else if (!strcmp(type, "any_of")) {
        j = *reinterpret_cast<detail::BlockPredicate$AnyOf*>(v.predicate.get());
    } else if (!strcmp(type, "not")) {
        j = *reinterpret_cast<detail::BlockPredicate$Not*>(v.predicate.get());
    } else if (!strcmp(type, "has_sturdy_face")) {
        j = *reinterpret_cast<detail::BlockPredicate$HasSturdyFace*>(v.predicate.get());
    } else if (!strcmp(type, "inside_world_bounds")) {
        j = *reinterpret_cast<detail::BlockPredicate$InsideWorldBounds*>(v.predicate.get());
    } else if (!strcmp(type, "matching_block_tag")) {
        j = *reinterpret_cast<detail::BlockPredicate$MatchingBlockTag*>(v.predicate.get());
    } else if (!strcmp(type, "matching_blocks")) {
        j = *reinterpret_cast<detail::BlockPredicate$MatchingBlocks*>(v.predicate.get());
    } else if (!strcmp(type, "matching_fluids")) {
        j = *reinterpret_cast<detail::BlockPredicate$MatchingFluids*>(v.predicate.get());
    } else if (!strcmp(type, "replaceable")) {
        j = *reinterpret_cast<detail::BlockPredicate$Replaceable*>(v.predicate.get());
    } else if (!strcmp(type, "solid")) {
        j = *reinterpret_cast<detail::BlockPredicate$Solid*>(v.predicate.get());
    } else if (!strcmp(type, "would_survive")) {
        j = *reinterpret_cast<detail::BlockPredicate$WouldSurvive*>(v.predicate.get());
    } else {
        throw std::runtime_error((std::string)"Error in serialization of BlockPredicate: unknown predicate type " + type);
    }
    j["type"] = type;
}
void from_json(const nlohmann::json& j, BlockPredicate& v) {
    std::string type = j.at("type").get<std::string>();
    checkns(type);
    if (type == "true") {
        v.predicate = std::make_unique<detail::BlockPredicate$True>();
    } else if (type == "all_of") {
        v.predicate = std::make_unique<detail::BlockPredicate$AllOf>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$AllOf*>(v.predicate.get()));
    } else if (type == "any_of") {
        v.predicate = std::make_unique<detail::BlockPredicate$AnyOf>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$AnyOf*>(v.predicate.get()));
    } else if (type == "not") {
        v.predicate = std::make_unique<detail::BlockPredicate$Not>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$Not*>(v.predicate.get()));
    } else if (type == "has_sturdy_face") {
        v.predicate = std::make_unique<detail::BlockPredicate$HasSturdyFace>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$HasSturdyFace*>(v.predicate.get()));
    } else if (type == "inside_world_bounds") {
        v.predicate = std::make_unique<detail::BlockPredicate$InsideWorldBounds>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$InsideWorldBounds*>(v.predicate.get()));
    } else if (type == "matching_block_tag") {
        v.predicate = std::make_unique<detail::BlockPredicate$MatchingBlockTag>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$MatchingBlockTag*>(v.predicate.get()));
    } else if (type == "matching_blocks") {
        v.predicate = std::make_unique<detail::BlockPredicate$MatchingBlocks>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$MatchingBlocks*>(v.predicate.get()));
    } else if (type == "matching_fluids") {
        v.predicate = std::make_unique<detail::BlockPredicate$MatchingFluids>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$MatchingFluids*>(v.predicate.get()));
    } else if (type == "replaceable") {
        v.predicate = std::make_unique<detail::BlockPredicate$Replaceable>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$Replaceable*>(v.predicate.get()));
    } else if (type == "solid") {
        v.predicate = std::make_unique<detail::BlockPredicate$Solid>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$Solid*>(v.predicate.get()));
    } else if (type == "would_survive") {
        v.predicate = std::make_unique<detail::BlockPredicate$WouldSurvive>();
        j.get_to(*reinterpret_cast<detail::BlockPredicate$WouldSurvive*>(v.predicate.get()));
    } else throw std::runtime_error("Error in deserialization of BlockPredicate: unknown predicate type " + type);
}

/// TODO: add components
struct ItemStack { std::string id; /*std::map<std::string, std::string> components;*/ };
void to_json(nlohmann::json& j, const ItemStack& v) {
    j["id"] = v.id;
}
void from_json(const nlohmann::json& j, ItemStack& v) {
    if (j.is_string()) {
        v.id = j.at("id");
        return;
    }
    v.id = j.at("id").get<std::string>();
    /*if (j.contains("components")) {
        v.components = j.at("components").get<std::map<std::string, std::string>>();
    }*/
}

namespace detail {
    // keep this non-abstract as it's the marker for a particle with no data
    struct Particle$Base {};
    void to_json(nlohmann::json& j, const Particle$Base& v) {}
    void from_json(const nlohmann::json& j, Particle$Base& v) {}
    struct Particle$Block : public Particle$Base { std::variant<std::string, BlockState> block; };
    void to_json(nlohmann::json& j, const Particle$Block& v) {
        if (std::holds_alternative<std::string>(v.block)) {
            j = std::get<std::string>(v.block);
        } else {
            j = std::get<BlockState>(v.block);
        }
    }
    void from_json(const nlohmann::json& j, Particle$Block& v) {
        if (j.is_string()) {
            v.block = j.get<std::string>();
        } else {
            v.block = j.get<BlockState>();
        }
    }
    struct Particle$Dust : public Particle$Base { std::array<float, 3> color; float scale; };
    struct Particle$DustColorTransition : public Particle$Base { std::array<float, 3> from_color; std::array<float, 3> to_color; float scale; };
    struct Particle$EntityEffect : public Particle$Base { std::array<float, 4> color; };
    void to_json(nlohmann::json& j, const Particle$EntityEffect& v) { j = v.color; }
    void from_json(const nlohmann::json& j, Particle$EntityEffect& v) {
        if (j.is_number_integer()) {
            // hopefully this works
            uint32_t color = j.get<uint32_t>();
            v.color[2] = ((uint8_t)color) / 256;
            color >>= 8;
            v.color[1] = ((uint8_t)color) / 256;
            color >>= 8;
            v.color[0] = ((uint8_t)color) / 256;
            color >>= 8;
            v.color[3] = ((uint8_t)color) / 256; 
        } else {
            v.color = j.get<std::array<float, 4>>();
        }
    }
    struct Particle$Item : public Particle$Base { ItemStack item; };
    struct Particle$SculkCharge : public Particle$Base { float roll; };
    struct Particle$Shriek : public Particle$Base { int32_t delay; };
    struct Particle$Trail : public Particle$Base { std::array<float, 3> target; uint32_t color; int32_t duration; };
    struct Particle$Vibration$Destination { std::array<float, 3> pos; };
    void to_json(nlohmann::json& j, const Particle$Vibration$Destination& v) { j["pos"] = v.pos; j["type"] = "block"; }
    void from_json(const nlohmann::json& j, Particle$Vibration$Destination& v) { j.at("pos").get_to(v.pos); }
    struct Particle$Vibration : public Particle$Base { int32_t arrival_in_ticks; Particle$Vibration$Destination destination; };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$Dust, color, scale)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$DustColorTransition, from_color, to_color, scale)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$Item, item)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$SculkCharge, roll)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$Shriek, delay)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$Trail, target, color, duration)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Particle$Vibration, arrival_in_ticks, destination)
}
struct Particle { std::string type; /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::Particle$Base> config; };
void to_json(nlohmann::json& j, const Particle& v) {
    if (v.type == "block" || v.type == "block_crumble" || v.type == "block_marker" || v.type == "dust_pillar" || v.type == "falling_dust") {
        j = *reinterpret_cast<detail::Particle$Block*>(v.config.get());
    } else if (v.type == "dust") {
        j = *reinterpret_cast<detail::Particle$Dust*>(v.config.get());
    } else if (v.type == "dust_color_transition") {
        j = *reinterpret_cast<detail::Particle$DustColorTransition*>(v.config.get());
    } else if (v.type == "entity_effect") {
        j = *reinterpret_cast<detail::Particle$EntityEffect*>(v.config.get());
    } else if (v.type == "item") {
        j = *reinterpret_cast<detail::Particle$Item*>(v.config.get());
    } else if (v.type == "sculk_charge") {
        j = *reinterpret_cast<detail::Particle$SculkCharge*>(v.config.get());
    } else if (v.type == "shriek") {
        j = *reinterpret_cast<detail::Particle$Shriek*>(v.config.get());
    } else if (v.type == "trail") {
        j = *reinterpret_cast<detail::Particle$Trail*>(v.config.get());
    } else if (v.type == "vibration") {
        j = *reinterpret_cast<detail::Particle$Vibration*>(v.config.get());
    } else {
        j = *v.config;
    }
    j["type"] = v.type;
}
void from_json(const nlohmann::json& j, Particle& v) {
    v.type = j.at("type").get<std::string>();
    checkns(v.type);
    if (v.type == "block" || v.type == "block_crumble" || v.type == "block_marker" || v.type == "dust_pillar" || v.type == "falling_dust") {
        auto data = j.get<detail::Particle$Block>();
        v.config = std::unique_ptr<detail::Particle$Block>(&data);
    } else if (v.type == "dust") {
        auto data = j.get<detail::Particle$Dust>();
        v.config = std::unique_ptr<detail::Particle$Dust>(&data);
    } else if (v.type == "dust_color_transition") {
        auto data = j.get<detail::Particle$DustColorTransition>();
        v.config = std::unique_ptr<detail::Particle$DustColorTransition>(&data);
    } else if (v.type == "entity_effect") {
        auto data = j.get<detail::Particle$EntityEffect>();
        v.config = std::unique_ptr<detail::Particle$EntityEffect>(&data);
    } else if (v.type == "item") {
        auto data = j.get<detail::Particle$Item>();
        v.config = std::unique_ptr<detail::Particle$Item>(&data);
    } else if (v.type == "sculk_charge") {
        auto data = j.get<detail::Particle$SculkCharge>();
        v.config = std::unique_ptr<detail::Particle$SculkCharge>(&data);
    } else if (v.type == "shriek") {
        auto data = j.get<detail::Particle$Shriek>();
        v.config = std::unique_ptr<detail::Particle$Shriek>(&data);
    } else if (v.type == "trail") {
        auto data = j.get<detail::Particle$Trail>();
        v.config = std::unique_ptr<detail::Particle$Trail>(&data);
    } else if (v.type == "vibration") {
        auto data = j.get<detail::Particle$Vibration>();
        v.config = std::unique_ptr<detail::Particle$Vibration>(&data);
    } else {
        v.config = std::make_unique<detail::Particle$Base>();
    }
}

/// TODO: everything
namespace detail {
    struct TextComponent$Formatting {};
    void to_json(nlohmann::json& j, const TextComponent$Formatting& v) {}
    void from_json(const nlohmann::json& j, TextComponent$Formatting& v) {}
};
struct TextComponent {};
void to_json(nlohmann::json& j, const TextComponent& v) {}
void from_json(const nlohmann::json& j, TextComponent& v) {}

/// TODO: everything
struct Predicate {};
void to_json(nlohmann::json& j, const Predicate& v) {}
void from_json(const nlohmann::json& j, Predicate& v) {}

#endif
#ifndef DIMENSION_HPP
#define DIMENSION_HPP

#include "../include/nlohmann/json.hpp"

#include "common.hpp"
#include "flat_preset.hpp"
#include "noise_settings.hpp"

namespace detail {
    struct Dimension$Generator$BiomeSource$ParameterPoint {
        std::string biome;
        ParameterPoint$Parameters parameters;
    };
    struct Dimension$Generator$BiomeSource {
        std::string type;
        /// TODO: this is a suboptimal way of storing a variant-type object
        std::optional<StringOr<std::vector<std::string>>> biomes_checkerboard;
        std::optional<int32_t> scale;
        std::optional<std::string> biome;
        std::optional<std::string> preset;
        std::optional<std::vector<Dimension$Generator$BiomeSource$ParameterPoint>> biomes;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Dimension$Generator$BiomeSource$ParameterPoint, biome, parameters)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Dimension$Generator$BiomeSource, type, biomes_checkerboard, scale, biome, preset, biomes)
    struct Dimension$Generator {
        std::string type;
        std::variant<FlatLevelGeneratorPreset$Settings, StringOr<NoiseSettings>> settings;
        std::optional<Dimension$Generator$BiomeSource> biome_source;
    };
    void to_json(nlohmann::json& j, const Dimension$Generator& v) {
        j["type"] = v.type;
        if (v.type == "flat") {
            if (!std::holds_alternative<FlatLevelGeneratorPreset$Settings>(v.settings)) throw std::runtime_error("Bad variant in Dimension$Generator with type = \"flat\"!");
            j["settings"] = std::get<FlatLevelGeneratorPreset$Settings>(v.settings);
        } else if (v.type == "noise") {
            if (!std::holds_alternative<StringOr<NoiseSettings>>(v.settings)) throw std::runtime_error("Bad variant in Dimension$Generator with type = \"noise\"!");
            j["settings"] = std::get<StringOr<NoiseSettings>>(v.settings);
            j["biome_source"] = v.biome_source.value();
        }
        // treat everything else as "debug" and ignore it
    }
    void from_json(const nlohmann::json& j, Dimension$Generator& v) {
        v.type = j.at("type").get<std::string>();
        if (v.type == "flat" || v.type == "minecraft:flat") {
            v.settings = j.at("settings").get<FlatLevelGeneratorPreset$Settings>();
        } else if (v.type == "noise" || v.type == "minecraft:noise") {
            v.settings = j.at("settings").get<StringOr<NoiseSettings>>();
            // not getting as optional because biome_source must be present
            v.biome_source = j.at("biome_source").get<Dimension$Generator$BiomeSource>();
        }
        // treat everything else as "debug" and ignore it
        /// TODO: maybe emit a warning here?
    }
}

struct Dimension {
    std::string type;
    detail::Dimension$Generator generator;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Dimension, type, generator)

struct DimensionType {
    bool ultrawarm;
    bool natural;
    double coordinate_scale;
    bool has_skylight;
    bool has_ceiling;
    float ambient_light;
    std::optional<int64_t> fixed_time;
    IntProvider monster_spawn_light_level;
    int32_t monster_spawn_block_light_limit;
    bool piglin_safe;
    bool bed_works;
    bool respawn_anchor_works;
    bool has_raids;
    int32_t logical_height;
    std::optional<int32_t> cloud_height;
    int32_t min_y;
    int32_t height;
    std::string infiniburn;
    std::string effects = "minecraft:overworld";
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(DimensionType, ultrawarm, natural, coordinate_scale, has_skylight, has_ceiling, ambient_light, fixed_time, monster_spawn_light_level, monster_spawn_block_light_limit, piglin_safe, bed_works, respawn_anchor_works, has_raids, logical_height, cloud_height, min_y, height, infiniburn, effects)

#endif
#ifndef DPREADER_CARVER_HPP
#define DPREADER_CARVER_HPP

#include "../dpreader_fwd.hpp"

#include "common.hpp"

namespace detail {
    struct ConfiguredCarver$Config$Debug {
        bool debug_mode = false;
        BlockState air_state = {.Name="minecraft:acacia_button"};
        BlockState water_state = {.Name="minecraft:acacia_button"};
        BlockState lava_state = {.Name="minecraft:acacia_button"};
        BlockState barrier_state = {.Name="minecraft:acacia_button"};
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredCarver$Config$Debug, debug_mode, air_state, water_state, lava_state, barrier_state)
    struct ConfiguredCarver$Config {
        float probability;
        HeightProvider y;
        HeightProvider$VerticalAnchor lava_level;
        StringOr<std::vector<std::string>> replaceable;
        std::optional<ConfiguredCarver$Config$Debug> debug_settings;
    };
    struct ConfiguredCarver$CaveConfig {
        FloatProvider yScale;
        FloatProvider horizontal_radius_multiplier;
        FloatProvider vertical_radius_multiplier;
        FloatProvider floor_level;
    };
    struct ConfiguredCarver$CanyonConfig$Shape {
        FloatProvider distance_factor;
        FloatProvider thickness;
        FloatProvider horizontal_radius_factor;
        float vertical_radius_default_factor;
        float vertical_radius_center_factor;
        int32_t width_smoothness;
    };
    struct ConfiguredCarver$CanyonConfig {
        FloatProvider yScale;
        FloatProvider vertical_rotation;
        ConfiguredCarver$CanyonConfig$Shape shape;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredCarver$Config, probability, y, lava_level, replaceable, debug_settings)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredCarver$CaveConfig, yScale, horizontal_radius_multiplier, vertical_radius_multiplier, floor_level)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredCarver$CanyonConfig$Shape, distance_factor, thickness, horizontal_radius_factor, vertical_radius_default_factor, vertical_radius_center_factor, width_smoothness)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredCarver$CanyonConfig, yScale, vertical_rotation, shape)
}

struct ConfiguredCarver {
    std::string type;
    detail::ConfiguredCarver$Config config;
    std::variant<detail::ConfiguredCarver$CaveConfig, detail::ConfiguredCarver$CanyonConfig> config_extra;
};
void to_json(nlohmann::json& j, const ConfiguredCarver& v) {
    j["type"] = v.type;
    j["config"] = v.config;
    nlohmann::json config_extra;
    if (std::holds_alternative<detail::ConfiguredCarver$CaveConfig>(v.config_extra)) {
        config_extra = std::get<detail::ConfiguredCarver$CaveConfig>(v.config_extra);
    } else {
        config_extra = std::get<detail::ConfiguredCarver$CanyonConfig>(v.config_extra);
    }
    j.merge_patch(config_extra);
}
void from_json(const nlohmann::json& j, ConfiguredCarver& v) {
    v.type = j.at("type");
    v.config = j.at("config");
    if (v.type == "canyon" || v.type == "minecraft:canyon") {
        v.config_extra = std::variant<detail::ConfiguredCarver$CaveConfig, detail::ConfiguredCarver$CanyonConfig>(j.at("config").get<detail::ConfiguredCarver$CanyonConfig>());
    } else {
        v.config_extra = std::variant<detail::ConfiguredCarver$CaveConfig, detail::ConfiguredCarver$CanyonConfig>(j.at("config").get<detail::ConfiguredCarver$CaveConfig>());
    }
}

#endif
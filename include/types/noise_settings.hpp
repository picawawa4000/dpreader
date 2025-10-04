#ifndef DPREADER_NOISE_SETTINGS_HPP
#define DPREADER_NOISE_SETTINGS_HPP

#include "../dpreader_fwd.hpp"

#include "common.hpp"
#include "density_function.hpp"
#include "surface_rule.hpp"

namespace detail {
    struct NoiseSettings$GenerationShapeConfig {
        int32_t min_y;
        int32_t height;
        int32_t size_horizontal;
        int32_t size_vertical;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NoiseSettings$GenerationShapeConfig, min_y, height, size_horizontal, size_vertical)

    struct ParameterPoint$Parameters {
        MinAndMax temperature;
        MinAndMax humidity;
        MinAndMax continentalness;
        MinAndMax erosion;
        MinAndMax weirdness;
        MinAndMax depth;
        float offset;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ParameterPoint$Parameters, temperature, humidity, continentalness, erosion, weirdness, depth, offset)
};

struct NoiseSettings {
    int32_t sea_level;
    bool disable_mob_generation;
    bool ore_veins_enabled;
    bool aquifers_enabled;
    bool legacy_random_source;
    BlockState default_block;
    BlockState default_fluid;
    std::vector<detail::ParameterPoint$Parameters> spawn_target;
    detail::NoiseSettings$GenerationShapeConfig noise;
    NoiseRouter noise_router;
    SurfaceRule surface_rule;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(NoiseSettings, sea_level, disable_mob_generation, ore_veins_enabled, aquifers_enabled, legacy_random_source, default_block, default_fluid, spawn_target, noise, noise_router, surface_rule)

#endif
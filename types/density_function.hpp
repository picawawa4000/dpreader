#ifndef DENSITY_FUNCTION_HPP
#define DENSITY_FUNCTION_HPP

#include "../include/nlohmann/json.hpp"

struct DensityFunction {};
void to_json(nlohmann::json& j, const DensityFunction& v) {}
void from_json(const nlohmann::json& j, DensityFunction& v) {}

struct NoiseRouter {
    // since 1.21.9
    std::optional<DensityFunction> preliminary_surface_level;
    // before 1.21.9
    std::optional<DensityFunction> initial_density_without_jaggedness;
    DensityFunction final_density;
    DensityFunction barrier;
    DensityFunction fluid_level_floodedness;
    DensityFunction fluid_level_spread;
    DensityFunction lava;
    DensityFunction vein_toggle;
    DensityFunction vein_ridged;
    DensityFunction vein_gap;
    DensityFunction temperature;
    DensityFunction vegetation;
    DensityFunction continents;
    DensityFunction erosion;
    DensityFunction depth;
    DensityFunction ridges;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(NoiseRouter, preliminary_surface_level, initial_density_without_jaggedness, final_density, barrier, fluid_level_floodedness, fluid_level_spread, lava, vein_toggle, vein_ridged, vein_gap, temperature, vegetation, continents, erosion, depth, ridges)

#endif
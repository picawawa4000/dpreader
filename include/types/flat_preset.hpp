#ifndef DPREADER_FLAT_PRESET_HPP
#define DPREADER_FLAT_PRESET_HPP

#include "../dpreader_fwd.hpp"

#include "common.hpp"

namespace detail {
    struct FlatLevelGeneratorPreset$Settings$Layer {
        int32_t height;
        std::string block;
    };
    struct FlatLevelGeneratorPreset$Settings {
        std::string biome;
        bool lakes;
        bool features;
        StringOr<std::vector<std::string>> structure_overrides;
        std::vector<FlatLevelGeneratorPreset$Settings$Layer> layers;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FlatLevelGeneratorPreset$Settings$Layer, height, block)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FlatLevelGeneratorPreset$Settings, biome, lakes, features, structure_overrides, layers)
}

struct FlatLevelGeneratorPreset {
    std::string display;
    detail::FlatLevelGeneratorPreset$Settings settings;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(FlatLevelGeneratorPreset, display, settings)

#endif
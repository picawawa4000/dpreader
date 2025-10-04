#ifndef DPREADER_PRESET_TYPES_HPP
#define DPREADER_PRESET_TYPES_HPP

#include "../dpreader_fwd.hpp"

#include "common.hpp"
#include "dimension.hpp"
#include "flat_preset.hpp"

struct WorldPreset {
    std::map<std::string, Dimension> dimensions;
};

// MultiNoiseBiomeSourceParameterList
struct MNBSPL {
    std::string preset;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WorldPreset, dimensions)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MNBSPL, preset)

#endif
#ifndef DPREADER_STRUCTURE_TYPES_HPP
#define DPREADER_STRUCTURE_TYPES_HPP

#include <nlohmann/json.hpp>
#include "common.hpp"

struct Structure {

};
void to_json(nlohmann::json& j, const Structure& v) {}
void from_json(const nlohmann::json& j, Structure& v) {}

namespace detail {
    struct StructureSetEntry {
        StringOr<Structure> structure;
        int32_t weight;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StructureSetEntry, structure, weight)

    struct StructureSetPlacement {
        int32_t salt;
        float frequency;
        std::string frequency_reduction_method, type;
        struct ExclusionZone { int32_t chunk_count; std::string other_set; } exclusion_zone;
        std::array<int32_t, 3> locate_offset;
        
    };
};

struct StructureSet {
    
};
void to_json(nlohmann::json& j, const StructureSet& v) {}
void from_json(const nlohmann::json& j, StructureSet& v) {}

struct TemplatePool {};
void to_json(nlohmann::json& j, const TemplatePool& v) {}
void from_json(const nlohmann::json& j, TemplatePool& v) {}

#endif
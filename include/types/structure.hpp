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

    struct StructurePlacement$RandomSpread {
        std::string spread_type = "linear";
        int32_t spacing, separation;
    };
    void to_json(nlohmann::json& j, const StructurePlacement$RandomSpread& v) {
        j["spacing"] = v.spacing;
        j["separation"] = v.separation;
        j["spread_type"] = v.spread_type;
    }
    void from_json(const nlohmann::json& j, StructurePlacement$RandomSpread& v) {
        v.spacing = j.at("spacing");
        v.separation = j.at("separation");
        if (j.contains("spread_type"))
            v.spread_type = j.at("spread_type");
    }
    struct StructurePlacement$ConcentricRings {
        int32_t distance, count, spread;
        StringOr<std::vector<std::string>> preferred_biomes;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StructurePlacement$ConcentricRings, distance, count, spread, preferred_biomes)

    struct StructureSetPlacement$ExclusionZone {
        int32_t chunk_count;
        std::string other_set;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StructureSetPlacement$ExclusionZone, chunk_count, other_set)

    struct StructureSetPlacement {
        int32_t salt;
        float frequency = 1.f;
        std::string frequency_reduction_method = "default", type;
        std::optional<StructureSetPlacement$ExclusionZone> exclusion_zone = std::nullopt;
        std::array<int32_t, 3> locate_offset = {0, 0, 0};
        std::variant<StructurePlacement$RandomSpread, StructurePlacement$ConcentricRings> extra;
    };
    void to_json(nlohmann::json& j, const StructureSetPlacement& v) {
        if (std::holds_alternative<StructurePlacement$RandomSpread>(v.extra))
            j = std::get<StructurePlacement$RandomSpread>(v.extra);
        else
            j = std::get<StructurePlacement$ConcentricRings>(v.extra);
        j["salt"] = v.salt;
        j["type"] = v.type;
        if (v.locate_offset != std::array<int32_t, 3>{0, 0, 0})
            j["locate_offset"] = v.locate_offset;
        if (v.frequency != 1.f)
            j["frequency"] = v.frequency;
        if (v.exclusion_zone.has_value())
            j["exclusion_zone"] = v.exclusion_zone;
        if (v.frequency_reduction_method != "default")
            j["frequency_reduction_method"] = "default";
    }
    void from_json(const nlohmann::json& j, StructureSetPlacement& v) {
        v.salt = j.at("salt");
        v.type = j.at("type");
        if (j.contains("locate_offset"))
            v.locate_offset = j.at("locate_offset");
        if (j.contains("frequency"))
            v.frequency = j.at("frequency");
        if (j.contains("exclusion_zone"))
            v.exclusion_zone = j.at("exclusion_zone");
        if (j.contains("frequency_reduction_method"))
            v.frequency_reduction_method = j.at("frequency_reduction_method");
        if (v.type == "random_spread")
            v.extra = j.get<StructurePlacement$RandomSpread>();
        else // if (v.type == "concentric_rings")
            v.extra = j.get<StructurePlacement$ConcentricRings>();
    }
};

struct StructureSet {
    std::vector<detail::StructureSetEntry> structures;
    detail::StructureSetPlacement placement;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(StructureSet, structures, placement)

struct TemplatePool {};
void to_json(nlohmann::json& j, const TemplatePool& v) {}
void from_json(const nlohmann::json& j, TemplatePool& v) {}

#endif
#ifndef FEATURE_TYPES_HPP
#define FEATURE_TYPES_HPP

#include <iostream>

#include "../include/nlohmann/json.hpp"

#include "common.hpp"
#include "processor_list.hpp"

// juggling all of these types is the strangest thing I have done in a long time

namespace detail {
    // same as above; keep this non-abstract
    struct ConfiguredFeature$Base {};
}
struct ConfiguredFeature { std::string type; /* TODO: this should be a unique_ptr */ std::shared_ptr<detail::ConfiguredFeature$Base> extra; };
void to_json(nlohmann::json& j, const ConfiguredFeature& v);
void from_json(const nlohmann::json& j, ConfiguredFeature& v);

namespace detail {
    struct PlacementModifier {
        virtual ~PlacementModifier() = default;
        virtual const char* get_typename() const = 0;
    };
    struct PlacementModifier$Biome : public PlacementModifier {
        const char* get_typename() const override { return "biome"; }
    };
    void to_json(nlohmann::json&, const PlacementModifier$Biome&) {}
    void from_json(const nlohmann::json&, PlacementModifier$Biome&) {}
    struct PlacementModifier$BlockPredicateFilter : public PlacementModifier {
        BlockPredicate predicate;
        const char* get_typename() const override { return "block_predicate_filter"; }
    };
    struct PlacementModifier$CarvingMask : public PlacementModifier {
        std::string step;
        const char* get_typename() const override { return "carving_mask"; }
    };
    struct PlacementModifier$Count : public PlacementModifier {
        IntProvider count;
        const char* get_typename() const override { return "count"; }
    };
    struct PlacementModifier$CountOnEveryLayer : public PlacementModifier {
        IntProvider count;
        const char* get_typename() const override { return "count_on_every_layer"; }
    };
    struct PlacementModifier$EnvironmentScan : public PlacementModifier {
        std::string direction_of_search;
        int32_t max_steps;
        BlockPredicate target_condition;
        std::optional<BlockPredicate> allowed_search_condition;
        const char* get_typename() const override { return "environment_scan"; }
    };
    struct PlacementModifier$FixedPlacement : public PlacementModifier {
        std::vector<std::array<int32_t, 3>> positions;
        const char* get_typename() const override { return "fixed_placement"; }
    };
    struct PlacementModifier$HeightRange : public PlacementModifier {
        HeightProvider height;
        const char* get_typename() const override { return "height_range"; }
    };
    struct PlacementModifier$Heightmap : public PlacementModifier {
        std::string heightmap;
        const char* get_typename() const override { return "heightmap"; }
    };
    struct PlacementModifier$InSquare : public PlacementModifier {
        const char* get_typename() const override { return "in_square"; }
    };
    void to_json(nlohmann::json&, const PlacementModifier$InSquare&) {}
    void from_json(const nlohmann::json&, PlacementModifier$InSquare&) {}
    struct PlacementModifier$NoiseBasedCount : public PlacementModifier {
        double noise_factor, noise_offset = 0;
        int32_t noise_to_count_ratio;
        const char* get_typename() const override { return "noise_based_count"; }
    };
    struct PlacementModifier$NoiseThresholdCount : public PlacementModifier {
        double noise_level;
        int32_t below_noise, above_noise;
        const char* get_typename() const override { return "noise_threshold_count"; }
    };
    struct PlacementModifier$RandomOffset : public PlacementModifier {
        IntProvider xz_spread, y_spread;
        const char* get_typename() const override { return "random_offset"; }
    };
    struct PlacementModifier$RarityFilter : public PlacementModifier {
        int32_t chance;
        const char* get_typename() const override { return "rarity_filter"; }
    };
    struct PlacementModifier$SurfaceRelativeThresholdFilter : public PlacementModifier {
        std::string heightmap;
        int32_t min_inclusive = std::numeric_limits<int32_t>::min(), max_inclusive = std::numeric_limits<int32_t>::max();
        const char* get_typename() const override { return "surface_relative_threshold_filter"; }
    };
    struct PlacementModifier$SurfaceWaterDepthFilter : public PlacementModifier {
        int32_t max_water_depth;
        const char* get_typename() const override { return "surface_water_depth_filter"; }
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$BlockPredicateFilter, predicate)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$CarvingMask, step)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$Count, count)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$CountOnEveryLayer, count)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(PlacementModifier$EnvironmentScan, direction_of_search, max_steps, target_condition, allowed_search_condition)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$FixedPlacement, positions)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$HeightRange, height)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$Heightmap, heightmap)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$NoiseBasedCount, noise_factor, noise_offset, noise_to_count_ratio)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$NoiseThresholdCount, noise_level, below_noise, above_noise)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$RandomOffset, xz_spread, y_spread)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$RarityFilter, chance)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(PlacementModifier$SurfaceRelativeThresholdFilter, heightmap, min_inclusive, max_inclusive)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlacementModifier$SurfaceWaterDepthFilter, max_water_depth)
};
struct PlacedFeature {
    /// TODO: these should all be unique_ptrs
    detail::StringOr<ConfiguredFeature> feature;
    std::vector<std::shared_ptr<detail::PlacementModifier>> placement;
};
void to_json(nlohmann::json& j, const PlacedFeature& v) {
    j["feature"] = v.feature;
    nlohmann::json modifiers = {{}};
    for (const std::shared_ptr<detail::PlacementModifier>& modifier : v.placement) {
        nlohmann::json modifier_j{};
        std::string type = modifier->get_typename();
        if (type == "block_predicate_filter") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$BlockPredicateFilter*>(modifier.get());
        } else if (type == "carving_mask") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$CarvingMask*>(modifier.get());
        } else if (type == "count") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$Count*>(modifier.get());
        } else if (type == "count_on_every_layer") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$CountOnEveryLayer*>(modifier.get());
        } else if (type == "environment_scan") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$EnvironmentScan*>(modifier.get());
        } else if (type == "fixed_placement") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$FixedPlacement*>(modifier.get());
        } else if (type == "heightmap") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$Heightmap*>(modifier.get());
        } else if (type == "height_range") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$HeightRange*>(modifier.get());
        } else if (type == "noise_based_count") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$NoiseBasedCount*>(modifier.get());
        } else if (type == "noise_threshold_count") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$NoiseThresholdCount*>(modifier.get());
        } else if (type == "random_offset") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$RandomOffset*>(modifier.get());
        } else if (type == "rarity_filter") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$RarityFilter*>(modifier.get());
        } else if (type == "surface_relative_threshold_filter") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$SurfaceRelativeThresholdFilter*>(modifier.get());
        } else if (type == "surface_water_depth_filter") {
            modifier_j = *reinterpret_cast<detail::PlacementModifier$SurfaceWaterDepthFilter*>(modifier.get());
        } else throw std::runtime_error("Error in serialization of PlacedFeature: unknown type name " + type);
        modifier_j["type"] = type;
    }
    j["placement"] = modifiers;
}
void from_json(const nlohmann::json& j, PlacedFeature& v) {
    v.feature = j.at("feature");
    v.placement.reserve(j.size());
    for (const nlohmann::json& placement : j.at("placement")) {
        std::cout << std::setw(4) << placement << std::endl;
        std::string type = placement.at("type").get<std::string>();
        checkns(type);
        if (type == "biome") {
            v.placement.emplace_back(new detail::PlacementModifier$Biome());
        } else if (type == "block_predicate_filter") {
            v.placement.emplace_back(new detail::PlacementModifier$BlockPredicateFilter(std::move(placement.get<detail::PlacementModifier$BlockPredicateFilter>())));
        } else if (type == "carving_mask") {
            v.placement.emplace_back(new detail::PlacementModifier$CarvingMask(std::move(placement.get<detail::PlacementModifier$CarvingMask>())));
        } else if (type == "count") {
            v.placement.emplace_back(new detail::PlacementModifier$Count(std::move(placement.get<detail::PlacementModifier$Count>())));
        } else if (type == "count_on_every_layer") {
            v.placement.emplace_back(new detail::PlacementModifier$CountOnEveryLayer(std::move(placement.get<detail::PlacementModifier$CountOnEveryLayer>())));
        } else if (type == "environment_scan") {
            v.placement.emplace_back(new detail::PlacementModifier$EnvironmentScan(std::move(placement.get<detail::PlacementModifier$EnvironmentScan>())));
        } else if (type == "fixed_placement") {
            v.placement.emplace_back(new detail::PlacementModifier$FixedPlacement(std::move(placement.get<detail::PlacementModifier$FixedPlacement>())));
        } else if (type == "height_range") {
            v.placement.emplace_back(new detail::PlacementModifier$HeightRange(std::move(placement.get<detail::PlacementModifier$HeightRange>())));
        } else if (type == "heightmap") {
            v.placement.emplace_back(new detail::PlacementModifier$Heightmap(std::move(placement.get<detail::PlacementModifier$Heightmap>())));
        } else if (type == "in_square") {
            v.placement.emplace_back(new detail::PlacementModifier$InSquare());
        } else if (type == "noise_based_count") {
            v.placement.emplace_back(new detail::PlacementModifier$NoiseBasedCount(std::move(placement.get<detail::PlacementModifier$NoiseBasedCount>())));
        } else if (type == "noise_threshold_count") {
            v.placement.emplace_back(new detail::PlacementModifier$NoiseThresholdCount(std::move(placement.get<detail::PlacementModifier$NoiseThresholdCount>())));
        } else if (type == "random_offset") {
            v.placement.emplace_back(new detail::PlacementModifier$RandomOffset(std::move(placement.get<detail::PlacementModifier$RandomOffset>())));
        } else if (type == "rarity_filter") {
            v.placement.emplace_back(new detail::PlacementModifier$RarityFilter(std::move(placement.get<detail::PlacementModifier$RarityFilter>())));
        } else if (type == "surface_relative_threshold_filter") {
            v.placement.emplace_back(new detail::PlacementModifier$SurfaceRelativeThresholdFilter(std::move(placement.get<detail::PlacementModifier$SurfaceRelativeThresholdFilter>())));
        } else if (type == "surface_water_depth_filter") {
            v.placement.emplace_back(new detail::PlacementModifier$SurfaceWaterDepthFilter(std::move(placement.get<detail::PlacementModifier$SurfaceWaterDepthFilter>())));
        } else throw std::runtime_error("Error in deserialization of PlacedFeature: unknown type name " + type);
    }
}

namespace detail {
    /// TODO:
    struct ConfiguredFeature$Target {
        BlockState state;
        // RuleTest target;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Target, state/*, target*/)

    namespace tree {
        struct MinimumSize$TwoLayersFeatureSize {
            int32_t limit = 1, lower_size = 0, upper_size = 1;
        };
        struct MinimumSize$ThreeLayersFeatureSize {
            int32_t limit = 1, upper_limit = 1, lower_size = 0, middle_size = 1, upper_size = 1;
        };
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MinimumSize$TwoLayersFeatureSize, limit, lower_size, upper_size)
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MinimumSize$ThreeLayersFeatureSize, limit, upper_limit, lower_size, middle_size, upper_size)
        struct MinimumSize {
            std::optional<float> min_clipped_height;
            std::variant<MinimumSize$TwoLayersFeatureSize, MinimumSize$ThreeLayersFeatureSize> provider;
        };
        void to_json(nlohmann::json& j, const MinimumSize& v) {
            if (std::holds_alternative<MinimumSize$TwoLayersFeatureSize>(v.provider)) {
                j = std::get<MinimumSize$TwoLayersFeatureSize>(v.provider);
                j["type"] = "two_layers_feature_size";
            } else {
                j = std::get<MinimumSize$ThreeLayersFeatureSize>(v.provider);
                j["type"] = "three_layers_feature_size";
            }
            
            if (v.min_clipped_height) j["min_clipped_height"] = v.min_clipped_height;
        }
        void from_json(const nlohmann::json& j, MinimumSize& v) {
            if (j.at("type") == "two_layers_feature_size") {
                v.provider = j.get<MinimumSize$TwoLayersFeatureSize>();
            } else {
                v.provider = j.get<MinimumSize$ThreeLayersFeatureSize>();
            }
            if (j.contains("min_clipped_height"))
                v.min_clipped_height = j.at("min_clipped_height");
        }

        struct TrunkPlacer$Base { virtual ~TrunkPlacer$Base() = default; };
        struct TrunkPlacer$BendingTrunkPlacer : public TrunkPlacer$Base {
            IntProvider bend_length;
            int32_t min_height_for_leaves = 1;
        };
        struct TrunkPlacer$UpwardsBranchingTrunkPlacer : public TrunkPlacer$Base {
            IntProvider extra_branch_steps, extra_branch_length;
            float place_branch_per_log_probability;
            StringOr<std::vector<std::string>> can_grow_through;
        };
        struct TrunkPlacer$CherryTrunkPlacer : public TrunkPlacer$Base {
            IntProvider branch_count, branch_horizontal_length, branch_end_offset_from_top, branch_start_offset_from_top;
        };
        struct TrunkPlacer {
            std::string type;
            int32_t base_height, height_rand_a, height_rand_b;
            /* TODO: this should be a unique_ptr */ std::shared_ptr<TrunkPlacer$Base> extra;
        };
        void to_json(nlohmann::json& j, const TrunkPlacer& v) {
            j["type"] = v.type;
            j["base_height"] = v.base_height;
            j["height_rand_a"] = v.height_rand_a;
            j["height_rand_b"] = v.height_rand_b;
            if (v.type == "bending_trunk_placer") {
                TrunkPlacer$BendingTrunkPlacer * extra = reinterpret_cast<TrunkPlacer$BendingTrunkPlacer*>(v.extra.get());
                j["bend_length"] = extra->bend_length;
                j["min_height_for_leaves"] = extra->min_height_for_leaves;
            } else if (v.type == "upwards_branching_trunk_placer") {
                TrunkPlacer$UpwardsBranchingTrunkPlacer * extra = reinterpret_cast<TrunkPlacer$UpwardsBranchingTrunkPlacer*>(v.extra.get());
                j["can_grow_through"] = extra->can_grow_through;
                j["extra_branch_length"] = extra->extra_branch_length;
                j["extra_branch_steps"] = extra->extra_branch_steps;
                j["place_branch_per_log_probability"] = extra->place_branch_per_log_probability;
            } else if (v.type == "cherry_trunk_placer") {
                TrunkPlacer$CherryTrunkPlacer * extra = reinterpret_cast<TrunkPlacer$CherryTrunkPlacer*>(v.extra.get());
                j["branch_count"] = extra->branch_count;
                j["branch_end_offset_from_top"] = extra->branch_end_offset_from_top;
                j["branch_start_offset_from_top"] = extra->branch_start_offset_from_top;
                j["branch_horizontal_length"] = extra->branch_horizontal_length;
            }
        }
        void from_json(const nlohmann::json& j, TrunkPlacer& v) {
            v.type = j.at("type").get<std::string>();
            v.base_height = j.at("base_height").get<int32_t>();
            v.height_rand_a = j.at("height_rand_a").get<int32_t>();
            v.height_rand_b = j.at("height_rand_b").get<int32_t>();
            /// TODO: operate directly on v.extra instead of on a separate ptr
            if (v.type == "bending_trunk_placer") {
                std::unique_ptr<TrunkPlacer$BendingTrunkPlacer> extra = std::make_unique<TrunkPlacer$BendingTrunkPlacer>();
                extra->bend_length = j.at("bend_length").get<IntProvider>();
                extra->min_height_for_leaves = j.at("min_height_for_leaves").get<int32_t>();
                v.extra = std::move(extra);
            } else if (v.type == "upwards_branching_trunk_placer") {
                std::unique_ptr<TrunkPlacer$UpwardsBranchingTrunkPlacer> extra = std::make_unique<TrunkPlacer$UpwardsBranchingTrunkPlacer>();
                extra->can_grow_through = j.at("can_grow_through").get<StringOr<std::vector<std::string>>>();
                extra->extra_branch_length = j.at("extra_branch_length").get<IntProvider>();
                extra->extra_branch_steps = j.at("extra_branch_steps").get<IntProvider>();
                extra->place_branch_per_log_probability = j.at("place_branch_per_log_probability").get<float>();
                v.extra = std::move(extra);
            } else if (v.type == "cherry_trunk_placer") {
                std::unique_ptr<TrunkPlacer$CherryTrunkPlacer> extra = std::make_unique<TrunkPlacer$CherryTrunkPlacer>();
                extra->branch_count = j.at("branch_count").get<IntProvider>();
                extra->branch_end_offset_from_top = j.at("branch_end_offset_from_top").get<IntProvider>();
                extra->branch_horizontal_length = j.at("branch_horizontal_length").get<IntProvider>();
                extra->branch_start_offset_from_top = j.at("branch_start_offset_from_top").get<IntProvider>();
                v.extra = std::move(extra);
            } else v.extra = std::make_unique<TrunkPlacer$Base>();
        }

        struct FoliagePlacer$Base { virtual ~FoliagePlacer$Base() = default; };
        struct FoliagePlacer$IntHeight : public FoliagePlacer$Base { int32_t height; };
        struct FoliagePlacer$Spruce : public FoliagePlacer$Base { IntProvider trunk_height; };
        struct FoliagePlacer$Pine : public FoliagePlacer$Base { IntProvider height; };
        struct FoliagePlacer$MegaPine : public FoliagePlacer$Base { IntProvider crown_height; };
        struct FoliagePlacer$RandomSpread : public FoliagePlacer$Base { IntProvider foliage_height; int32_t leaf_placement_attempts; };
        struct FoliagePlacer$Cherry : public FoliagePlacer$Base { IntProvider height; float wide_bottom_layer_hole_chance, corner_hole_chance, hanging_leaves_chance, hanging_leaves_extension_chance; };
        struct FoliagePlacer {
            std::string type;
            IntProvider radius, offset;
            /* TODO: this should be a unique_ptr */ std::shared_ptr<FoliagePlacer$Base> extra;
        };
        void to_json(nlohmann::json& j, const FoliagePlacer& v) {
            j["type"] = v.type;
            j["radius"] = v.radius;
            j["offset"] = v.offset;
            if (v.type == "blob_foliage_placer" || v.type == "bush_foliage_placer" || v.type == "fancy_foliage_placer" || v.type == "jungle_foliage_placer") {
                j["height"] = reinterpret_cast<FoliagePlacer$IntHeight*>(v.extra.get())->height;
            } else if (v.type == "spruce_foliage_placer") {
                j["trunk_height"] = reinterpret_cast<FoliagePlacer$Spruce*>(v.extra.get())->trunk_height;
            } else if (v.type == "pine_foliage_placer") {
                j["height"] = reinterpret_cast<FoliagePlacer$Pine*>(v.extra.get())->height;
            } else if (v.type == "mega_pine_foliage_placer") {
                j["crown_height"] = reinterpret_cast<FoliagePlacer$MegaPine*>(v.extra.get())->crown_height;
            } else if (v.type == "random_spread_foliage_placer") {
                FoliagePlacer$RandomSpread * extra = reinterpret_cast<FoliagePlacer$RandomSpread*>(v.extra.get());
                j["foliage_height"] = extra->foliage_height;
                j["leaf_placement_attempts"] = extra->leaf_placement_attempts;
            } else if (v.type == "cherry_foliage_placer") {
                FoliagePlacer$Cherry * extra = reinterpret_cast<FoliagePlacer$Cherry*>(v.extra.get());
                j["height"] = extra->height;
                j["corner_hole_chance"] = extra->corner_hole_chance;
                j["hanging_leaves_chance"] = extra->hanging_leaves_chance;
                j["hanging_leaves_extension_chance"] = extra->hanging_leaves_extension_chance;
                j["wide_bottom_layer_hole_chance"] = extra->wide_bottom_layer_hole_chance;
            }
        }
        void from_json(const nlohmann::json& j, FoliagePlacer& v) {
            v.type = j.at("type").get<std::string>();
            v.radius = j.at("radius").get<IntProvider>();
            v.offset = j.at("offset").get<IntProvider>();
            if (v.type == "blob_foliage_placer" || v.type == "bush_foliage_placer" || v.type == "fancy_foliage_placer" || v.type == "jungle_foliage_placer") {
                std::unique_ptr<FoliagePlacer$IntHeight> extra = std::make_unique<FoliagePlacer$IntHeight>();
                extra->height = j.at("height").get<int32_t>();
                v.extra = std::move(extra);
            } else if (v.type == "spruce_foliage_placer") {
                std::unique_ptr<FoliagePlacer$Spruce> extra = std::make_unique<FoliagePlacer$Spruce>();
                extra->trunk_height = j.at("trunk_height").get<IntProvider>();
                v.extra = std::move(extra);
            } else if (v.type == "pine_foliage_placer") {
                std::unique_ptr<FoliagePlacer$Pine> extra = std::make_unique<FoliagePlacer$Pine>();
                extra->height = j.at("height").get<IntProvider>();
                v.extra = std::move(extra);
            } else if (v.type == "mega_pine_foliage_placer") {
                std::unique_ptr<FoliagePlacer$MegaPine> extra = std::make_unique<FoliagePlacer$MegaPine>();
                extra->crown_height = j.at("crown_height").get<IntProvider>();
                v.extra = std::move(extra);
            } else if (v.type == "random_spread_foliage_placer") {
                std::unique_ptr<FoliagePlacer$RandomSpread> extra = std::make_unique<FoliagePlacer$RandomSpread>();
                extra->foliage_height = j.at("foliage_height").get<IntProvider>();
                extra->leaf_placement_attempts = j.at("leaf_placement_attempts").get<int32_t>();
                v.extra = std::move(extra);
            } else if (v.type == "cherry_foliage_placer") {
                std::unique_ptr<FoliagePlacer$Cherry> extra = std::make_unique<FoliagePlacer$Cherry>();
                extra->height = j.at("height").get<IntProvider>();
                extra->corner_hole_chance = j.at("corner_hole_chance").get<float>();
                extra->wide_bottom_layer_hole_chance = j.at("wide_bottom_layer_hole_chance").get<float>();
                extra->hanging_leaves_chance = j.at("hanging_leaves_chance").get<float>();
                extra->hanging_leaves_extension_chance = j.at("hanging_leaves_extension_chance").get<float>();
                v.extra = std::move(extra);
            } else v.extra = std::make_unique<FoliagePlacer$Base>();
        }

        struct RootPlacer$AboveRootPlacement {
            BlockStateProvider above_root_provider;
            float above_root_placement_chance;
        };
        struct RootPlacer$MangroveRootPlacement {
            int32_t max_root_width, max_root_length;
            float random_skew_chance;
            StringOr<std::vector<std::string>> can_grow_through, muddy_roots_in;
            BlockStateProvider muddy_roots_provider;
        };
        struct RootPlacer {
            BlockStateProvider root_provider;
            IntProvider trunk_offset_y;
            std::optional<RootPlacer$AboveRootPlacement> above_root_placement;
            RootPlacer$MangroveRootPlacement mangrove_root_placement;
        };

        struct Decorator$Base { virtual ~Decorator$Base() = default; virtual const char* get_typename() const = 0; };
        struct Decorator$AlterGround : public Decorator$Base { BlockStateProvider provider; virtual const char* get_typename() const {return "alter_ground";} };
        struct Decorator$AttachedToLeaves : public Decorator$Base {
            float probability;
            int32_t exclusion_radius_xz, exclusion_radius_y, required_empty_blocks;
            BlockStateProvider block_provider;
            std::vector<std::string> directions;
            virtual const char* get_typename() const {return "attached_to_leaves";}
        };
        struct Decorator$AttachedToLogs : public Decorator$Base {
            float probability;
            BlockStateProvider block_provider;
            std::vector<std::string> directions;
            virtual const char* get_typename() const {return "attached_to_logs";}
        };
        struct Decorator$Beehive : public Decorator$Base { float probability; virtual const char* get_typename() const {return "beehive";} };
        struct Decorator$Cocoa : public Decorator$Base { float probability; virtual const char* get_typename() const {return "cocoa";} };
        struct Decorator$CreakingHeart : public Decorator$Base { float probability; virtual const char* get_typename() const {return "creaking_heart";} };
        struct Decorator$LeaveVine : public Decorator$Base { float probability; virtual const char* get_typename() const {return "leave_vine";} };
        struct Decorator$PaleMoss : public Decorator$Base { float leaves_probability, trunk_probability, ground_probability; virtual const char* get_typename() const {return "pale_moss";} };
        struct Decorator$PlaceOnGround : public Decorator$Base { int32_t tries, radius, height; BlockStateProvider block_state_provider; virtual const char* get_typename() const {return "place_on_ground";} };
        struct Decorator$TrunkVine : public Decorator$Base { virtual const char* get_typename() const {return "trunk_vine";} };
        struct Decorator { /* TODO: this should be a unique_ptr */ std::shared_ptr<Decorator$Base> decorator; };
        void to_json(nlohmann::json& j, const Decorator& v) {
            std::string type = v.decorator->get_typename();
            j["type"] = type;
            if (type == "alter_ground") {
                j["provider"] = reinterpret_cast<Decorator$AlterGround*>(v.decorator.get())->provider;
            } else if (type == "attached_to_leaves") {
                Decorator$AttachedToLeaves * decorator = reinterpret_cast<Decorator$AttachedToLeaves*>(v.decorator.get());
                j["block_provider"] = decorator->block_provider;
                j["directions"] = decorator->directions;
                j["exclusion_radius_xz"] = decorator->exclusion_radius_xz;
                j["exclusion_radius_y"] = decorator->exclusion_radius_y;
                j["probability"] = decorator->probability;
                j["required_empty_blocks"] = decorator->required_empty_blocks;
            } else if (type == "attached_to_logs") {
                Decorator$AttachedToLogs * decorator = reinterpret_cast<Decorator$AttachedToLogs*>(v.decorator.get());
                j["block_provider"] = decorator->block_provider;
                j["directions"] = decorator->directions;
                j["probability"] = decorator->probability;
            } else if (type == "beehive") {
                j["probability"] = reinterpret_cast<Decorator$Beehive*>(v.decorator.get())->probability;
            } else if (type == "cocoa") {
                j["probability"] = reinterpret_cast<Decorator$Cocoa*>(v.decorator.get())->probability;
            } else if (type == "creaking_heart") {
                j["probability"] = reinterpret_cast<Decorator$CreakingHeart*>(v.decorator.get())->probability;
            } else if (type == "leave_vine") {
                j["probability"] = reinterpret_cast<Decorator$LeaveVine*>(v.decorator.get())->probability;
            } else if (type == "pale_moss") {
                Decorator$PaleMoss * decorator = reinterpret_cast<Decorator$PaleMoss*>(v.decorator.get());
                j["leaves_probability"] = decorator->leaves_probability;
                j["trunk_probability"] = decorator->trunk_probability;
                j["ground_probability"] = decorator->ground_probability;
            } else if (type == "place_on_ground") {
                Decorator$PlaceOnGround * decorator = reinterpret_cast<Decorator$PlaceOnGround*>(v.decorator.get());
                j["tries"] = decorator->tries;
                j["radius"] = decorator->radius;
                j["height"] = decorator->height;
                j["block_state_provider"] = decorator->block_state_provider;
            } // trunk_vine has no extra fields
        }
        void from_json(const nlohmann::json& j, Decorator& v) {
            std::string type = j.at("type").get<std::string>();
            if (type == "alter_ground") {
                std::unique_ptr<Decorator$AlterGround> decorator = std::make_unique<Decorator$AlterGround>();
                decorator->provider = j["provider"];
                v.decorator = std::move(decorator);
            } else if (type == "attached_to_leaves") {
                std::unique_ptr<Decorator$AttachedToLeaves> decorator = std::make_unique<Decorator$AttachedToLeaves>();
                decorator->block_provider = j["block_provider"].get<BlockStateProvider>();
                decorator->directions = j["directions"].get<std::vector<std::string>>();
                decorator->exclusion_radius_xz = j["exclusion_radius_xz"].get<int32_t>();
                decorator->exclusion_radius_y = j["exclusion_radius_y"].get<int32_t>();
                decorator->probability = j["probability"].get<float>();
                decorator->required_empty_blocks = j["probability"].get<int32_t>();
                v.decorator = std::move(decorator);
            } else if (type == "attached_to_logs") {
                std::unique_ptr<Decorator$AttachedToLogs> decorator = std::make_unique<Decorator$AttachedToLogs>();
                decorator->block_provider = j["block_provider"].get<BlockStateProvider>();
                decorator->directions = j["directions"].get<std::vector<std::string>>();
                decorator->probability = j["probability"].get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "beehive") {
                std::unique_ptr<Decorator$Beehive> decorator = std::make_unique<Decorator$Beehive>();
                decorator->probability = j.at("probability").get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "cocoa") {
                std::unique_ptr<Decorator$Cocoa> decorator = std::make_unique<Decorator$Cocoa>();
                decorator->probability = j.at("probability").get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "creaking_heart") {
                std::unique_ptr<Decorator$CreakingHeart> decorator = std::make_unique<Decorator$CreakingHeart>();
                decorator->probability = j.at("probability").get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "leave_vine") {
                std::unique_ptr<Decorator$LeaveVine> decorator = std::make_unique<Decorator$LeaveVine>();
                decorator->probability = j.at("probability").get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "pale_moss") {
                std::unique_ptr<Decorator$PaleMoss> decorator = std::make_unique<Decorator$PaleMoss>();
                decorator->leaves_probability = j.at("probability").get<float>();
                decorator->ground_probability = j.at("probability").get<float>();
                decorator->trunk_probability = j.at("probability").get<float>();
                v.decorator = std::move(decorator);
            } else if (type == "place_on_ground") {
                std::unique_ptr<Decorator$PlaceOnGround> decorator = std::make_unique<Decorator$PlaceOnGround>();
                decorator->tries = j.at("tries").get<int32_t>();
                decorator->height = j.at("height").get<int32_t>();
                decorator->radius = j.at("radius").get<int32_t>();
                decorator->block_state_provider = j.at("block_state_provider").get<BlockStateProvider>();
                v.decorator = std::move(decorator);
            } else if (type == "trunk_vine") {
                std::unique_ptr<Decorator$TrunkVine> decorator = std::make_unique<Decorator$TrunkVine>();
                v.decorator = std::move(decorator);
            }
        }

        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RootPlacer$AboveRootPlacement, above_root_provider, above_root_placement_chance)
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RootPlacer$MangroveRootPlacement, max_root_width, max_root_length, random_skew_chance, can_grow_through, muddy_roots_in, muddy_roots_provider)
        NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RootPlacer, root_provider, trunk_offset_y, above_root_placement, mangrove_root_placement)
    };

    struct ConfiguredFeature$BasaltColumns : public ConfiguredFeature$Base { IntProvider reach, height; };
    struct ConfiguredFeature$BlockColumn$Layer {
        IntProvider height;
        BlockStateProvider provider;
    };
    struct ConfiguredFeature$BlockColumn : public ConfiguredFeature$Base {
        std::string direction;
        BlockPredicate allowed_placement;
        bool prioritize_tip;
        std::vector<ConfiguredFeature$BlockColumn$Layer> layers;
    };
    struct ConfiguredFeature$BlockPile : public ConfiguredFeature$Base { BlockStateProvider state_provider; };
    struct ConfiguredFeature$DeltaFeature : public ConfiguredFeature$Base { BlockState contents, rim; IntProvider size, rim_size; };
    struct ConfiguredFeature$Disk$StateProvider$Rule {
        BlockPredicate if_true;
        BlockStateProvider then;
    };
    struct ConfiguredFeature$Disk$StateProvider {
        BlockStateProvider fallback;
        std::vector<ConfiguredFeature$Disk$StateProvider$Rule> rules;
    };
    struct ConfiguredFeature$Disk : public ConfiguredFeature$Base {
        ConfiguredFeature$Disk$StateProvider state_provider;
        IntProvider radius;
        int32_t half_height;
        BlockPredicate target;
    };
    struct ConfiguredFeature$DripstoneCluster : public ConfiguredFeature$Base {
        int32_t floor_to_ceiling_search_range, max_stalagmite_stalactite_height_diff, height_deviation, max_distance_from_edge_affecting_chance_of_dripstone_column, max_distance_from_center_affecting_height_bias;
        IntProvider height, radius, dripstone_block_layer_thickness;
        float chance_of_dripstone_column_at_max_distance_from_center;
        FloatProvider density, wetness;
    };
    struct ConfiguredFeature$EndGateway : public ConfiguredFeature$Base { bool exact; std::optional<std::array<int32_t, 3>> exit; };
    struct ConfiguredFeature$EndSpike$Spike : public ConfiguredFeature$Base {
        int32_t centerX, centerZ, radius, height;
        bool guarded;
    };
    struct ConfiguredFeature$EndSpike : public ConfiguredFeature$Base {
        bool crystal_invulnerable = false;
        std::optional<std::array<int32_t, 3>> crystal_beam_target;
        std::vector<ConfiguredFeature$EndSpike$Spike> spikes;
    };
    struct ConfiguredFeature$FillLayer : public ConfiguredFeature$Base { BlockState state; int32_t height; };
    struct ConfiguredFeature$Flower : public ConfiguredFeature$Base {
        int32_t tries = 128;
        int32_t xz_spread = 7;
        int32_t y_spread = 3;
        StringOr<PlacedFeature> feature;
    };
    struct ConfiguredFeature$FallenTree : public ConfiguredFeature$Base {
        BlockStateProvider trunk_provider;
        IntProvider log_length;
        std::vector<tree::Decorator> log_decorators, stump_decorators;
    };
    struct ConfiguredFeature$Fossil : public ConfiguredFeature$Base {
        std::vector<std::string> fossil_structures, overlay_structures;
        StringOr<ProcessorList> fossil_processors, overlay_processors;
        int32_t max_empty_corners_allowed;
    };
    struct ConfiguredFeature$Geode$Blocks {
        BlockStateProvider filling_provider, inner_layer_provider, alternate_inner_layer_provider, middle_layer_provider, outer_layer_provider;
        std::vector<BlockState> inner_placements;
        std::string cannot_replace, invalid_blocks;
    };
    struct ConfiguredFeature$Geode$Layers {
        double filling = 1.7;
        double inner_layer = 2.2;
        double middle_layer = 3.2;
        double outer_layer = 4.2;
    };
    struct ConfiguredFeature$Geode$Crack {
        double generate_crack_chance = 1.0;
        double base_crack_size = 2.0;
        int32_t crack_point_offset = 2;
    };
    struct ConfiguredFeature$Geode : public ConfiguredFeature$Base {
        ConfiguredFeature$Geode$Blocks blocks;
        ConfiguredFeature$Geode$Layers layers;
        ConfiguredFeature$Geode$Crack crack;
        double noise_multiplier = 0.05;
        double use_potential_placements_chance = 0.35;
        double use_alternate_layer0_chance = 0.0;
        bool placements_require_layer0_alternate = true;
        IntProvider outer_wall_distance = {.provider=std::make_unique<IntProvider$Uniform>(4, 5)};
        IntProvider distribution_points = {.provider=std::make_unique<IntProvider$Uniform>(3, 4)};
        IntProvider point_offset = {.provider=std::make_unique<IntProvider$Uniform>(1, 2)};
        int32_t invalid_blocks_threshold;
        int32_t min_gen_offset = -16;
        int32_t max_gen_offset = 16;
    };
    struct ConfiguredFeature$HugeBrownMushroom : public ConfiguredFeature$Base { BlockStateProvider cap_provider, stem_provider; int32_t foliage_radius = 2; };
    struct ConfiguredFeature$HugeFungus : public ConfiguredFeature$Base {
        BlockState hat_state, decor_state, stem_state, valid_base_block;
        bool planted = false;
        BlockPredicate replaceable_blocks;
    };
    struct ConfiguredFeature$HugeRedMushroom : public ConfiguredFeature$Base { BlockStateProvider cap_provider, stem_provider; int32_t foliage_radius = 2; };
    struct ConfiguredFeature$Lake : public ConfiguredFeature$Base { BlockStateProvider fluid, barrier; };
    struct ConfiguredFeature$LargeDripstone : public ConfiguredFeature$Base {
        int32_t floor_to_ceiling_search_range = 30;
        int32_t min_radius_for_wind;
        float min_bluntness_for_wind, max_column_radius_to_cave_height_ratio;
        IntProvider column_radius;
        FloatProvider height_scale, stalactite_bluntness, stalagmite_bluntness, wind_speed;
    };
    struct ConfiguredFeature$MultifaceGrowth : public ConfiguredFeature$Base {
        std::string block = "minecraft:glow_lichen";
        int32_t search_range;
        float chance_of_spreading;
        bool can_place_on_floor, can_place_on_ceiling, can_place_on_wall;
        StringOr<std::vector<std::string>> can_be_placed_on;
    };
    struct ConfiguredFeature$NetherForestVegetation : public ConfiguredFeature$Base { int32_t spread_width, spread_height; BlockStateProvider state_provider; };
    struct ConfiguredFeature$NetherrackReplaceBlobs : public ConfiguredFeature$Base { BlockState state, target; IntProvider radius; };
    struct ConfiguredFeature$Ore : public ConfiguredFeature$Base {
        int32_t size;
        float discard_chance_on_air_exposure;
        std::vector<ConfiguredFeature$Target> targets;
    };
    struct ConfiguredFeature$PointedDripstone : public ConfiguredFeature$Base { float chance_of_taller_dripstone, chance_of_directional_spread, chance_of_spread_radius2, chance_of_spread_radius3; };
    struct ConfiguredFeature$ProbabilityBased : public ConfiguredFeature$Base { float probability; };
    struct ConfiguredFeature$RandomBooleanSelector : public ConfiguredFeature$Base {
        StringOr<PlacedFeature> feature_false, feature_true;
    };
    struct ConfiguredFeature$RandomSelector$Entry {
        StringOr<PlacedFeature> feature;
        float chance;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$RandomSelector$Entry, feature, chance)
    struct ConfiguredFeature$RandomSelector : public ConfiguredFeature$Base {
        StringOr<PlacedFeature> default_feature; // real name: default
        std::vector<ConfiguredFeature$RandomSelector$Entry> features;
    };
    void to_json(nlohmann::json& j, const ConfiguredFeature$RandomSelector& v) {
        j["features"] = v.features;
        j["default"] = v.default_feature;
    }
    void from_json(const nlohmann::json& j, ConfiguredFeature$RandomSelector& v) {
        v.features = j.at("features").get<std::vector<ConfiguredFeature$RandomSelector$Entry>>();
        v.default_feature = j.at("default").get<StringOr<PlacedFeature>>();
    }
    struct ConfiguredFeature$ReplaceSingleBlock : public ConfiguredFeature$Base { std::vector<ConfiguredFeature$Target> targets; };
    struct ConfiguredFeature$RootSystem : public ConfiguredFeature$Base {
        int32_t required_vertical_space_for_tree, root_radius, root_placement_attempts, root_column_max_height, hanging_root_radius, hanging_roots_vertical_span, hanging_root_placement_attempts, allowed_vertical_water_for_tree;
        std::string root_replaceable;
        BlockStateProvider root_state_provider, hanging_root_state_provider;
        BlockPredicate allowed_tree_position;
        PlacedFeature feature;
    };
    struct ConfiguredFeature$SculkPatch : public ConfiguredFeature$Base {
        int32_t charge_count, amount_per_charge, spread_attempts, growth_rounds, spread_rounds;
        IntProvider extra_rare_growths;
        float catalyst_chance;
    };
    struct ConfiguredFeature$SeaPickle : public ConfiguredFeature$Base { IntProvider count; };
    // different from SingleBlockState so that they can both be described with macros
    struct ConfiguredFeature$SimpleBlock : public ConfiguredFeature$Base { BlockState to_place; };
    struct ConfiguredFeature$SimpleRandomSelector : public ConfiguredFeature$Base {
        std::variant<StringOr<PlacedFeature>, std::vector<StringOr<PlacedFeature>>> features;
    };
    void to_json(nlohmann::json& j, const ConfiguredFeature$SimpleRandomSelector& v) {
        if (std::holds_alternative<StringOr<PlacedFeature>>(v.features)) {
            j["features"] = std::get<StringOr<PlacedFeature>>(v.features);
        } else {
            j["features"] = std::get<std::vector<StringOr<PlacedFeature>>>(v.features);
        }
    }
    void from_json(const nlohmann::json& j, ConfiguredFeature$SimpleRandomSelector& v) {
        nlohmann::json features = j.at("features");
        if (features.is_string() || features.is_object()) {
            v.features = features.get<StringOr<PlacedFeature>>();
        } else {
            v.features = features.get<std::vector<StringOr<PlacedFeature>>>();
        }
    }
    struct ConfiguredFeature$SingleBlockState : public ConfiguredFeature$Base { BlockState state; };
    struct ConfiguredFeature$SpringFeature : public ConfiguredFeature$Base {
        BlockState state;
        int32_t rock_count = 4;
        int32_t hole_count = 1;
        bool requires_block_below = true;
        StringOr<std::vector<std::string>> valid_blocks;
    };
    struct ConfiguredFeature$Tree : public ConfiguredFeature$Base {
        bool ignore_vines = false, force_dirt = false;
        BlockStateProvider dirt_provider, trunk_provider, foliage_provider;
        tree::MinimumSize minimum_size;
        tree::TrunkPlacer trunk_placer;
        tree::FoliagePlacer foliage_placer;
        std::optional<tree::RootPlacer> root_placer;
        std::vector<tree::Decorator> decorators;
    };
    struct ConfiguredFeature$TwistingVines : public ConfiguredFeature$Base {
        int32_t spread_width;
        int32_t spread_height;
        int32_t max_height;
    };
    struct ConfiguredFeature$UnderwaterMagma : public ConfiguredFeature$Base {
        int32_t floor_search_range;
        int32_t placement_radius_around_floor;
        float placement_probability_per_valid_position;
    };
    struct ConfiguredFeature$VegetationPatch : public ConfiguredFeature$Base {
        std::string surface;
        IntProvider depth;
        int32_t vertical_range;
        float extra_bottom_block_chance;
        float extra_edge_column_chance;
        float vegetation_chance;
        IntProvider xz_radius;
        std::string replaceable;
        BlockStateProvider ground_state;
        StringOr<PlacedFeature> vegetation_feature;
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$BasaltColumns, reach, height)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$BlockColumn$Layer, height, provider)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$BlockColumn, direction, allowed_placement, prioritize_tip, layers)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$BlockPile, state_provider)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$DeltaFeature, contents, rim, size, rim_size)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Disk$StateProvider$Rule, if_true, then)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Disk$StateProvider, fallback, rules)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Disk, state_provider, radius, half_height, target)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$DripstoneCluster, floor_to_ceiling_search_range, max_stalagmite_stalactite_height_diff, height_deviation, max_distance_from_edge_affecting_chance_of_dripstone_column, max_distance_from_center_affecting_height_bias, height, radius, dripstone_block_layer_thickness, chance_of_dripstone_column_at_max_distance_from_center, density, wetness)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredFeature$EndGateway, exact, exit)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$EndSpike$Spike, centerX, centerZ, radius, height, guarded)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredFeature$EndSpike, crystal_invulnerable, crystal_beam_target, spikes)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$FillLayer, state, height)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredFeature$Flower, tries, xz_spread, y_spread, feature)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$FallenTree, trunk_provider, log_length, log_decorators, stump_decorators)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Fossil, fossil_structures, overlay_structures, fossil_processors, overlay_processors, max_empty_corners_allowed)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Geode$Blocks, filling_provider, inner_layer_provider, alternate_inner_layer_provider, middle_layer_provider, outer_layer_provider, inner_placements, cannot_replace, invalid_blocks)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Geode$Layers, filling, inner_layer, middle_layer, outer_layer)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Geode$Crack, generate_crack_chance, base_crack_size, crack_point_offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Geode, blocks, layers, crack, noise_multiplier, use_potential_placements_chance, use_alternate_layer0_chance, placements_require_layer0_alternate, outer_wall_distance, distribution_points, point_offset, invalid_blocks_threshold, min_gen_offset, max_gen_offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$HugeBrownMushroom, cap_provider, stem_provider, foliage_radius)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$HugeFungus, hat_state, decor_state, stem_state, valid_base_block, planted, replaceable_blocks)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$HugeRedMushroom, cap_provider, stem_provider, foliage_radius)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Lake, fluid, barrier)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$LargeDripstone, floor_to_ceiling_search_range, min_radius_for_wind, min_bluntness_for_wind, max_column_radius_to_cave_height_ratio, column_radius, height_scale, stalactite_bluntness, stalagmite_bluntness, wind_speed)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$MultifaceGrowth, block, search_range, chance_of_spreading, can_place_on_floor, can_place_on_ceiling, can_place_on_wall, can_be_placed_on)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$NetherForestVegetation, spread_width, spread_height, state_provider)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$NetherrackReplaceBlobs, state, target, radius)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$Ore, size, discard_chance_on_air_exposure, targets)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$PointedDripstone, chance_of_taller_dripstone, chance_of_directional_spread, chance_of_spread_radius2, chance_of_spread_radius3)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$ProbabilityBased, probability)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$RandomBooleanSelector, feature_false, feature_true)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$RandomSelector, default_feature, features)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$ReplaceSingleBlock, targets)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$RootSystem, required_vertical_space_for_tree, root_radius, root_placement_attempts, root_column_max_height, hanging_root_radius, hanging_roots_vertical_span, hanging_root_placement_attempts, allowed_vertical_water_for_tree, root_replaceable, root_state_provider, hanging_root_state_provider, allowed_tree_position, feature)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$SculkPatch, charge_count, amount_per_charge, spread_attempts, growth_rounds, spread_rounds, extra_rare_growths, catalyst_chance)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$SeaPickle, count)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$SimpleBlock, to_place)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$SimpleRandomSelector, features)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$SingleBlockState, state)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredFeature$SpringFeature, state, rock_count, hole_count, requires_block_below, valid_blocks)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ConfiguredFeature$Tree, ignore_vines, force_dirt, dirt_provider, trunk_provider, foliage_provider, minimum_size, trunk_placer, foliage_placer, root_placer, decorators)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$TwistingVines, spread_width, spread_height, max_height)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$UnderwaterMagma, floor_search_range, placement_radius_around_floor, placement_probability_per_valid_position)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ConfiguredFeature$VegetationPatch, surface, depth, vertical_range, extra_bottom_block_chance, extra_edge_column_chance, vegetation_chance, xz_radius, replaceable, ground_state, vegetation_feature)
}
void to_json(nlohmann::json& j, const ConfiguredFeature& v) {
    nlohmann::json& config = j["config"];
    if (v.type == "basalt_columns") {
        config = *reinterpret_cast<detail::ConfiguredFeature$BasaltColumns*>(v.extra.get());
    } else if (v.type == "block_column") {
        config = *reinterpret_cast<detail::ConfiguredFeature$BlockColumn*>(v.extra.get());
    } else if (v.type == "block_pile") {
        config = *reinterpret_cast<detail::ConfiguredFeature$BlockPile*>(v.extra.get());
    } else if (v.type == "delta_feature") {
        config = *reinterpret_cast<detail::ConfiguredFeature$DeltaFeature*>(v.extra.get());
    } else if (v.type == "disk") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Disk*>(v.extra.get());
    } else if (v.type == "dripstone_cluster") {
        config = *reinterpret_cast<detail::ConfiguredFeature$DripstoneCluster*>(v.extra.get());
    } else if (v.type == "end_gateway") {
        config = *reinterpret_cast<detail::ConfiguredFeature$EndGateway*>(v.extra.get());
    } else if (v.type == "end_spike") {
        config = *reinterpret_cast<detail::ConfiguredFeature$EndSpike*>(v.extra.get());
    } else if (v.type == "fill_layer") {
        config = *reinterpret_cast<detail::ConfiguredFeature$FillLayer*>(v.extra.get());
    } else if (v.type == "flower") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Flower*>(v.extra.get());
    } else if (v.type == "fallen_tree") {
        config = *reinterpret_cast<detail::ConfiguredFeature$FallenTree*>(v.extra.get());
    } else if (v.type == "fossil") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Fossil*>(v.extra.get());
    } else if (v.type == "geode") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Geode*>(v.extra.get());
    } else if (v.type == "huge_brown_mushroom") {
        config = *reinterpret_cast<detail::ConfiguredFeature$HugeBrownMushroom*>(v.extra.get());
    } else if (v.type == "huge_fungus") {
        config = *reinterpret_cast<detail::ConfiguredFeature$HugeFungus*>(v.extra.get());
    } else if (v.type == "huge_red_mushroom") {
        config = *reinterpret_cast<detail::ConfiguredFeature$HugeRedMushroom*>(v.extra.get());
    } else if (v.type == "lake") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Lake*>(v.extra.get());
    } else if (v.type == "large_dripstone") {
        config = *reinterpret_cast<detail::ConfiguredFeature$LargeDripstone*>(v.extra.get());
    } else if (v.type == "multiface_growth") {
        config = *reinterpret_cast<detail::ConfiguredFeature$MultifaceGrowth*>(v.extra.get());
    } else if (v.type == "nether_forest_vegetation") {
        config = *reinterpret_cast<detail::ConfiguredFeature$NetherForestVegetation*>(v.extra.get());
    } else if (v.type == "netherrack_replace_blobs") {
        config = *reinterpret_cast<detail::ConfiguredFeature$NetherrackReplaceBlobs*>(v.extra.get());
    } else if (v.type == "ore") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Ore*>(v.extra.get());
    } else if (v.type == "pointed_dripstone") {
        config = *reinterpret_cast<detail::ConfiguredFeature$PointedDripstone*>(v.extra.get());
    } else if (v.type == "probability_based") {
        config = *reinterpret_cast<detail::ConfiguredFeature$ProbabilityBased*>(v.extra.get());
    } else if (v.type == "random_boolean_selector") {
        config = *reinterpret_cast<detail::ConfiguredFeature$RandomBooleanSelector*>(v.extra.get());
    } else if (v.type == "random_selector") {
        config = *reinterpret_cast<detail::ConfiguredFeature$RandomSelector*>(v.extra.get());
    } else if (v.type == "replace_single_block") {
        config = *reinterpret_cast<detail::ConfiguredFeature$ReplaceSingleBlock*>(v.extra.get());
    } else if (v.type == "root_system") {
        config = *reinterpret_cast<detail::ConfiguredFeature$RootSystem*>(v.extra.get());
    } else if (v.type == "sculk_patch") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SculkPatch*>(v.extra.get());
    } else if (v.type == "sea_pickle") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SeaPickle*>(v.extra.get());
    } else if (v.type == "simple_block") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SimpleBlock*>(v.extra.get());
    } else if (v.type == "simple_random_selector") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SimpleRandomSelector*>(v.extra.get());
    } else if (v.type == "single_block_state") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SingleBlockState*>(v.extra.get());
    } else if (v.type == "spring_feature") {
        config = *reinterpret_cast<detail::ConfiguredFeature$SpringFeature*>(v.extra.get());
    } else if (v.type == "tree") {
        config = *reinterpret_cast<detail::ConfiguredFeature$Tree*>(v.extra.get());
    } else if (v.type == "twisting_vines") {
        config = *reinterpret_cast<detail::ConfiguredFeature$TwistingVines*>(v.extra.get());
    } else if (v.type == "underwater_magma") {
        config = *reinterpret_cast<detail::ConfiguredFeature$UnderwaterMagma*>(v.extra.get());
    } else if (v.type == "vegetation_patch") {
        config = *reinterpret_cast<detail::ConfiguredFeature$VegetationPatch*>(v.extra.get());
    } // add the rest of the types and then throw an error
    j["type"] = v.type;
}
void from_json(const nlohmann::json& j, ConfiguredFeature& v) {
    v.type = j.at("type").get<std::string>();
    checkns(v.type);
    /// TODO: this can probably be made more efficient by making the unique_ptr own the pointer to extra
    if (v.type == "basalt_columns") {
        std::unique_ptr<detail::ConfiguredFeature$BasaltColumns> extra = std::make_unique<detail::ConfiguredFeature$BasaltColumns>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "block_column") {
        std::unique_ptr<detail::ConfiguredFeature$BlockColumn> extra = std::make_unique<detail::ConfiguredFeature$BlockColumn>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "block_pile") {
        std::unique_ptr<detail::ConfiguredFeature$BlockPile> extra = std::make_unique<detail::ConfiguredFeature$BlockPile>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "delta_feature") {
        std::unique_ptr<detail::ConfiguredFeature$DeltaFeature> extra = std::make_unique<detail::ConfiguredFeature$DeltaFeature>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "disk") {
        std::unique_ptr<detail::ConfiguredFeature$Disk> extra = std::make_unique<detail::ConfiguredFeature$Disk>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "dripstone_cluster") {
        std::unique_ptr<detail::ConfiguredFeature$DripstoneCluster> extra = std::make_unique<detail::ConfiguredFeature$DripstoneCluster>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "end_gateway") {
        std::unique_ptr<detail::ConfiguredFeature$EndGateway> extra = std::make_unique<detail::ConfiguredFeature$EndGateway>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "end_spike") {
        std::unique_ptr<detail::ConfiguredFeature$EndSpike> extra = std::make_unique<detail::ConfiguredFeature$EndSpike>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "fill_layer") {
        std::unique_ptr<detail::ConfiguredFeature$FillLayer> extra = std::make_unique<detail::ConfiguredFeature$FillLayer>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "flower" || v.type == "random_patch") {
        std::unique_ptr<detail::ConfiguredFeature$Flower> extra = std::make_unique<detail::ConfiguredFeature$Flower>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "fallen_tree") {
        std::unique_ptr<detail::ConfiguredFeature$FallenTree> extra = std::make_unique<detail::ConfiguredFeature$FallenTree>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "fossil") {
        std::unique_ptr<detail::ConfiguredFeature$Fossil> extra = std::make_unique<detail::ConfiguredFeature$Fossil>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "geode") {
        std::unique_ptr<detail::ConfiguredFeature$Geode> extra = std::make_unique<detail::ConfiguredFeature$Geode>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "huge_brown_mushroom") {
        std::unique_ptr<detail::ConfiguredFeature$HugeBrownMushroom> extra = std::make_unique<detail::ConfiguredFeature$HugeBrownMushroom>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "huge_fungus") {
        std::unique_ptr<detail::ConfiguredFeature$HugeFungus> extra = std::make_unique<detail::ConfiguredFeature$HugeFungus>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "huge_red_mushroom") {
        std::unique_ptr<detail::ConfiguredFeature$HugeRedMushroom> extra = std::make_unique<detail::ConfiguredFeature$HugeRedMushroom>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "lake") {
        std::unique_ptr<detail::ConfiguredFeature$Lake> extra = std::make_unique<detail::ConfiguredFeature$Lake>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "large_dripstone") {
        std::unique_ptr<detail::ConfiguredFeature$LargeDripstone> extra = std::make_unique<detail::ConfiguredFeature$LargeDripstone>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "multiface_growth") {
        std::unique_ptr<detail::ConfiguredFeature$MultifaceGrowth> extra = std::make_unique<detail::ConfiguredFeature$MultifaceGrowth>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "nether_forest_vegetation") {
        std::unique_ptr<detail::ConfiguredFeature$NetherForestVegetation> extra = std::make_unique<detail::ConfiguredFeature$NetherForestVegetation>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "netherrack_replace_blobs") {
        std::unique_ptr<detail::ConfiguredFeature$NetherrackReplaceBlobs> extra = std::make_unique<detail::ConfiguredFeature$NetherrackReplaceBlobs>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "ore") {
        std::unique_ptr<detail::ConfiguredFeature$Ore> extra = std::make_unique<detail::ConfiguredFeature$Ore>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "pointed_dripstone") {
        std::unique_ptr<detail::ConfiguredFeature$PointedDripstone> extra = std::make_unique<detail::ConfiguredFeature$PointedDripstone>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "probability_based") {
        std::unique_ptr<detail::ConfiguredFeature$ProbabilityBased> extra = std::make_unique<detail::ConfiguredFeature$ProbabilityBased>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "random_boolean_selector") {
        std::unique_ptr<detail::ConfiguredFeature$RandomBooleanSelector> extra = std::make_unique<detail::ConfiguredFeature$RandomBooleanSelector>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "random_selector") {
        std::unique_ptr<detail::ConfiguredFeature$RandomSelector> extra = std::make_unique<detail::ConfiguredFeature$RandomSelector>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "replace_single_block") {
        std::unique_ptr<detail::ConfiguredFeature$ReplaceSingleBlock> extra = std::make_unique<detail::ConfiguredFeature$ReplaceSingleBlock>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "root_system") {
        std::unique_ptr<detail::ConfiguredFeature$RootSystem> extra = std::make_unique<detail::ConfiguredFeature$RootSystem>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "sculk_patch") {
        std::unique_ptr<detail::ConfiguredFeature$SculkPatch> extra = std::make_unique<detail::ConfiguredFeature$SculkPatch>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "sea_pickle") {
        std::unique_ptr<detail::ConfiguredFeature$SeaPickle> extra = std::make_unique<detail::ConfiguredFeature$SeaPickle>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "simple_block") {
        std::unique_ptr<detail::ConfiguredFeature$SimpleBlock> extra = std::make_unique<detail::ConfiguredFeature$SimpleBlock>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "simple_random_selector") {
        std::unique_ptr<detail::ConfiguredFeature$SimpleRandomSelector> extra = std::make_unique<detail::ConfiguredFeature$SimpleRandomSelector>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "single_block_state") {
        std::unique_ptr<detail::ConfiguredFeature$SingleBlockState> extra = std::make_unique<detail::ConfiguredFeature$SingleBlockState>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "spring_feature") {
        std::unique_ptr<detail::ConfiguredFeature$SpringFeature> extra = std::make_unique<detail::ConfiguredFeature$SpringFeature>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "tree") {
        std::unique_ptr<detail::ConfiguredFeature$Tree> extra = std::make_unique<detail::ConfiguredFeature$Tree>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "twisting_vines") {
        std::unique_ptr<detail::ConfiguredFeature$TwistingVines> extra = std::make_unique<detail::ConfiguredFeature$TwistingVines>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "underwater_magma") {
        std::unique_ptr<detail::ConfiguredFeature$UnderwaterMagma> extra = std::make_unique<detail::ConfiguredFeature$UnderwaterMagma>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    } else if (v.type == "vegetation_patch") {
        std::unique_ptr<detail::ConfiguredFeature$VegetationPatch> extra = std::make_unique<detail::ConfiguredFeature$VegetationPatch>();
        j.at("config").get_to(*extra);
        v.extra = std::move(extra);
    }
}

#endif
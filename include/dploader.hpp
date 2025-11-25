#ifndef DPREADER_DPLOADER_HPP
#define DPREADER_DPLOADER_HPP

#include "registry.hpp"

#include <fstream>

#include "types/biome.hpp"
#include "types/carver.hpp"
#include "types/density_function.hpp"
#include "types/dimension.hpp"
#include "types/feature.hpp"
#include "types/noise.hpp"
#include "types/preset.hpp"
#include "types/structure.hpp"
#include "types/variant.hpp"

/// @brief Loads a registry from the given directory.
/// @tparam T The type of the object to load. `Registry<T>` will be populated by the entries of the directory.
/// @param ns The namespace to load the registry into (i.e. the part before the `:` in namespaced IDs).
/// @param path The path to load the registry from. Should be a directory that only contains JSON files and directories with JSON files.
template <JsonSerializable T> void load_registry(const std::string& ns, const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) return;
    Registry<T>& registry = Registry<T>::get();
    for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
        if (!entry.is_regular_file()) continue;
        std::ifstream f(entry.path());
        if (!f.is_open()) {
            std::cerr << "Error opening file " + entry.path().string() + "; skipping..." << std::endl;
            continue;
        }
        try {
            T v = nlohmann::json::parse(f).get<T>();
            std::string id = std::filesystem::relative(entry.path(), path).replace_extension("").string();
            registry.put(ns + ":" + id, v);
        } catch (nlohmann::json::parse_error e) {
            std::cerr << "Parse error reading file " << entry.path() << ": " << e.what() << std::endl;
        }
    }
}

/// @brief Loads a datapack located at the given path.
/// @param root The root of the datapack (that is, the folder containing `pack.mcmeta`).
void load_datapack(std::filesystem::path root) {
    const auto data = root / "data";
    for (const auto& ns : std::filesystem::directory_iterator(data)) {
        if (!ns.is_directory()) continue;
        const auto& nsroot = ns.path();

        std::string nsid = *--nsroot.end();
        // advancement
        load_registry<BannerPattern>(nsid, nsroot / "banner_pattern");
        load_registry<MobVariant$Cat>(nsid, nsroot / "cat_variant");
        load_registry<ChatType>(nsid, nsroot / "chat_type");
        load_registry<MobVariant$Chicken>(nsid, nsroot / "chicken_variant");
        load_registry<MobVariant$Cow>(nsid, nsroot / "cow_variant");
        load_registry<DamageType>(nsid, nsroot / "damage_type");
        // dialog
        load_registry<Dimension>(nsid, nsroot / "dimension");
        load_registry<DimensionType>(nsid, nsroot / "dimension_type");
        // enchantment
        // enchantment_provider
        load_registry<MobVariant$Frog>(nsid, nsroot / "frog_variant");
        load_registry<Instrument>(nsid, nsroot / "instrument");
        // item_modifier
        load_registry<JukeboxSong>(nsid, nsroot / "jukebox_song");
        // loot_table
        load_registry<PaintingVariant>(nsid, nsroot / "painting_variant");
        load_registry<MobVariant$Pig>(nsid, nsroot / "pig_variant");
        // predicate
        // recipe
        // test_environment // variant.hpp (?)
        // test_instance // variant.hpp (?)
        // trial_spawner
        load_registry<TrimMaterial>(nsid, nsroot / "trim_material");
        load_registry<TrimPattern>(nsid, nsroot / "trim_pattern");
        load_registry<WolfSoundVariant>(nsid, nsroot / "wolf_sound_variant");
        load_registry<MobVariant$Wolf>(nsid, nsroot / "wolf_variant");

        auto wgroot = nsroot / "worldgen";
        load_registry<Biome>(nsid, wgroot / "biome");
        load_registry<ConfiguredCarver>(nsid, wgroot / "configured_carver");
        load_registry<ConfiguredFeature>(nsid, wgroot / "configured_feature");
        load_registry<DensityFunction>(nsid, wgroot / "density_function");
        load_registry<NoiseDefinition>(nsid, wgroot / "noise");
        load_registry<NoiseSettings>(nsid, wgroot / "noise_settings");
        load_registry<PlacedFeature>(nsid, wgroot / "placed_feature");
        // processor_list
        // structure
        load_registry<StructureSet>(nsid, wgroot / "structure_set");
        // template_pool
        load_registry<WorldPreset>(nsid, wgroot / "world_preset");
        load_registry<FlatLevelGeneratorPreset>(nsid, wgroot / "flat_level_generator_preset");
        load_registry<MNBSPL>(nsid, wgroot / "multi_noise_biome_source_parameter_list");
    }
}

#endif
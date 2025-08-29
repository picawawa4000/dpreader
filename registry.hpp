#ifndef REGISTRY_TYPES_HPP
#define REGISTRY_TYPES_HPP

#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>

#include "types/biome.hpp"
#include "types/carver.hpp"
#include "types/density_function.hpp"
#include "types/dimension.hpp"
#include "types/feature.hpp"
#include "types/noise.hpp"
#include "types/preset.hpp"
#include "types/variant.hpp"

template <typename T>
using Registry = std::unordered_map<std::string, T>;

/// TODO: make this a singleton??
struct RegistryManager {
    std::unique_ptr<Registry<BannerPattern>> banner_pattern = std::make_unique<Registry<BannerPattern>>();
    std::unique_ptr<Registry<MobVariant$WithAssetId>> cat_variant = std::make_unique<Registry<MobVariant$WithAssetId>>();
    std::unique_ptr<Registry<ChatType>> chat_type = std::make_unique<Registry<ChatType>>();
    std::unique_ptr<Registry<MobVariant$WithModel>> chicken_variant = std::make_unique<Registry<MobVariant$WithModel>>();
    std::unique_ptr<Registry<MobVariant$WithModel>> cow_variant = std::make_unique<Registry<MobVariant$WithModel>>();
    std::unique_ptr<Registry<DamageType>> damage_type = std::make_unique<Registry<DamageType>>();
    std::unique_ptr<Registry<MobVariant$WithAssetId>> frog_variant = std::make_unique<Registry<MobVariant$WithAssetId>>();
    std::unique_ptr<Registry<Instrument>> instrument = std::make_unique<Registry<Instrument>>();
    std::unique_ptr<Registry<JukeboxSong>> jukebox_song = std::make_unique<Registry<JukeboxSong>>();
    std::unique_ptr<Registry<PaintingVariant>> painting_variant = std::make_unique<Registry<PaintingVariant>>();
    std::unique_ptr<Registry<MobVariant$WithModel>> pig_variant = std::make_unique<Registry<MobVariant$WithModel>>();
    std::unique_ptr<Registry<TrimMaterial>> trim_material = std::make_unique<Registry<TrimMaterial>>();
    std::unique_ptr<Registry<TrimPattern>> trim_pattern = std::make_unique<Registry<TrimPattern>>();
    std::unique_ptr<Registry<WolfSoundVariant>> wolf_sound_variant = std::make_unique<Registry<WolfSoundVariant>>();
    std::unique_ptr<Registry<MobVariant$Wolf>> wolf_variant = std::make_unique<Registry<MobVariant$Wolf>>();

    std::unique_ptr<Registry<Biome>> biome = std::make_unique<Registry<Biome>>();
    std::unique_ptr<Registry<ConfiguredCarver>> configured_carver = std::make_unique<Registry<ConfiguredCarver>>();
    std::unique_ptr<Registry<ConfiguredFeature>> configured_feature = std::make_unique<Registry<ConfiguredFeature>>();
    std::unique_ptr<Registry<Dimension>> dimension = std::make_unique<Registry<Dimension>>();
    std::unique_ptr<Registry<DimensionType>> dimension_type = std::make_unique<Registry<DimensionType>>();
    std::unique_ptr<Registry<Noise>> noise = std::make_unique<Registry<Noise>>();
    std::unique_ptr<Registry<NoiseSettings>> noise_settings = std::make_unique<Registry<NoiseSettings>>();
    std::unique_ptr<Registry<PlacedFeature>> placed_feature = std::make_unique<Registry<PlacedFeature>>();
    std::unique_ptr<Registry<WorldPreset>> world_preset = std::make_unique<Registry<WorldPreset>>();
    std::unique_ptr<Registry<FlatLevelGeneratorPreset>> flat_level_generator_preset = std::make_unique<Registry<FlatLevelGeneratorPreset>>();
    std::unique_ptr<Registry<MNBSPL>> multi_noise_biome_source_parameter_list = std::make_unique<Registry<MNBSPL>>();

    void load(std::filesystem::path root) {
        const auto data = root / "data";
        for (const auto& ns : std::filesystem::directory_iterator(data)) {
            if (!ns.is_directory()) continue;
            const auto& nsroot = ns.path();
            this->load_ns(nsroot);
        }
    }

private:
    template <class T> void load_registry(Registry<T> * registry, const char * folder) {
        std::filesystem::path path = this->root / folder;
        if (!std::filesystem::exists(path)) return;
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (!entry.is_regular_file()) continue;
            //std::cout << "reading file " << entry << std::endl;
            std::ifstream f(entry.path());
            if (!f.is_open()) {
                std::cerr << "error opening file " + entry.path().string() + "; skipping..." << std::endl;
                continue;
            }
            T& registry_entry = registry->operator[](this->ns + ":" + entry.path().stem().string());
            from_json(nlohmann::json::parse(f), registry_entry);
        }
    }

    void load_ns(std::filesystem::path nsroot) {
        this->ns = *--nsroot.end();
        this->root = nsroot;
        // advancement
        this->load_registry(this->banner_pattern.get(), "banner_pattern");
        this->load_registry(this->cat_variant.get(), "cat_variant");
        this->load_registry(this->chat_type.get(), "chat_type");
        this->load_registry(this->chicken_variant.get(), "chicken_variant");
        this->load_registry(this->cow_variant.get(), "cow_variant");
        this->load_registry(this->damage_type.get(), "damage_type");
        // dialog
        this->load_registry(this->dimension.get(), "dimension");
        this->load_registry(this->dimension_type.get(), "dimension_type");
        // enchantment
        // enchantment_provider
        this->load_registry(this->frog_variant.get(), "frog_variant");
        this->load_registry(this->instrument.get(), "instrument");
        // item_modifier
        this->load_registry(this->jukebox_song.get(), "jukebox_song");
        // loot_table
        this->load_registry(this->painting_variant.get(), "painting_variant");
        this->load_registry(this->pig_variant.get(), "pig_variant");
        // predicate
        // recipe
        // test_environment // variant.hpp (?)
        // test_instance // variant.hpp (?)
        // trial_spawner
        this->load_registry(this->trim_material.get(), "trim_material");
        this->load_registry(this->trim_pattern.get(), "trim_pattern");
        this->load_registry(this->wolf_sound_variant.get(), "wolf_sound_variant");
        this->load_registry(this->wolf_variant.get(), "wolf_variant");

        this->root = nsroot / "worldgen";
        this->load_registry(this->biome.get(), "biome");
        this->load_registry(this->configured_carver.get(), "configured_carver");
        this->load_registry(this->configured_feature.get(), "configured_feature");
        // density_function
        this->load_registry(this->noise.get(), "noise");
        this->load_registry(this->noise_settings.get(), "noise_settings");
        this->load_registry(this->placed_feature.get(), "placed_feature");
        // processor_list
        // structure
        // structure_set
        // template_pool
        this->load_registry(this->world_preset.get(), "world_preset");
        this->load_registry(this->flat_level_generator_preset.get(), "flat_level_generator_preset");
        this->load_registry(this->multi_noise_biome_source_parameter_list.get(), "multi_noise_biome_source_parameter_list");
    }

    std::string ns;
    std::filesystem::path root;
};

#endif
#ifndef DPREADER_BIOME_HPP
#define DPREADER_BIOME_HPP

#include "../dpreader_fwd.hpp"

#include "common.hpp"

namespace detail {
    struct Biome$Effects$MusicTrack$Data { SoundEventOrId sound; int32_t min_delay, max_delay; bool replace_current_music; };
    struct Biome$Effects$MusicTrack { int32_t weight; Biome$Effects$MusicTrack$Data data; };
    struct Biome$Effects$MoodSound { SoundEventOrId sound; int32_t tick_delay, block_search_extent; double offset; };
    struct Biome$Effects$AdditionsSound { double tick_chance; SoundEventOrId sound; };
    struct Biome$Effects {
        int32_t fog_color, sky_color, water_color, water_fog_color;
        std::optional<int32_t> foliage_color, dry_foliage_color, grass_color;
        std::string grass_color_modifier = "none";
        std::optional<SoundEventOrId> ambient_sound;
        std::optional<Biome$Effects$AdditionsSound> additions_sound;
        std::optional<Biome$Effects$MoodSound> mood_sound;
        std::optional<std::vector<Biome$Effects$MusicTrack>> music;
    };
    struct Biome$SpawnerData { std::string type; int32_t weight, minCount, maxCount; };
    struct Biome$SpawnCost { double energy_budget, charge; };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$Effects$MusicTrack$Data, sound, min_delay, max_delay, replace_current_music)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$Effects$MusicTrack, weight, data)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$Effects$MoodSound, sound, tick_delay, block_search_extent, offset)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$Effects$AdditionsSound, tick_chance, sound)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Biome$Effects, fog_color, sky_color, water_color, water_fog_color, foliage_color, dry_foliage_color, grass_color, grass_color_modifier, ambient_sound, additions_sound, mood_sound, music)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$SpawnerData, type, weight, minCount, maxCount)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Biome$SpawnCost, energy_budget, charge)
}

struct Biome {
    bool has_precipitation;
    float temperature;
    std::string temperature_modifier = "none";
    float downfall;
    detail::Biome$Effects effects;
    detail::StringOr<std::vector<std::string>> carvers;
    std::vector<detail::StringOr<std::vector<std::string>>> features;
    float creature_spawn_probability;
    std::map<std::string, std::vector<detail::Biome$SpawnerData>> spawners;
    std::map<std::string, detail::Biome$SpawnCost> spawn_costs;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(Biome, has_precipitation, temperature, temperature_modifier, downfall, effects, carvers, features, creature_spawn_probability, spawners, spawn_costs)

#endif
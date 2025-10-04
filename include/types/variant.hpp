#ifndef DPREADER_VARIANT_TYPES_HPP
#define DPREADER_VARIANT_TYPES_HPP

#include "common.hpp"

namespace detail {
    struct SpawnCondition$Base {
        virtual ~SpawnCondition$Base() = default;
        virtual const char * get_typename() = 0;
    };
    struct SpawnCondition$Biome : public SpawnCondition$Base {
        StringOr<std::vector<std::string>> biomes;
        virtual const char * get_typename() { return "biome"; }
    };
    struct SpawnCondition$Structure : public SpawnCondition$Base {
        StringOr<std::vector<std::string>> structures;
        virtual const char * get_typename() { return "structure"; }
    };
    struct SpawnCondition$MoonBrightness : public SpawnCondition$Base {
        DoubleMinAndMax range;
        virtual const char * get_typename() { return "moon_brightness"; }
    };

    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpawnCondition$Biome, biomes)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpawnCondition$Structure, structures)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SpawnCondition$MoonBrightness, range)

    struct SpawnCondition {
        int32_t priority;
        std::optional<std::shared_ptr<SpawnCondition$Base>> condition;
    };
    void to_json(nlohmann::json& j, const SpawnCondition& v) {
        j["priority"] = v.priority;
        std::string type = v.condition->get()->get_typename();
        if (type == "biome") {
            j["condition"] = *reinterpret_cast<SpawnCondition$Biome*>(v.condition->get());
        } else if (type == "structure") {
            j["condition"] = *reinterpret_cast<SpawnCondition$Structure*>(v.condition->get());
        } else if (type == "moon_brightness") {
            j["condition"] = *reinterpret_cast<SpawnCondition$MoonBrightness*>(v.condition->get());
        } else throw std::runtime_error("Error in serialization of SpawnCondition: unknown type name " + type);
        j["condition"]["type"] = type;
    }
    void from_json(const nlohmann::json& j, SpawnCondition& v) {
        v.priority = j.at("priority").get<int32_t>();
        // if there's no condition, we don't need to process the condition
        if (!j.contains("condition")) return;
        nlohmann::json c = j.at("condition");
        std::string type = c.at("type");
        checkns(type);
        if (type == "biome") {
            v.condition = std::make_shared<SpawnCondition$Biome>(c.get<SpawnCondition$Biome>());
        } else if (type == "structure") {
            v.condition = std::make_shared<SpawnCondition$Structure>(c.get<SpawnCondition$Structure>());
        } else if (type == "moon_brightness") {
            v.condition = std::make_shared<SpawnCondition$MoonBrightness>(c.get<SpawnCondition$MoonBrightness>());
        } else throw std::runtime_error("Error in deserialization of SpawnCondition: unknown type name " + type);
    }
}

struct MobVariant {
    std::vector<detail::SpawnCondition> spawn_conditions;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MobVariant, spawn_conditions)

struct MobVariant$WithAssetId : public MobVariant {
    std::string asset_id;
};
NLOHMANN_DEFINE_DERIVED_TYPE_NON_INTRUSIVE(MobVariant$WithAssetId, MobVariant, asset_id)

struct MobVariant$Cat : public MobVariant$WithAssetId {};
void to_json(nlohmann::json& j, const MobVariant$Cat& v) { nlohmann::to_json(j, static_cast<const MobVariant$WithAssetId&>(v)); }
void from_json(const nlohmann::json& j, MobVariant$Cat& v) { nlohmann::from_json(j, static_cast<MobVariant$WithAssetId&>(v)); }

struct MobVariant$Frog : public MobVariant$WithAssetId {};
void to_json(nlohmann::json& j, const MobVariant$Frog& v) { nlohmann::to_json(j, static_cast<const MobVariant$WithAssetId&>(v)); }
void from_json(const nlohmann::json& j, MobVariant$Frog& v) { nlohmann::from_json(j, static_cast<MobVariant$WithAssetId&>(v)); }

struct MobVariant$WithModel : public MobVariant$WithAssetId {
    std::string model = "normal";
};
NLOHMANN_DEFINE_DERIVED_TYPE_NON_INTRUSIVE_WITH_DEFAULT(MobVariant$WithModel, MobVariant$WithAssetId, model)

struct MobVariant$Chicken : public MobVariant$WithModel {};
void to_json(nlohmann::json& j, const MobVariant$Chicken& v) { nlohmann::to_json(j, static_cast<const MobVariant$WithModel&>(v)); }
void from_json(const nlohmann::json& j, MobVariant$Chicken& v) { nlohmann::from_json(j, static_cast<MobVariant$WithModel&>(v)); }

struct MobVariant$Cow : public MobVariant$WithModel {};
void to_json(nlohmann::json& j, const MobVariant$Cow& v) { nlohmann::to_json(j, static_cast<const MobVariant$WithModel&>(v)); }
void from_json(const nlohmann::json& j, MobVariant$Cow& v) { nlohmann::from_json(j, static_cast<MobVariant$WithModel&>(v)); }

struct MobVariant$Pig : public MobVariant$WithModel {};
void to_json(nlohmann::json& j, const MobVariant$Pig& v) { nlohmann::to_json(j, static_cast<const MobVariant$WithModel&>(v)); }
void from_json(const nlohmann::json& j, MobVariant$Pig& v) { nlohmann::from_json(j, static_cast<MobVariant$WithModel&>(v)); }

struct MobVariant$Wolf$Assets {
    std::string angry, wild, tame;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MobVariant$Wolf$Assets, angry, wild, tame)

struct MobVariant$Wolf : public MobVariant {
    MobVariant$Wolf$Assets assets;
};
NLOHMANN_DEFINE_DERIVED_TYPE_NON_INTRUSIVE(MobVariant$Wolf, MobVariant, assets)

struct Instrument {
    TextComponent description;
    detail::SoundEventOrId sound_event;
    float use_duration, range;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Instrument, description, sound_event, use_duration, range)

struct JukeboxSong {
    TextComponent description;
    detail::SoundEventOrId sound_event;
    float length_in_seconds;
    int32_t comparator_output;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JukeboxSong, description, sound_event, length_in_seconds, comparator_output)

struct PaintingVariant {
    std::string asset_id;
    int32_t width, height;
    TextComponent title, /* optional */ author;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(PaintingVariant, asset_id, width, height, title, author)

struct BannerPattern {
    std::string asset_id, translation_key;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BannerPattern, asset_id, translation_key)

namespace detail {
    struct ChatType$Display {
        std::string translation_key;
        std::vector<std::string> parameters;
        // optional
        detail::TextComponent$Formatting style;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(ChatType$Display, translation_key, parameters, style)
}
struct ChatType {
    detail::ChatType$Display chat, narration;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ChatType, chat, narration)

struct DamageType {
    std::string message_id, scaling, effects = "hurt", death_message_type = "default";
    float exhaustion;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(DamageType, message_id, scaling, effects, death_message_type, exhaustion);

struct WolfSoundVariant {
    detail::SoundEventOrId death_sound, ambient_sound, hurt_sound, pant_sound, growl_sound, whine_sound;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WolfSoundVariant, death_sound, ambient_sound, hurt_sound, pant_sound, growl_sound, whine_sound)

struct TrimPattern {
    std::string asset_id;
    TextComponent description;
    bool decal = false;
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(TrimPattern, asset_id, description, decal)

struct TrimMaterial {
    std::string asset_name;
    TextComponent description;
    std::unordered_map<std::string, std::string> override_armor_assets = {};
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(TrimMaterial, asset_name, description, override_armor_assets)

#endif
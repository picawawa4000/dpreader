#ifndef DPREADER_ENCHANTMENT_HPP
#define DPREADER_ENCHANTMENT_HPP

#include "common.hpp"

namespace detail {
    // now this reminds me of Java
    struct Enchantment$Cost {
        int32_t base, per_level_above_first;
    };
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Enchantment$Cost, base, per_level_above_first)

    /// TODO:
    struct Enchantment$LevelBasedValue {};

    struct Enchantment$ValueEffect {};
    void to_json(nlohmann::json& j, const Enchantment$ValueEffect& v) {}
    void from_json(const nlohmann::json& j, Enchantment$ValueEffect& v) {}
    struct Enchantment$EntityEffect {};
    void to_json(nlohmann::json& j, const Enchantment$EntityEffect& v) {}
    void from_json(const nlohmann::json& j, Enchantment$EntityEffect& v) {}
    struct Enchantment$LocationEffect {};
    void to_json(nlohmann::json& j, const Enchantment$LocationEffect& v) {}
    void from_json(const nlohmann::json& j, Enchantment$LocationEffect& v) {}

    struct Enchantment$Component {};
    template <JsonSerializable T> struct Enchantment$Component$AbstractEffect : public Enchantment$Component {
        T effect;
        std::optional<Predicate> requirements;
    };

    struct Enchantment$Component$ArmorEffectiveness : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$Damage : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$DamageProtection : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$SmashDamagePerFallenBlock : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$Knockback : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$EquipmentDrops : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$AmmoUse : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$ProjectilePiercing : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$BlockExperience : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$RepairWithXp : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$ItemDamage : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$ProjectileCount : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$TridentReturnAcceleration : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$ProjectileSpread : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$FishingTimeReduction : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$FishingLuckBonus : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};
    struct Enchantment$Component$MobExperience : public Enchantment$Component$AbstractEffect<Enchantment$ValueEffect> {};

    struct Enchantment$Component$HitBlock : public Enchantment$Component$AbstractEffect<Enchantment$EntityEffect> {};
    struct Enchantment$Component$Tick : public Enchantment$Component$AbstractEffect<Enchantment$EntityEffect> {};
    struct Enchantment$Component$ProjectileSpawned : public Enchantment$Component$AbstractEffect<Enchantment$EntityEffect> {};
    struct Enchantment$Component$PostAttack : public Enchantment$Component$AbstractEffect<Enchantment$EntityEffect> {};

    struct Enchantment$Component$LocationChanged : public Enchantment$Component$AbstractEffect<Enchantment$LocationEffect> {};

    struct Enchantment$Component$DamageImmunity : public Enchantment$Component {
        std::optional<Predicate> requirements;
    };
    struct Enchantment$Component$PreventEquipmentDrop : public Enchantment$Component {};
    struct Enchantment$Component$PreventArmorChange : public Enchantment$Component {};

    /// TODO:
    struct Enchantment$Component$Attributes {};
    struct Enchantment$Component$CrossbowChargingSounds {};
    struct Enchantment$Component$TridentSound {};
};

struct Enchantment {
    TextComponent description;
    detail::StringOr<std::vector<std::string>> exclusive_set, supported_items, /* optional */ primary_items;
    int32_t weight, max_level, anvil_cost;
    detail::Enchantment$Cost min_cost, max_cost;
    std::vector<std::string> slots;
    std::vector<std::shared_ptr<detail::Enchantment$Component>> components;
};
void to_json(nlohmann::json& j, const Enchantment& v) {}
void from_json(const nlohmann::json& j, Enchantment& v) {}

#endif
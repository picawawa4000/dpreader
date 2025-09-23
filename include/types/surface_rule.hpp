#ifndef SURFACE_RULE_HPP
#define SURFACE_RULE_HPP

#include "../dploader_fwd.hpp"

struct SurfaceRule {};
void to_json(nlohmann::json& j, const SurfaceRule& v) {}
void from_json(const nlohmann::json& j, SurfaceRule& v) {}

#endif
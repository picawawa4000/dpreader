#include "../include/nlohmann/json.hpp"

struct SurfaceRule {};
void to_json(nlohmann::json& j, const SurfaceRule& v) {}
void from_json(const nlohmann::json& j, SurfaceRule& v) {}
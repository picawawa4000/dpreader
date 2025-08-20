#ifndef PROCESSOR_LIST_HPP
#define PROCESSOR_LIST_HPP

#include "../include/nlohmann/json.hpp"

struct ProcessorList {};
void to_json(nlohmann::json& j, const ProcessorList& v) {}
void from_json(const nlohmann::json& j, ProcessorList& v) {}

#endif
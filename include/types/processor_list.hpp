#ifndef DPREADER_PROCESSOR_LIST_HPP
#define DPREADER_PROCESSOR_LIST_HPP

#include "../dpreader_fwd.hpp"

struct ProcessorList {};
void to_json(nlohmann::json& j, const ProcessorList& v) {}
void from_json(const nlohmann::json& j, ProcessorList& v) {}

#endif
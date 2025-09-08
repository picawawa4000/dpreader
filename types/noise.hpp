#ifndef NOISE_TYPES_HPP
#define NOISE_TYPES_HPP

#include "../include/nlohmann/json.hpp"

struct Noise {
    int32_t firstOctave;
    std::vector<double> amplitudes;

    double sample(double x, double y, double z);
};
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Noise, firstOctave, amplitudes)

#endif
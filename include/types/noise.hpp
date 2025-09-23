#ifndef NOISE_TYPES_HPP
#define NOISE_TYPES_HPP

#include "../dploader_fwd.hpp"

namespace detail {
    struct Random {};

    struct PerlinNoiseSampler {
        PerlinNoiseSampler() = default;
        explicit PerlinNoiseSampler(seed_t seed) {}

        void set_seed(seed_t seed) {}
    };

    struct OctavePerlinNoiseSampler {
        OctavePerlinNoiseSampler() = default;
        explicit OctavePerlinNoiseSampler(seed_t seed) {}

        ~OctavePerlinNoiseSampler() {
            for (PerlinNoiseSampler * sampler : samplers)
                delete sampler;
        }

        void set_seed(seed_t seed) {
            for (PerlinNoiseSampler * sampler : samplers)
                sampler->set_seed(seed);
        }

    private:
        std::vector<PerlinNoiseSampler *> samplers;
    };

    struct DoublePerlinNoiseSampler {
        DoublePerlinNoiseSampler() = default;
        explicit DoublePerlinNoiseSampler(seed_t seed) {}

        void set_seed(seed_t seed) {
            this->first.set_seed(seed);
            this->second.set_seed(seed);
        }
    
    private:
        OctavePerlinNoiseSampler first, second;
    };
}

struct Noise : public SeedResetableResource {
    Noise() = default;
    Noise(seed_t seed) : sampler(std::make_shared<detail::DoublePerlinNoiseSampler>(seed)) {}

    double sample(double x, double y, double z) {
        throw std::runtime_error("Unimplemented function!");
    };

    virtual void reset(seed_t seed) {
        this->sampler->set_seed(seed);
    }

    friend void to_json(nlohmann::json&, const Noise&);
    friend void from_json(const nlohmann::json&, Noise&);

private:
    int32_t firstOctave;
    std::vector<double> amplitudes;

    /// TODO: make this a unique_ptr (maybe)
    std::shared_ptr<detail::DoublePerlinNoiseSampler> sampler;
};

void to_json(nlohmann::json& j, const Noise& v) {
    j["firstOctave"] = v.firstOctave;
    j["amplitudes"] = v.amplitudes;
}
void from_json(const nlohmann::json& j, Noise& v) {
    v.firstOctave = j.at("firstOctave").get<int32_t>();
    v.amplitudes = j.at("amplitudes").get<std::vector<double>>();
}

#endif
#ifndef DPREADER_NOISE_TYPES_HPP
#define DPREADER_NOISE_TYPES_HPP

#include "../dpreader_fwd.hpp"

namespace detail {
    struct Random {};
    struct XoroshiroRandom : public Random {};
    struct CheckedRandom : public Random {};

    struct PerlinNoiseSampler {
        PerlinNoiseSampler() = default;
        explicit PerlinNoiseSampler(Random& rng) {}

        void reset(Random& rng) {}
    };

    struct OctavePerlinNoiseSampler {
        OctavePerlinNoiseSampler() = default;
        explicit OctavePerlinNoiseSampler(Random& rng) {}

        ~OctavePerlinNoiseSampler() {
            for (PerlinNoiseSampler * sampler : samplers)
                delete sampler;
        }

        void reset(Random& rng) {
            for (PerlinNoiseSampler * sampler : samplers)
                sampler->reset(rng);
        }

    private:
        std::vector<PerlinNoiseSampler *> samplers;
    };

    struct DoublePerlinNoiseSampler {
        DoublePerlinNoiseSampler() = default;
        explicit DoublePerlinNoiseSampler(Random& rng) {}

        void reset(Random& rng) {
            this->first.reset(rng);
            this->second.reset(rng);
        }
    
    private:
        OctavePerlinNoiseSampler first, second;
    };
}

struct Noise {
    Noise() = default;
    Noise(detail::Random& rng) : sampler(std::make_shared<detail::DoublePerlinNoiseSampler>(rng)) {}

    double sample(double x, double y, double z) {
        throw std::runtime_error("Unimplemented function!");
    };

    virtual void reset(detail::Random& rng) {
        this->sampler->reset(rng);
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
#ifndef DPREADER_NOISE_TYPES_HPP
#define DPREADER_NOISE_TYPES_HPP

#include "../dpreader_fwd.hpp"
#include <hashlib/hl_md5.h>

namespace detail {
    uint64_t rol(uint64_t x, const uint8_t s) {
        return (x << s) | (x >> (64 - s));
    }

    // Note to self: this interface is actually somewhat useless and can probably be removed for a performance boost.
    struct Random {
        virtual void set_seed(uint64_t seed) = 0;
        virtual int64_t next_long() = 0;
        virtual int32_t next_int(int32_t bound) = 0;
        virtual float next_float() = 0;
        virtual double next_double() = 0;
        virtual bool next_bool() = 0;
        virtual void skip(int32_t count) = 0;
    };

    struct XoroshiroRandom : public Random {
        uint64_t hi;
        uint64_t lo;

        XoroshiroRandom(uint64_t lo, uint64_t hi) {
            this->hi = hi;
            this->lo = lo;
            if ((hi | lo) == 0) {
                this->lo = (uint64_t)(-7046029254386353131);
                this->hi = 7640891576956012809;
            }
        }

        XoroshiroRandom(uint64_t seed) {
            this->set_seed(seed);
        }

        virtual void set_seed(uint64_t seed) {
            const uint64_t XL = 0x9e3779b97f4a7c15ULL;
            const uint64_t XH = 0x6a09e667f3bcc909ULL;
            const uint64_t A = 0xbf58476d1ce4e5b9ULL;
            const uint64_t B = 0x94d049bb133111ebULL;
            uint64_t l = seed ^ XH;
            uint64_t h = l + XL;
            l = (l ^ (l >> 30)) * A;
            h = (h ^ (h >> 30)) * A;
            l = (l ^ (l >> 27)) * B;
            h = (h ^ (h >> 27)) * B;
            l = l ^ (l >> 31);
            h = h ^ (h >> 31);
            this->lo = l;
            this->hi = h;
        }

        uint64_t next() {
            uint64_t lo = this->lo;
            uint64_t hi = this->hi;
            uint64_t i = rol(lo + hi, 17) + lo;
            hi ^= lo;
            this->lo = rol(lo, 49) ^ hi ^ (hi << 21);
            this->hi = rol(hi, 28);
            return i;
        }

        virtual int32_t next_int(int32_t bound) {
            uint64_t r = (this->next() & 0xFFFFFFFF) * bound;
            if ((uint32_t)r < bound) while ((uint32_t)r < (~bound + 1) % bound) r = (this->next() & 0xFFFFFFFF) * bound;
            return r >> 32;
        }

        virtual double next_double() {
            return (this->next() >> 11) * 1.1102230246251565E-16;
        }

        virtual float next_float() {
            return (this->next() >> 40) * 5.9604645E-8F;
        }

        virtual void skip(int32_t count) {
            for (int32_t i = 0; i < count; ++i) this->next();
        }

        virtual bool next_bool() {
            return (this->next() & 1) == 1;
        }

        //convert uint64_t to int64_t using two's complement
        virtual int64_t next_long() {
            return this->next();
        }
    };

    struct CheckedRandom : public Random {
        uint64_t seed;

        CheckedRandom(uint64_t seed) {
            this->set_seed(seed);
        }

        virtual void set_seed(uint64_t seed) {
            this->seed = (seed ^ 0x5deece66d) & ((1ULL << 48) - 1);
        }

        int32_t next(int32_t bits) {
            this->seed = (this->seed * 0x5deece66d + 11) & ((1ULL << 48) - 1);
            return (int32_t)(this->seed >> (48 - bits));
        }

        virtual int32_t next_int32_t(int32_t bound) {
            // if bound is a power of two
            if (((bound - 1) & bound) == 0) {
                return (int32_t)(((uint64_t)bound * (uint64_t)this->next(31)) >> 31);
            }
            int32_t j, k;
            do {
                j = this->next(31);
                k = j % bound;
            } while (j - k + bound - 1 < 0);
            return k;
        }

        virtual int64_t next_int64_t() {
            return ((int64_t)this->next(32) << 32) + (int64_t)this->next(32);
        }

        virtual float next_float() {
            return (float)this->next(24) * 5.9604645E-8f;
        }

        virtual double next_double() {
            int32_t i = this->next(26);
            int32_t j = this->next(27);
            int64_t k = ((int64_t)i << 27) + (int64_t)j;
            return (double)k * (double)1.110223E-16f;
        }

        virtual bool next_bool() {
            return this->next(1) != 0;
        }

    virtual void skip(int32_t count) {
            for (int32_t i = 0; i < count; ++i) this->next(32);
        }
    };

    static const std::array<unsigned char, 256> DEFAULT_PERMUTATION = {
        0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,
        0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,
        0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,
        0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0x3E,0x3F,
        0x40,0x41,0x42,0x43,0x44,0x45,0x46,0x47,0x48,0x49,0x4A,0x4B,0x4C,0x4D,0x4E,0x4F,
        0x50,0x51,0x52,0x53,0x54,0x55,0x56,0x57,0x58,0x59,0x5A,0x5B,0x5C,0x5D,0x5E,0x5F,
        0x60,0x61,0x62,0x63,0x64,0x65,0x66,0x67,0x68,0x69,0x6A,0x6B,0x6C,0x6D,0x6E,0x6F,
        0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7A,0x7B,0x7C,0x7D,0x7E,0x7F,
        0x80,0x81,0x82,0x83,0x84,0x85,0x86,0x87,0x88,0x89,0x8A,0x8B,0x8C,0x8D,0x8E,0x8F,
        0x90,0x91,0x92,0x93,0x94,0x95,0x96,0x97,0x98,0x99,0x9A,0x9B,0x9C,0x9D,0x9E,0x9F,
        0xA0,0xA1,0xA2,0xA3,0xA4,0xA5,0xA6,0xA7,0xA8,0xA9,0xAA,0xAB,0xAC,0xAD,0xAE,0xAF,
        0xB0,0xB1,0xB2,0xB3,0xB4,0xB5,0xB6,0xB7,0xB8,0xB9,0xBA,0xBB,0xBC,0xBD,0xBE,0xBF,
        0xC0,0xC1,0xC2,0xC3,0xC4,0xC5,0xC6,0xC7,0xC8,0xC9,0xCA,0xCB,0xCC,0xCD,0xCE,0xCF,
        0xD0,0xD1,0xD2,0xD3,0xD4,0xD5,0xD6,0xD7,0xD8,0xD9,0xDA,0xDB,0xDC,0xDD,0xDE,0xDF,
        0xE0,0xE1,0xE2,0xE3,0xE4,0xE5,0xE6,0xE7,0xE8,0xE9,0xEA,0xEB,0xEC,0xED,0xEE,0xEF,
        0xF0,0xF1,0xF2,0xF3,0xF4,0xF5,0xF6,0xF7,0xF8,0xF9,0xFA,0xFB,0xFC,0xFD,0xFE,0xFF
    };

    struct PerlinNoiseSampler {
        PerlinNoiseSampler() = default;
        explicit PerlinNoiseSampler(Random& rng) {
            this->originX = rng.next_double() * 256.;
            this->originY = rng.next_double() * 256.;
            this->originZ = rng.next_double() * 256.;

            // Knuth shuffle
            for (unsigned char i = 0; i < 256; ++i) {
                unsigned char j = (unsigned char)rng.next_int(256 - i);
                unsigned char b = this->permutation[i];
                this->permutation[i] = this->permutation[i + j];
                this->permutation[i + j] = b;
            }
        }

        /// TODO:
        double sample(double x, double y, double z) {
            throw std::runtime_error("Unimplemented function!");
        }

        void reset(Random& rng) {
            this->permutation = DEFAULT_PERMUTATION;

            this->originX = rng.next_double() * 256.;
            this->originY = rng.next_double() * 256.;
            this->originZ = rng.next_double() * 256.;

            // Knuth shuffle
            for (unsigned char i = 0; i < 256; ++i) {
                unsigned char j = (unsigned char)rng.next_int(256 - i);
                unsigned char b = this->permutation[i];
                this->permutation[i] = this->permutation[i + j];
                this->permutation[i + j] = b;
            }
        }

    private:
        std::array<unsigned char, 256> permutation = DEFAULT_PERMUTATION;
        double originX, originY, originZ;
    };

    struct OctavePerlinNoiseSampler {
        OctavePerlinNoiseSampler() = default;
        OctavePerlinNoiseSampler(Random& rng, std::shared_ptr<std::vector<double>> amplitudes, int32_t firstOctave) : firstOctave(firstOctave), amplitudes(amplitudes) {
            throw std::runtime_error("Unimplemented function!");
        }

        ~OctavePerlinNoiseSampler() {
            for (PerlinNoiseSampler * sampler : samplers)
                delete sampler;
        }

        /// TODO:
        double sample(double x, double y, double z) {
            throw std::runtime_error("Unimplemented function!");
        }

        void reset(Random& rng) {
            for (PerlinNoiseSampler * sampler : samplers)
                sampler->reset(rng);
        }

    private:
        std::vector<PerlinNoiseSampler *> samplers;
        std::shared_ptr<std::vector<double>> amplitudes;
        int32_t firstOctave;
    };

    struct DoublePerlinNoiseSampler {
        DoublePerlinNoiseSampler() = default;
        DoublePerlinNoiseSampler(Random& rng, std::shared_ptr<std::vector<double>> amplitudes, int32_t firstOctave) : first(rng, amplitudes, firstOctave), second(rng, amplitudes, firstOctave) {}

        /// TODO:
        double sample(double x, double y, double z) {
            throw std::runtime_error("Unimplemented function!");
        }

        void reset(Random& rng) {
            this->first.reset(rng);
            this->second.reset(rng);
        }
    
    private:
        OctavePerlinNoiseSampler first, second;
    };
}

struct NoiseDefinition {
    NoiseDefinition() = default;

    detail::DoublePerlinNoiseSampler create(detail::Random& rng) {
        return detail::DoublePerlinNoiseSampler(rng, this->amplitudes, this->firstOctave);
    }
    /// TODO:
    detail::DoublePerlinNoiseSampler create(seed_t seed) {
        throw std::runtime_error("Unimplemented function!");
    }

    friend void to_json(nlohmann::json&, const NoiseDefinition&);
    friend void from_json(const nlohmann::json&, NoiseDefinition&);

    friend void postprocess_noise_definitions();

private:
    int32_t firstOctave;
    std::shared_ptr<std::vector<double>> amplitudes;

    uint64_t hash_upper, hash_lower;
};

void to_json(nlohmann::json& j, const NoiseDefinition& v) {
    j["firstOctave"] = v.firstOctave;
    j["amplitudes"] = *v.amplitudes;
}
void from_json(const nlohmann::json& j, NoiseDefinition& v) {
    v.firstOctave = j.at("firstOctave").get<int32_t>();
    v.amplitudes = std::shared_ptr<std::vector<double>>(&j.at("amplitudes").get<std::vector<double>>());
}

void postprocess_noise_definitions() {
    MD5 md5;
    HL_MD5_CTX ctx;

    Registry<NoiseDefinition>::get().for_each([&md5, &ctx](std::pair<std::string, NoiseDefinition>& p) {
        // hopefully this works
        /// TODO: does this work
        md5.MD5Init(&ctx);
        md5.MD5Update(&ctx, (unsigned char*)p.first.c_str(), p.first.length());

        unsigned char digest[16];
        md5.MD5Final(digest, &ctx);

        p.second.hash_lower = *(uint64_t*)(digest);
        p.second.hash_upper = *(uint64_t*)(digest[8]);
    });
}

#endif
#ifndef DPREADER_DENSITY_FUNCTION_HPP
#define DPREADER_DENSITY_FUNCTION_HPP

#include "../dpreader_fwd.hpp"
#include "../resource.hpp"
#include "../registry.hpp"
#include "noise.hpp"

namespace detail {
    struct DensityFunction$Base {
        virtual double sample(double x, double y, double z) = 0;
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const = 0;
        virtual nlohmann::json to_json() const = 0;
    };
    std::shared_ptr<DensityFunction$Base> parsedf(const nlohmann::json& j);
}

struct DensityFunction {
    std::shared_ptr<detail::DensityFunction$Base> func;

    double sample(double x, double y, double z);
};

namespace detail {
    struct DensityFunction$Reference : public DensityFunction$Base {
        std::string id;

        DensityFunction$Reference() = default;
        explicit DensityFunction$Reference(const std::string& id) : id(id) {}

        virtual double sample(double x, double y, double z) override {
            return Registry<DensityFunction>::get().get(this->id).sample(x, y, z);
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            // instantiate new function
            return Registry<DensityFunction>::get().get(this->id).func->bake(seed);
        }
        virtual nlohmann::json to_json() const override {
            return id;
        }
    };

    struct DensityFunction$Constant : public DensityFunction$Base {
        double argument;

        DensityFunction$Constant() = default;
        explicit DensityFunction$Constant(double argument) : argument(argument) {}

        virtual double sample(double x, double y, double z) override {
            return this->argument;
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Constant>(this->argument);
        }
        virtual nlohmann::json to_json() const override {
            return argument;
        }
    };

    struct DensityFunction$Unary : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> argument;

        DensityFunction$Unary() = default;
        DensityFunction$Unary(std::shared_ptr<DensityFunction$Base> argument) : argument(argument) {}

        virtual const char * get_typename() const = 0;
        virtual nlohmann::json to_json() const override {
            return {{"type", this->get_typename()}, {"argument", argument->to_json()}};
        }
    };

    namespace cache {
        struct FlatCache : public ResetableResource {
            /// TODO: this should be made thread-local to allow multi-threaded evaluation
            std::array<double, 16> last_results;

            virtual void reset() override {
                
            }
        };
    }
    /// TODO:
    struct DensityFunction$Interpolated : public DensityFunction$Unary {
        DensityFunction$Interpolated() = default;
        DensityFunction$Interpolated(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Interpolated>(this->argument->bake(seed));
        }
        
        virtual const char * get_typename() const override {
            return "interpolated";
        }
    };
    /// TODO:
    struct DensityFunction$FlatCache : public DensityFunction$Unary {
        std::shared_ptr<cache::FlatCache> cache = std::make_shared<cache::FlatCache>();
        std::shared_ptr<DensityFunction$Base> argument;

        DensityFunction$FlatCache() {
            ResourceManager::get().add_resource(this->cache);
        }
        explicit DensityFunction$FlatCache(std::shared_ptr<DensityFunction$Base> argument) : argument(argument) {
            ResourceManager::get().add_resource(this->cache);
        }

        virtual double sample(double x, double y, double z) override {
            /// TODO: unimplemented function
            throw std::runtime_error("Unimplemented function");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$FlatCache>(this->argument->bake(seed));
        }
        virtual const char * get_typename() const override {
            return "flat_cache";
        }
    };
    /// TODO:
    struct DensityFunction$CacheOnce : public DensityFunction$Unary {
        DensityFunction$CacheOnce() = default;
        DensityFunction$CacheOnce(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$CacheOnce>(this->argument->bake(seed));
        }
        
        virtual const char * get_typename() const override {
            return "flat_cache";
        }
    };
    /// TODO:
    struct DensityFunction$Cache2D : public DensityFunction$Unary {
        DensityFunction$Cache2D() = default;
        DensityFunction$Cache2D(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Cache2D>(this->argument->bake(seed));
        }
        
        virtual const char * get_typename() const override {
            return "cache_2d";
        }
    };
    /// TODO:
    struct DensityFunction$CacheAllInCell : public DensityFunction$Unary {
        DensityFunction$CacheAllInCell() = default;
        DensityFunction$CacheAllInCell(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$CacheAllInCell>(this->argument->bake(seed));
        }
        
        virtual const char * get_typename() const override {
            return "cache_all_in_cell";
        }
    };

    struct DensityFunction$Abs : public DensityFunction$Unary {
        DensityFunction$Abs() = default;
        DensityFunction$Abs(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "abs";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Abs>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return std::abs(argument->sample(x, y, z));
        }
    };
    struct DensityFunction$Square : public DensityFunction$Unary {
        DensityFunction$Square() = default;
        DensityFunction$Square(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "square";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Square>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            /// TODO: is it better to do `double d = argument->sample(x, y, z); return d * d;`?
            return std::pow(argument->sample(x, y, z), 2);
        }
    };
    struct DensityFunction$Cube : public DensityFunction$Unary {
        DensityFunction$Cube() = default;
        DensityFunction$Cube(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "cube";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Cube>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            /// TODO: see note on DensityFunction$Square.sample
            return std::pow(argument->sample(x, y, z), 3);
        }
    };
    struct DensityFunction$HalfNegative : public DensityFunction$Unary {
        DensityFunction$HalfNegative() = default;
        DensityFunction$HalfNegative(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "half_negative";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$HalfNegative>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            double d = argument->sample(x, y, z);
            return d < 0. ? d * 0.5 : d;
        }
    };
    struct DensityFunction$QuarterNegative : public DensityFunction$Unary {
        DensityFunction$QuarterNegative() = default;
        DensityFunction$QuarterNegative(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "quarter_negative";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$QuarterNegative>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            double d = argument->sample(x, y, z);
            return d < 0. ? d * 0.25 : d;
        }
    };
    struct DensityFunction$Squeeze : public DensityFunction$Unary {
        DensityFunction$Squeeze() = default;
        DensityFunction$Squeeze(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "squeeze";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Squeeze>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            double d = argument->sample(x, y, z);
            d = std::clamp(d, -1., 1.);
            return d / 2. - std::pow(d, 3) / 24.;
        }
    };
    struct DensityFunction$Invert : public DensityFunction$Unary {
        DensityFunction$Invert() = default;
        DensityFunction$Invert(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "invert";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Invert>(this->argument->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return 1. / argument->sample(x, y, z);
        }
    };

    struct DensityFunction$Binary : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> argument1, argument2;

        DensityFunction$Binary() = default;
        DensityFunction$Binary(std::shared_ptr<DensityFunction$Base> argument1, std::shared_ptr<DensityFunction$Base> argument2) : argument1(argument1), argument2(argument2) {}

        virtual const char * get_typename() const = 0;
        virtual nlohmann::json to_json() const override {
            return {{"type", this->get_typename()}, {"argument1", argument1->to_json()}, {"argument2", argument2->to_json()}};
        }
    };
    struct DensityFunction$Add : public DensityFunction$Binary {
        DensityFunction$Add() = default;
        DensityFunction$Add(std::shared_ptr<DensityFunction$Base> argument1, std::shared_ptr<DensityFunction$Base> argument2) : DensityFunction$Binary(argument1, argument2) {}

        virtual const char * get_typename() const override {
            return "add";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Add>(this->argument1->bake(seed), this->argument2->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return argument1->sample(x, y, z) + argument2->sample(x, y, z);
        }
    };
    struct DensityFunction$Mul : public DensityFunction$Binary {
        DensityFunction$Mul() = default;
        DensityFunction$Mul(std::shared_ptr<DensityFunction$Base> argument1, std::shared_ptr<DensityFunction$Base> argument2) : DensityFunction$Binary(argument1, argument2) {}

        virtual const char * get_typename() const override {
            return "mul";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Mul>(this->argument1->bake(seed), this->argument2->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return argument1->sample(x, y, z) * argument2->sample(x, y, z);
        }
    };
    struct DensityFunction$Min : public DensityFunction$Binary {
        DensityFunction$Min() = default;
        DensityFunction$Min(std::shared_ptr<DensityFunction$Base> argument1, std::shared_ptr<DensityFunction$Base> argument2) : DensityFunction$Binary(argument1, argument2) {}

        virtual const char * get_typename() const override {
            return "min";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Min>(this->argument1->bake(seed), this->argument2->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return std::min(argument1->sample(x, y, z), argument2->sample(x, y, z));
        }
    };
    struct DensityFunction$Max : public DensityFunction$Binary {
        DensityFunction$Max() = default;
        DensityFunction$Max(std::shared_ptr<DensityFunction$Base> argument1, std::shared_ptr<DensityFunction$Base> argument2) : DensityFunction$Binary(argument1, argument2) {}

        virtual const char * get_typename() const override {
            return "max";
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Max>(this->argument1->bake(seed), this->argument2->bake(seed));
        }
        virtual double sample(double x, double y, double z) override {
            return std::max(argument1->sample(x, y, z), argument2->sample(x, y, z));
        }
    };
    
    // probably redundant
    struct DensityFunction$BlendAlpha : public DensityFunction$Base {
        virtual double sample(double x, double y, double z) {
            return 1.0;
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$BlendAlpha>();
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "blend_alpha"}};
        }
    };
    struct DensityFunction$BlendOffset : public DensityFunction$Base {
        virtual double sample(double x, double y, double z) {
            return 0.0;
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$BlendOffset>();
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "blend_offset"}};
        }
    };
    struct DensityFunction$BlendDensity : public DensityFunction$Unary {
        DensityFunction$BlendDensity() = default;
        explicit DensityFunction$BlendDensity(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        // may be expanded in the future if blending is desired
        virtual double sample(double x, double y, double z) {
            return this->argument->sample(x, y, z);
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$BlendDensity>(this->argument->bake(seed));
        }
        virtual const char* get_typename() const {
            return "blend_density";
        }
    };
    struct DensityFunction$Beardifier : public DensityFunction$Base {
        /// TODO: actually do beardifying
        virtual double sample(double x, double y, double z) {
            return 0.0;
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$Beardifier>();
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "beardifier"}};
        }
    };

    /// TODO:
    struct DensityFunction$OldBlendedNoise : public DensityFunction$Base {
        double xz_scale, y_scale, xz_factor, y_factor, smear_scale_multiplier;

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        };
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual nlohmann::json to_json() const override {
            throw std::runtime_error("Unimplemented function!");
        };
    };
    struct DensityFunction$Noise : public DensityFunction$Base {
        std::string noise;
        double xz_scale, y_scale;

        DensityFunction$Noise() = default;
        DensityFunction$Noise(std::string noise, double xz_scale, double y_scale) : noise(noise), xz_scale(xz_scale), y_scale(y_scale) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Tried to sample unbaked sampler!");
        }
        /// TODO:
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "noise"}, {"noise", noise}, {"xz_scale", xz_scale}, {"y_scale", y_scale}};
        }
    };
    /// TODO:
    struct DensityFunction$EndIslands : public DensityFunction$Base {
        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Unimplemented function!");
        };
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            throw std::runtime_error("Unimplemented function!");
        }
        virtual nlohmann::json to_json() const override {
            throw std::runtime_error("Unimplemented function!");
        };
    };
    struct DensityFunction$BakedWeirdScaledSampler : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> input;
        DoublePerlinNoiseSampler noise;
        bool is_type_2;

        DensityFunction$BakedWeirdScaledSampler() = default;
        DensityFunction$BakedWeirdScaledSampler(std::shared_ptr<DensityFunction$Base> input, const DoublePerlinNoiseSampler& noise, bool is_type_2) : input(input), noise(noise), is_type_2(is_type_2) {}

        virtual double sample(double x, double y, double z) override {
            double density = this->input->sample(x, y, z);
            if (this->is_type_2) {
                if (density < -0.75) {
                    density = 0.5;
                } else if (density < -0.5) {
                    density = 0.75;
                } else if (density < 0.5) {
                    density = 1.0;
                } else {
                    density = density < 0.75 ? 2.0 : 3.0;
                }
            } else {
                if (density < -0.5) {
                    density = 0.75;
                } else if (density < 0.0) {
                    density = 1.0;
                } else {
                    density = (density < 0.5 ? 1.5 : 2.0);
                }
            }
            return this->noise.sample(x / density, y / density, z / density);
        }

        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            throw std::runtime_error("Tried to copy baked sampler!");
        }
        virtual nlohmann::json to_json() const override {
            throw std::runtime_error("Tried to convert baked sampler to JSON!");
        }
    };
    struct DensityFunction$WeirdScaledSampler : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> input;
        std::string noise;
        bool is_type_2;

        DensityFunction$WeirdScaledSampler() = default;
        DensityFunction$WeirdScaledSampler(std::shared_ptr<DensityFunction$Base> input, std::string noise, std::string type) : input(input), noise(noise), is_type_2(type == "type_2") {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Tried to sample unbaked sampler!");
        }
        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$BakedWeirdScaledSampler>(this->input->bake(seed), Registry<NoiseDefinition>::get().get(this->noise).create(seed), this->is_type_2);
        }

        virtual nlohmann::json to_json() const override {
            nlohmann::json noise_json;
            return {{"type", "weird_scaled_sampler"}, {"rarity_value_mapper", this->is_type_2 ? "type_2" : "type_1"}, {"noise", this->noise}, {"input", this->input->to_json()}};
        }
    };
    struct DensityFunction$BakedShiftedNoise : public DensityFunction$Base {
        DoublePerlinNoiseSampler noise;
        double xz_scale, y_scale;
        std::shared_ptr<DensityFunction$Base> shift_x, shift_y, shift_z;

        DensityFunction$BakedShiftedNoise() = default;
        DensityFunction$BakedShiftedNoise(DensityFunction$ShiftedNoise * def, seed_t seed) : xz_scale(def->xz_scale), y_scale(def->y_scale), shift_x(def->shift_x), shift_y(def->shift_y), shift_z(def->shift_z) {
            this->noise = Registry<NoiseDefinition>::get().get(def->noise).create(seed);
        }

        virtual double sample(double x, double y, double z) override {
            x *= this->xz_scale + this->shift_x->sample(x, y, z);
            y *= this->y_scale + this->shift_y->sample(x, y, z);
            z *= this->xz_scale + this->shift_z->sample(x, y, z);
            return this->noise.sample(x, y, z);
        }

        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            throw std::runtime_error("Tried to copy baked sampler!");
        }

        virtual nlohmann::json to_json() const override {
            throw std::runtime_error("Tried to convert baked sampler to JSON!");
        }
    };
    struct DensityFunction$ShiftedNoise : public DensityFunction$Base {
        std::string noise;
        double xz_scale, y_scale;
        std::shared_ptr<DensityFunction$Base> shift_x, shift_y, shift_z;

        DensityFunction$ShiftedNoise() = default;
        DensityFunction$ShiftedNoise(std::string noise, double xz_scale, double y_scale, std::shared_ptr<DensityFunction$Base> shift_x, std::shared_ptr<DensityFunction$Base> shift_y, std::shared_ptr<DensityFunction$Base> shift_z) : noise(noise), xz_scale(xz_scale), y_scale(y_scale), shift_x(shift_x), shift_y(shift_y), shift_z(shift_z) {}

        virtual double sample(double x, double y, double z) override {
            throw std::runtime_error("Tried to sample unbaked sampler!");
        }

        virtual std::shared_ptr<DensityFunction$Base> bake(seed_t seed) const override {
            return std::make_shared<DensityFunction$BakedShiftedNoise>(this);
        }

        virtual nlohmann::json to_json() const override {
            return {{"type", "shifted_noise"}, {"noise", this->noise}, {"xz_scale", this->xz_scale}, {"y_scale", this->y_scale}, {"shift_x", this->shift_x->to_json()}, {"shift_y", this->shift_y->to_json()}, {"shift_z", this->shift_z->to_json()}};
        }
    };
    struct DensityFunction$RangeChoice : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> input, when_in_range, when_out_of_range;
        double min_inclusive, max_exclusive;

        DensityFunction$RangeChoice() = default;
        DensityFunction$RangeChoice(std::shared_ptr<DensityFunction$Base> input, double min_inclusive, double max_exclusive, std::shared_ptr<DensityFunction$Base> when_in_range, std::shared_ptr<DensityFunction$Base> when_out_of_range) : input(input), min_inclusive(min_inclusive), max_exclusive(max_exclusive), when_in_range(when_in_range), when_out_of_range(when_out_of_range) {}

        virtual double sample(double x, double y, double z) override {
            double input = this->input->sample(x, y, z);
            if (min_inclusive <= input && input < max_exclusive) {
                return this->when_in_range->sample(x, y, z);
            }
            return this->when_out_of_range->sample(x, y, z);
        }

        virtual nlohmann::json to_json() const override {
            return {{"type", "range_choice"}, {"input", this->input->to_json()}, {"when_in_range", this->when_in_range->to_json()}, {"when_out_of_range", this->when_out_of_range->to_json()}, {"min_inclusive", this->min_inclusive}, {"max_exclusive", this->max_exclusive}};
        }
    };
    struct DensityFunction$ShiftA : public DensityFunction$Base {
        std::string argument;

        DensityFunction$ShiftA() = default;
        DensityFunction$ShiftA(std::string argument) : argument(argument) {}

        virtual double sample(double x, double y, double z) override {
            /// TODO: argument is the ID of a noise, meaning that this function needs to do a registry lookup (see note on DensityFunction$Reference)
            throw std::runtime_error("Unimplemented function DensityFunction$ShiftA.sample!");
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "shift_a"}, {"argument", argument}};
        }
    };
    struct DensityFunction$ShiftB : public DensityFunction$Base {
        std::string argument;

        DensityFunction$ShiftB() = default;
        DensityFunction$ShiftB(std::string argument) : argument(argument) {}

        virtual double sample(double x, double y, double z) override {
            /// TODO: argument is the ID of a noise, meaning that this function needs to do a registry lookup (see note on DensityFunction$Reference)
            throw std::runtime_error("Unimplemented function DensityFunction$ShiftB.sample!");
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "shift_b"}, {"argument", argument}};
        }
    };
    struct DensityFunction$Shift : public DensityFunction$Base {
        std::string argument;

        DensityFunction$Shift() = default;
        DensityFunction$Shift(std::string argument) : argument(argument) {}

        virtual double sample(double x, double y, double z) override {
            /// TODO: argument is the ID of a noise, meaning that this function needs to do a registry lookup (see note on DensityFunction$Reference)
            throw std::runtime_error("Unimplemented function DensityFunction$Shift.sample!");
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "shift"}, {"argument", argument}};
        }
    };
    struct DensityFunction$Clamp : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> input;
        double min, max;

        DensityFunction$Clamp() = default;
        DensityFunction$Clamp(std::shared_ptr<DensityFunction$Base> input, double min, double max) : input(input), min(min), max(max) {}

        virtual double sample(double x, double y, double z) override {
            return std::clamp(input->sample(x, y, z), min, max);
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "clamp"}, {"input", input->to_json()}, {"min", min}, {"max", max}};
        }
    };
    struct DensityFunction$YClampedGradient : public DensityFunction$Base {
        int32_t from_y, to_y;
        double from_value, to_value;

        DensityFunction$YClampedGradient() = default;
        DensityFunction$YClampedGradient(int32_t from_y, int32_t to_y, double from_value, double to_value) : from_y(from_y), to_y(to_y), from_value(from_value), to_value(to_value) {}

        virtual double sample(double x, double y, double z) override {
            double delta = (y - (double)this->from_y) / ((double)this->to_y - (double)this->from_y);
            return std::lerp(this->from_value, this->to_value, delta);
        }

        virtual nlohmann::json to_json() const override {
            return {{"type", "y_clamped_gradient"}, {"from_y", this->from_y}, {"to_y", this->to_y}, {"from_value", this->from_value}, {"to_value", this->to_value}};
        }
    };
    struct DensityFunction$FindTopSurface : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> density, upper_bound;
        int32_t lower_bound, cell_height;

        DensityFunction$FindTopSurface() = default;
        DensityFunction$FindTopSurface(std::shared_ptr<DensityFunction$Base> density, std::shared_ptr<DensityFunction$Base> upper_bound, int32_t lower_bound, int32_t cell_height) : density(density), upper_bound(upper_bound), lower_bound(lower_bound), cell_height(cell_height) {}

        virtual double sample(double x, double y, double z) override {
            int32_t start = std::floor(this->upper_bound->sample(x, y, z) / this->cell_height) * this->cell_height;
            if (start <= this->lower_bound) return this->lower_bound;
            for (int32_t checkY = start; checkY >= this->lower_bound; checkY -= this->cell_height)
                if (this->density->sample(x, checkY, z) > 0.) return checkY;
            return this->lower_bound;
        }

        virtual nlohmann::json to_json() const override {
            return {{"type", "find_top_surface"}, {"density", this->density->to_json()}, {"upper_bound", this->upper_bound->to_json()}, {"lower_bound", this->lower_bound}, {"cell_height", this->cell_height}};
        }
    };

    namespace spline {
        struct SplineObject;

        using Spline = std::variant<float, SplineObject>;

        float spline_sample(Spline var, double x, double y, double z);
        nlohmann::json spline_to_json(const Spline& var);
        Spline spline_from_json(const nlohmann::json& j);

        struct SplineObject {
            std::shared_ptr<DensityFunction$Base> coordinate;

            std::vector<float> locations;
            std::vector<Spline> values;
            std::vector<float> derivatives;

            SplineObject() = default;
            explicit SplineObject(const nlohmann::json& j) {
                this->coordinate = parsedf(j.at("coordinate"));
                const nlohmann::json& points = j.at("points");
                if (!points.is_array()) throw std::runtime_error("Error in deserialization of SplineObject: expected array for \"points\", got " + (std::string)j.type_name());
                this->locations.reserve(points.size());
                this->values.reserve(points.size());
                this->derivatives.reserve(points.size());
                for (const nlohmann::json& point : points) {
                    this->locations.push_back(point.at("location").get<float>());
                    this->values.push_back(spline_from_json(point.at("value")));
                    if (point.contains("derivative")) this->derivatives.push_back(point.at("derivative").get<float>());
                    else this->derivatives.push_back(0.);
                }
            }

            float sample(double x, double y, double z) {
                float coord = this->coordinate->sample(x, y, z);
                int32_t upper_idx = this->find_range_idx(coord);
                int32_t lower_idx = upper_idx - 1;
                if (lower_idx < 0)
                    return this->sample_outside_range(coord, spline_sample(this->values.at(0), x, y, z), 0);
                if (upper_idx == this->locations.size())
                    return this->sample_outside_range(coord, spline_sample(this->values.at(upper_idx), x, y, z), upper_idx);
                float lower_loc = this->locations.at(lower_idx);
                float upper_loc = this->locations.at(upper_idx);
                float progress = (coord - lower_loc) / (upper_loc - lower_loc);
                float lower_val = spline_sample(this->values.at(lower_idx), x, y, z);
                float upper_val = spline_sample(this->values.at(upper_idx), x, y, z);
                float lower_deriv = this->derivatives.at(lower_idx);
                float upper_deriv = this->derivatives.at(upper_idx);
                float lower_res = lower_deriv * (upper_loc - lower_loc) - (upper_val * lower_val);
                float upper_res = (upper_val - lower_val) - upper_deriv * (upper_loc - lower_loc);
                return std::lerp(lower_val, upper_val, progress) + progress * (1.f - progress) * std::lerp(lower_res, upper_res, progress);
            }

            nlohmann::json to_json() const {
                nlohmann::json j;
                j["coordinate"] = this->coordinate->to_json();
                j["points"] = {};
                for (std::size_t i = 0; i < this->locations.size(); ++i) {
                    j["points"][i] = {{"location", this->locations.at(i)}, {"value", spline_to_json(this->values.at(i))}, {"derivative", this->derivatives.at(i)}};
                }
                return j;
            }
        
        private:
            int32_t find_range_idx(float coord) {
                // binary search
                int32_t max = this->locations.size(), min = 0;

                while (max > 0) {
                    int32_t halfMax = max / 2;
                    int32_t mid = min + halfMax;
                    if (this->locations.at(mid) > coord) {
                        max = halfMax;
                    } else {
                        min = mid + 1;
                        max -= halfMax + 1;
                    }
                }

                return min;
            }

            float sample_outside_range(float coord, float value, int32_t i) {
                if (this->derivatives.at(i) == 0) return value;
                return value + this->derivatives.at(i) * (coord - this->locations.at(i));
            }
        };

        Spline spline_from_json(const nlohmann::json& j) {
            if (j.is_number()) return j.get<float>();
            return SplineObject(j);
        }
        nlohmann::json spline_to_json(const Spline& v) {
            if (std::holds_alternative<float>(v)) return std::get<float>(v);
            return std::get<SplineObject>(v).to_json();
        }

        float spline_sample(Spline var, double x, double y, double z) {
            if (std::holds_alternative<float>(var)) return std::get<float>(var);
            return std::get<SplineObject>(var).sample(x, y, z);
        }
    }
    struct DensityFunction$Spline : public DensityFunction$Base {
        spline::Spline spline;

        DensityFunction$Spline() = default;
        explicit DensityFunction$Spline(const nlohmann::json& j) : spline(spline::spline_from_json(j.at("spline"))) {}

        virtual double sample(double x, double y, double z) override {
            return spline::spline_sample(this->spline, x, y, z);
        }

        virtual nlohmann::json to_json() const override {
            return {{"type", "spline"}, {"spline", spline::spline_to_json(this->spline)}};
        }
    };

    std::shared_ptr<DensityFunction$Base> parsedf(const nlohmann::json& j) {
        if (j.is_string()) {
            return std::make_shared<DensityFunction$Reference>(j.get<std::string>());
        }
        if (j.is_number()) {
            return std::make_shared<DensityFunction$Constant>(j.get<double>());
        }

        std::string type = j.at("type");
        checkns(type);
        if (type == "constant")
            return std::make_shared<DensityFunction$Constant>(j.at("argument"));
        else if (type == "interpolated")
            return std::make_shared<DensityFunction$Interpolated>(parsedf(j.at("argument")));
        else if (type == "flat_cache")
            return std::make_shared<DensityFunction$FlatCache>(parsedf(j.at("argument")));
        else if (type == "cache_once")
            return std::make_shared<DensityFunction$CacheOnce>(parsedf(j.at("argument")));
        else if (type == "cache_2d")
            return std::make_shared<DensityFunction$Cache2D>(parsedf(j.at("argument")));
        else if (type == "cache_all_in_cell")
            return std::make_shared<DensityFunction$CacheAllInCell>(parsedf(j.at("argument")));
        else if (type == "abs")
            return std::make_shared<DensityFunction$Abs>(parsedf(j.at("argument")));
        else if (type == "square")
            return std::make_shared<DensityFunction$Square>(parsedf(j.at("argument")));
        else if (type == "cube")
            return std::make_shared<DensityFunction$Cube>(parsedf(j.at("argument")));
        else if (type == "half_negative")
            return std::make_shared<DensityFunction$HalfNegative>(parsedf(j.at("argument")));
        else if (type == "quarter_negative")
            return std::make_shared<DensityFunction$QuarterNegative>(parsedf(j.at("argument")));
        else if (type == "squeeze")
            return std::make_shared<DensityFunction$Squeeze>(parsedf(j.at("argument")));
        else if (type == "invert")
            return std::make_shared<DensityFunction$Invert>(parsedf(j.at("argument")));
        else if (type == "add")
            return std::make_shared<DensityFunction$Add>(parsedf(j.at("argument1")), parsedf(j.at("argument2")));
        else if (type == "mul")
            return std::make_shared<DensityFunction$Mul>(parsedf(j.at("argument1")), parsedf(j.at("argument2")));
        else if (type == "min")
            return std::make_shared<DensityFunction$Min>(parsedf(j.at("argument1")), parsedf(j.at("argument2")));
        else if (type == "max")
            return std::make_shared<DensityFunction$Max>(parsedf(j.at("argument1")), parsedf(j.at("argument2")));
        else if (type == "blend_alpha")
            return std::make_shared<DensityFunction$BlendAlpha>();
        else if (type == "blend_offset")
            return std::make_shared<DensityFunction$BlendOffset>();
        else if (type == "blend_density")
            return std::make_shared<DensityFunction$BlendDensity>(parsedf(j.at("argument")));
        else if (type == "beardifier")
            return std::make_shared<DensityFunction$Beardifier>();
        else if (type == "old_blended_noise")
            return std::make_shared<DensityFunction$OldBlendedNoise>(); // TODO: fill arguments
        else if (type == "noise")
            return std::make_shared<DensityFunction$Noise>(j.at("noise"), j.at("xz_scale"), j.at("y_scale"));
        else if (type == "end_islands")
            return std::make_shared<DensityFunction$EndIslands>();
        else if (type == "weird_scaled_sampler")
            return std::make_shared<DensityFunction$WeirdScaledSampler>(
                parsedf(j.at("input")),
                j.at("noise"),
                j.at("rarity_value_mapper")
            );
        else if (type == "shifted_noise")
            return std::make_shared<DensityFunction$ShiftedNoise>(
                j.at("noise"),
                j.at("xz_scale"),
                j.at("y_scale"),
                parsedf(j.at("shift_x")),
                parsedf(j.at("shift_y")),
                parsedf(j.at("shift_z"))
            );
        else if (type == "range_choice")
            return std::make_shared<DensityFunction$RangeChoice>(
                parsedf(j.at("input")),
                j.at("min_inclusive"),
                j.at("max_exclusive"),
                parsedf(j.at("when_in_range")),
                parsedf(j.at("when_out_of_range"))
            );
        else if (type == "shift_a")
            return std::make_shared<DensityFunction$ShiftA>(j.at("argument"));
        else if (type == "shift_b")
            return std::make_shared<DensityFunction$ShiftB>(j.at("argument"));
        else if (type == "shift")
            return std::make_shared<DensityFunction$Shift>(j.at("argument"));
        else if (type == "clamp")
            return std::make_shared<DensityFunction$Clamp>(
                parsedf(j.at("input")),
                j.at("min"),
                j.at("max")
            );
        else if (type == "y_clamped_gradient")
            return std::make_shared<DensityFunction$YClampedGradient>(
                j.at("from_y"),
                j.at("to_y"),
                j.at("from_value"),
                j.at("to_value")
            );
        else if (type == "find_top_surface")
            return std::make_shared<DensityFunction$FindTopSurface>(
                parsedf(j.at("density")),
                parsedf(j.at("upper_bound")),
                j.at("lower_bound"),
                j.at("cell_height")
            );
        else if (type == "spline")
            return std::make_shared<DensityFunction$Spline>(j);
        throw std::runtime_error("Unrecognised density function type " + type + "!");
    }
};

double DensityFunction::sample(double x, double y, double z) {
    return this->func->sample(x, y, z);
}
void to_json(nlohmann::json& j, const DensityFunction& v) {
    j = v.func->to_json();
}
void from_json(const nlohmann::json& j, DensityFunction& v) {
    v.func = detail::parsedf(j);
}

struct NoiseRouter {
    // since 1.21.9
    std::optional<DensityFunction> preliminary_surface_level = std::nullopt;
    // before 1.21.9
    std::optional<DensityFunction> initial_density_without_jaggedness = std::nullopt;
    DensityFunction final_density;
    DensityFunction barrier;
    DensityFunction fluid_level_floodedness;
    DensityFunction fluid_level_spread;
    DensityFunction lava;
    DensityFunction vein_toggle;
    DensityFunction vein_ridged;
    DensityFunction vein_gap;
    DensityFunction temperature;
    DensityFunction vegetation;
    DensityFunction continents;
    DensityFunction erosion;
    DensityFunction depth;
    DensityFunction ridges;
};
void to_json(nlohmann::json& j, const NoiseRouter& v) {
    if (v.preliminary_surface_level.has_value()) j["preliminary_surface_level"] = v.preliminary_surface_level.value();
    if (v.initial_density_without_jaggedness.has_value()) j["initial_density_without_jaggedness"] = v.initial_density_without_jaggedness.value();
    j["final_density"] = v.final_density;
    j["barrier"] = v.barrier;
    j["fluid_level_floodedness"] = v.fluid_level_floodedness;
    j["fluid_level_spread"] = v.fluid_level_spread;
    j["lava"] = v.lava;
    j["vein_toggle"] = v.vein_toggle;
    j["vein_ridged"] = v.vein_ridged;
    j["vein_gap"] = v.vein_gap;
    j["temperature"] = v.temperature;
    j["vegetation"] = v.vegetation;
    j["continents"] = v.continents;
    j["erosion"] = v.erosion;
    j["depth"] = v.depth;
    j["ridges"] = v.ridges;
}
void from_json(const nlohmann::json& j, NoiseRouter& v) {
    if (j.contains("preliminary_surface_level") && !j.at("preliminary_surface_level").is_null())
        v.preliminary_surface_level = j.at("preliminary_surface_level").get<DensityFunction>();
    if (j.contains("initial_density_without_jaggedness") && !j.at("initial_density_without_jaggedness").is_null())
        v.initial_density_without_jaggedness = j.at("initial_density_without_jaggedness").get<DensityFunction>();

    v.final_density = j.at("final_density").get<DensityFunction>();
    v.barrier = j.at("barrier").get<DensityFunction>();
    v.fluid_level_floodedness = j.at("fluid_level_floodedness").get<DensityFunction>();
    v.fluid_level_spread = j.at("fluid_level_spread").get<DensityFunction>();
    v.lava = j.at("lava").get<DensityFunction>();
    v.vein_toggle = j.at("vein_toggle").get<DensityFunction>();
    v.vein_ridged = j.at("vein_ridged").get<DensityFunction>();
    v.vein_gap = j.at("vein_gap").get<DensityFunction>();
    v.temperature = j.at("temperature").get<DensityFunction>();
    v.vegetation = j.at("vegetation").get<DensityFunction>();
    v.continents = j.at("continents").get<DensityFunction>();
    v.erosion = j.at("erosion").get<DensityFunction>();
    v.depth = j.at("depth").get<DensityFunction>();
    v.ridges = j.at("ridges").get<DensityFunction>();
}

#endif
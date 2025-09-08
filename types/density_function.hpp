#ifndef DENSITY_FUNCTION_HPP
#define DENSITY_FUNCTION_HPP

#include "../include/nlohmann/json.hpp"
#include "../resource.hpp"
#include "../registry.hpp"
#include "noise.hpp"

namespace detail {
    struct DensityFunction$Base {
        virtual double sample(double x, double y, double z) = 0;
        virtual nlohmann::json to_json() const = 0;
    };
    std::shared_ptr<DensityFunction$Base> parsedf(const nlohmann::json& j);

    struct DensityFunction$Reference : public DensityFunction$Base {
        std::string id;

        DensityFunction$Reference() = default;
        explicit DensityFunction$Reference(const std::string& id) : id(id) {}

        virtual double sample(double x, double y, double z) override {
            return Registry<DensityFunction>::get().get(this->id).sample(x, y, z);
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
        virtual nlohmann::json to_json() const override {
            return argument;
        }
    };

    namespace cache {
        struct FlatCache : public ResetableResource {
            /// TODO: this should be made thread_local to allow multi-threaded evaluation
            std::array<double, 16> last_results;

            virtual void reset() override {
                
            }
        };
    }
    /// TODO:
    struct DensityFunction$Interpolated : public DensityFunction$Base {};
    /// TODO:
    struct DensityFunction$FlatCache : public DensityFunction$Base {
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
        virtual nlohmann::json to_json() const override {
            return {{"type", "flat_cache"}, {"argument", this->argument->to_json()}};
        }
    };
    /// TODO:
    struct DensityFunction$CacheOnce : public DensityFunction$Base {};
    /// TODO:
    struct DensityFunction$Cache2D : public DensityFunction$Base {};
    /// TODO:
    struct DensityFunction$CacheAllInCell : public DensityFunction$Base {};

    struct DensityFunction$Unary : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> argument;

        DensityFunction$Unary() = default;
        DensityFunction$Unary(std::shared_ptr<DensityFunction$Base> argument) : argument(argument) {}

        virtual const char * get_typename() const = 0;
        virtual nlohmann::json to_json() const override {
            return {{"type", this->get_typename()}, {"argument", argument->to_json()}};
        }
    };
    struct DensityFunction$Abs : public DensityFunction$Unary {
        DensityFunction$Abs() = default;
        DensityFunction$Abs(std::shared_ptr<DensityFunction$Base> argument) : DensityFunction$Unary(argument) {}

        virtual const char * get_typename() const override {
            return "abs";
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
        virtual const char * get_typename() const override {
            return "add";
        }
        virtual double sample(double x, double y, double z) override {
            return argument1->sample(x, y, z) + argument2->sample(x, y, z);
        }
    };
    struct DensityFunction$Mul : public DensityFunction$Binary {
        virtual const char * get_typename() const override {
            return "mul";
        }
        virtual double sample(double x, double y, double z) override {
            return argument1->sample(x, y, z) * argument2->sample(x, y, z);
        }
    };
    struct DensityFunction$Min : public DensityFunction$Binary {
        virtual const char * get_typename() const override {
            return "min";
        }
        virtual double sample(double x, double y, double z) override {
            return std::min(argument1->sample(x, y, z), argument2->sample(x, y, z));
        }
    };
    struct DensityFunction$Max : public DensityFunction$Binary {
        virtual const char * get_typename() const override {
            return "max";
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

        virtual nlohmann::json to_json() const {
            return {{"type", "blend_alpha"}};
        }
    };
    struct DensityFunction$BlendOffset : public DensityFunction$Base {
        virtual double sample(double x, double y, double z) {
            return 0.0;
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "blend_offset"}};
        }
    };
    struct DensityFunction$BlendDensity : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> density;

        DensityFunction$BlendDensity() = default;
        explicit DensityFunction$BlendDensity(std::shared_ptr<DensityFunction$Base> density) : density(density) {}

        // may be expanded in the future if blending is desired
        virtual double sample(double x, double y, double z) {
            return this->density->sample(x, y, z);
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "blend_density"}, {"density", this->density->to_json()}};
        }
    };
    struct DensityFunction$Beardifier : public DensityFunction$Base {
        /// TODO: actually do beardifying
        virtual double sample(double x, double y, double z) {
            return 0.0;
        }

        virtual nlohmann::json to_json() const {
            return {{"type", "beardifier"}};
        }
    };

    /// TODO:
    struct DensityFunction$OldBlendedNoise : public DensityFunction$Base {};
    struct DensityFunction$Noise : public DensityFunction$Base {
        std::string noise;
        double xz_scale, y_scale;

        DensityFunction$Noise() = default;
        DensityFunction$Noise(std::string noise, double xz_scale, double y_scale) : noise(noise), xz_scale(xz_scale), y_scale(y_scale) {}

        virtual double sample(double x, double y, double z) override {
            return Registry<Noise>::get().get(this->noise).sample(x, y, z);
        }
        virtual nlohmann::json to_json() const override {
            return {{"type", "noise"}, {"noise", noise}, {"xz_scale", xz_scale}, {"y_scale", y_scale}};
        }
    };
    /// TODO:
    struct DensityFunction$EndIslands : public DensityFunction$Base {};
    struct DensityFunction$WeirdScaledSampler : public DensityFunction$Base {
        std::shared_ptr<DensityFunction$Base> input;
        std::shared_ptr<Noise> noise;
        bool is_type_2;

        DensityFunction$WeirdScaledSampler() = default;
        DensityFunction$WeirdScaledSampler(std::shared_ptr<DensityFunction$Base> input, std::shared_ptr<Noise> noise, std::string type) : input(input), noise(noise), is_type_2(type == "type_2") {}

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
            return density * std::abs(this->noise->sample(x / density, y / density, z / density));
        }

        virtual nlohmann::json to_json() const override {
            nlohmann::json noise_json;
            ::to_json(noise_json, *this->noise);
            return {{"type", "weird_scaled_sampler"}, {"rarity_value_mapper", this->is_type_2 ? "type_2" : "type_1"}, {"noise", noise_json}, {"input", this->input->to_json()}};
        }
    };
    /// TODO:
    struct DensityFunction$ShiftedNoise : public DensityFunction$Base {};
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
        explicit DensityFunction$Spline(const nlohmann::json& j) : spline(spline::spline_from_json(j)) {}

        virtual double sample(double x, double y, double z) override {
            return spline::spline_sample(this->spline, x, y, z);
        }

        virtual nlohmann::json to_json() const override {
            return spline::spline_to_json(this->spline);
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
        /// TODO: finish this function
        throw std::runtime_error("Unimplemented function parsedf!");
    }
};
struct DensityFunction {
    std::shared_ptr<detail::DensityFunction$Base> func;

    double sample(double x, double y, double z) {
        return this->func->sample(x, y, z);
    }
};
void to_json(nlohmann::json& j, const DensityFunction& v) {
    j = v.func->to_json();
}
void from_json(const nlohmann::json& j, DensityFunction& v) {
    v.func = detail::parsedf(j);
}

struct NoiseRouter {
    // since 1.21.9
    std::optional<DensityFunction> preliminary_surface_level;
    // before 1.21.9
    std::optional<DensityFunction> initial_density_without_jaggedness;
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
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE_WITH_DEFAULT(NoiseRouter, preliminary_surface_level, initial_density_without_jaggedness, final_density, barrier, fluid_level_floodedness, fluid_level_spread, lava, vein_toggle, vein_ridged, vein_gap, temperature, vegetation, continents, erosion, depth, ridges)

#endif
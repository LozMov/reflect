//
// Created by LozMov on 2026-09-26.
//

#ifndef REFLECT_CONFIG_HPP
#define REFLECT_CONFIG_HPP
#include <iostream>
#include <meta>

struct Limit {
    int lower;
    int upper;
};

struct Config {
    [[=Limit{1024, 65535}]]
    int port;
};

constexpr bool validate(auto&& cfg) {
    constexpr auto r = remove_cvref(type_of(^^cfg));
    constexpr auto ctx = std::meta::access_context::current();
    constexpr static auto members = std::define_static_array(nonstatic_data_members_of(r, ctx));
    template for (constexpr auto mem : members) {
        constexpr static auto limits = std::define_static_array(std::meta::annotations_of_with_type(mem, ^^Limit));
        template for (constexpr auto l : limits) {
            auto [lower, upper] = extract<Limit>(l);
            if (cfg.[:mem:] < lower || cfg.[:mem:] > upper) {
                if !consteval {
                    std::cerr << "Validation failed for member: " << display_string_of(type_of(mem)) << ' ' <<
                        identifier_of(mem) << "\n";
                }
                return false;
            }
        }
    }
    return true;
}

static_assert(validate(Config{.port = 1024}));
static_assert(!validate(Config{.port = 80}));

#endif //REFLECT_CONFIG_HPP

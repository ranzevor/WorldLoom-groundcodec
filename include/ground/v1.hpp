#pragma once

#include "wire.hpp"
#include <cstdint>
#include <type_traits>

namespace surface_contract {
enum Use : unsigned {
    Wild=0,Sea=1,Lake=2,River=3,Beach=4,Rock=5,Forest=6,Grass=7,Scrub=8,
    Cropland=9,Wetland=10,Residential=11,Commercial=12,Industrial=13,
    Asphalt=14,Arterial=15,Rail=16,Runway=17,Park=18,Building=19,
    Tower=20,Warehouse=21,Deck=22,Port=23,Ice=24,Bare=25,Orchard=26,
    Trail=27,Quay=28,Sport=29
};

struct Ground {
    double metres{},slope{},shore{};
    unsigned use{},height{},finish{},source{};
    bool nearSea{},coastal{};
    unsigned clearance{};
};
struct CodecV1 {
    std::uint64_t (*encode)(const Ground&) noexcept;
    Ground (*decode)(std::uint64_t) noexcept;
};
inline constexpr const char* service="terrain.ground.v1";
static_assert(std::is_standard_layout_v<Ground> && std::is_standard_layout_v<CodecV1>);
} // namespace surface_contract

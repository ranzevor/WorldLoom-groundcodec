#pragma once
namespace surface_contract {
using ScalarBits=unsigned long long;
inline constexpr unsigned Source(ScalarBits code) noexcept {
    return static_cast<unsigned>((code>>48)&7u);
}
inline constexpr ScalarBits Provenance(unsigned source) noexcept {
    return ScalarBits(source&7u)<<48;
}
}

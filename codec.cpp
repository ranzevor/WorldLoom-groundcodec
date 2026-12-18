#include <ground/v1.hpp>
#include <worldloom/package/native_api.hpp>

#include <algorithm>
#include <cmath>

namespace {
namespace native=worldloom::package::native;
using namespace surface_contract;
using Word=std::uint64_t;
bool Raised(unsigned use) {return use==Building || use==Tower || use==Warehouse;}

// This scalar crosses the numerical model boundary as an exact binary64 integer.
// The grade field carries clearance on structural footprints.
Word Pack(const Ground& g) noexcept {
    const auto elevation=Word(std::clamp(std::llround(g.metres*2)+24000,0LL,65535LL));
    const auto grade=Word(std::clamp(std::llround(Raised(g.use)?g.clearance*.5:g.slope*48),0LL,63LL));
    const auto distance=Word(std::clamp(std::llround(g.shore*.5),0LL,127LL));
    return elevation | (Word(g.use&31)<<16) | (grade<<21) | (distance<<27)
        | (Word(std::min(g.height,1023u))<<34) | (Word(g.finish&15)<<44)
        | Provenance(g.source) | (Word(g.nearSea)<<51) | (Word(g.coastal)<<52);
}
Ground Unpack(Word value) noexcept {
    const auto use=unsigned(value>>16&31),grade=unsigned(value>>21&63);
    const bool raised=Raised(use);
    return {(int(value&65535)-24000)*.5,raised?0.:double(grade)/48.,double(value>>27&127)*2.,
            use,unsigned(value>>34&1023),unsigned(value>>44&15),Source(value),
            bool(value>>51&1),bool(value>>52&1),raised?grade*2u:0u};
}
constexpr CodecV1 codec{Pack,Unpack};
constexpr native::Service services[]{native::Provide("contract",service,codec)};
constexpr auto exports=native::Publish(WORLDLOOM_EXTENSION_ID,WORLDLOOM_EXTENSION_VERSION,services);
}
WORLDLOOM_NATIVE_ENTRY const native::Exports* WORLDLOOM_NATIVE_CALL worldloom_extension_v1(
    const native::Imports* host) noexcept {
    return native::Compatible(host)?&exports:nullptr;
}

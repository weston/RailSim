#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace rail {
enum class Finish { Jade, Blue, Ruby, Gold, Pearl, Violet, Graphite, Count };
inline constexpr std::array<const char*,7> names{"Jade","Blue","Ruby","Gold","Pearl","Violet","Graphite"};
inline constexpr std::array<unsigned,7> colors{0x079d99,0x126bcc,0xb61a37,0xe7a826,0xe5edf0,0x6944ad,0x293746};
struct Spec {
    int version=1;
    Finish paint=Finish::Jade;
    int noseCm=1080, cars=3, speedKmh=320;
    double nose() const { return noseCm*.01; }
    double door() const { return -nose()-1.6; }
    bool operator==(const Spec&) const = default;
};
bool valid(const Spec& spec);
std::string encode(const Spec& spec);
bool decode(std::string_view source, Spec& out);
struct Proposal {
    Spec spec;
    std::string error;
    explicit operator bool() const { return error.empty() && valid(spec); }
};
struct Designer {
    virtual ~Designer()=default;
    virtual Proposal interpret(std::string_view prompt, Spec base) const=0;
};
class LocalDesigner final : public Designer {
public:
    Proposal interpret(std::string_view prompt, Spec base) const override;
    // Packed sRGB, white paper. Side elevation with the cab facing right.
    Proposal sketch(const std::vector<uint32_t>& pixels, int width, int height, Spec base) const;
};
}

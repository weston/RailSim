#pragma once
#include "Fleet.h"
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace rail {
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

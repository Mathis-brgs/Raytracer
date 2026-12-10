#pragma once

#include "colour/colour.hpp"

// Declared, not included: hit_info.hpp already includes this file, so including it back would loop.
// A reference parameter only needs the name.
struct HitInfo;
class Light;

class Material {
public:
    virtual ~Material() = default;
    // The hit's own colour (RFC part 02, 2.2): lit by the sun, or only by ambient when in shadow.
    virtual Colour shade(const HitInfo& hit, const Light& light, double ambient, bool inShadow) const = 0;

    // How much the surface reflects: 0, not at all, to 1, a perfect mirror.
    virtual double reflectivity() const { return 0.0; }
};

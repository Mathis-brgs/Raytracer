#pragma once

#include "colour/colour.hpp"
#include "material/material.hpp"

// A matte surface (Lambert's law): the more it faces the light, the brighter it is.
class LambertMaterial : public Material {
private:
    Colour _colour;
    double _reflectivity;

public:
    LambertMaterial(const Colour& colour, double reflectivity = 0.0);

    Colour shade(const HitInfo& hit, const Light& light, double ambient, bool inShadow) const override;
    double reflectivity() const override;
};

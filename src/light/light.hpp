#pragma once

#include "colour/colour.hpp"
#include "math/vector.hpp"

// The sun: so far away that its rays are parallel. Only their direction counts, not where it is.
class Light {
private:
    Vector _direction;
    Colour _colour;

public:
    // direction: the way the sunlight travels, as in the client's scene file (down: y < 0).
    Light(const Vector& direction, const Colour& colour);

    Vector direction() const;
    Colour colour() const;
};

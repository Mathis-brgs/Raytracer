#include "light/light.hpp"

Light::Light(const Vector& direction, const Colour& colour)
    : _direction(direction), _colour(colour) {}

Vector Light::direction() const { return _direction; }
Colour Light::colour() const { return _colour; }

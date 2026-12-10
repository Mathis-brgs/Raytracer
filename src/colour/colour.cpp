#include "colour/colour.hpp"

Colour::Colour(double r, double g, double b)
    : _r(r), _g(g), _b(b) {}

double Colour::r() const { return _r; }
double Colour::g() const { return _g; }
double Colour::b() const { return _b; }

Colour Colour::operator+(const Colour& other) const {
    return Colour(_r + other._r, _g + other._g, _b + other._b);
}

Colour Colour::operator*(double factor) const {
    return Colour(_r * factor, _g * factor, _b * factor);
}

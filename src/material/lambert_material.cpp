#include "material/lambert_material.hpp"

#include <algorithm>

#include "geometry/hit_info.hpp"
#include "light/light.hpp"
#include "math/vector.hpp"

LambertMaterial::LambertMaterial(const Colour& colour, double reflectivity)
    : _colour(colour), _reflectivity(reflectivity) {}

double LambertMaterial::reflectivity() const { return _reflectivity; }

// RFC part 02, 2.2: c x ambient in shadow, c x (ambient + max(0, N . L)) in the sun.
Colour LambertMaterial::shade(const HitInfo& hit, const Light& light, double ambient, bool inShadow) const {
    double brightness = ambient;
    if (!inShadow) {
        // The sunlight travels along direction, so the way back to the sun is the opposite.
        Vector toLight = (light.direction() * -1).normalised();
        brightness += std::max(0.0, hit.normal.dot(toLight));
    }
    return _colour * brightness;
}

#pragma once

#include <optional>

#include "geometry/hit_info.hpp"
#include "geometry/ray.hpp"

// Hits closer than this are ignored: a ray that leaves a surface must not hit it again (RFC part 02).
const double minHitDistance = 1e-4;

// Anything a ray can hit. Each kind of shape (sphere, plane...) is a subclass.
class Shape {
public:
    virtual ~Shape() = default;
    // The nearest hit in front of the ray's origin, or nothing.
    virtual std::optional<HitInfo> intersect(const Ray& ray) const = 0;
};

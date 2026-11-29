#pragma once

#include <memory>
#include <optional>

#include "geometry/hit_info.hpp"
#include "geometry/ray.hpp"
#include "geometry/shape.hpp"
#include "material/material.hpp"
#include "math/vector.hpp"

// Three corners. The normal is (b - a) x (c - a): the corner order picks its side.
class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;
    std::shared_ptr<const Material> _material;

    static bool isInsideEdge(const Vector& point, const Vector& from, const Vector& to, const Vector& normal);

public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material);

    std::optional<HitInfo> intersect(const Ray& ray) const override;
};

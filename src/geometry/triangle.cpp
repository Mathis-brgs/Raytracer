#include "geometry/triangle.hpp"

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _material(material) {}

std::optional<HitInfo> Triangle::intersect(const Ray& ray) const {
    Vector normal = (_b - _a).cross(_c - _a).normalised();

    // Where the ray meets the triangle's plane, as in Plane.
    double nDotD = normal.dot(ray.direction());
    if (nDotD == 0.0) {
        return std::nullopt;
    }
    double t = normal.dot(_a - ray.origin()) / nDotD;
    if (t <= 0.0) {
        return std::nullopt;
    }
    Vector point = ray.at(t);

    return HitInfo{t, point, normal, *_material};
}

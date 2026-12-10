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
    if (t <= minHitDistance) {
        return std::nullopt;
    }
    Vector point = ray.at(t);

    if (!isInsideEdge(point, _a, _b, normal) || !isInsideEdge(point, _b, _c, normal) || !isInsideEdge(point, _c, _a, normal)) {
        return std::nullopt;
    }

    return HitInfo{t, point, normal, *_material};
}

// True when the point is on the triangle's side of the edge from -> to.
bool Triangle::isInsideEdge(const Vector& point, const Vector& from, const Vector& to, const Vector& normal) {
    return normal.dot((to - from).cross(point - from)) >= 0.0;
}

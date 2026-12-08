#include "render/trace.hpp"

#include <optional>

#include "geometry/hit_info.hpp"

Colour trace(const Ray& ray, const Scene& scene) {
    return trace(ray, scene, scene.reflections());
}

Colour trace(const Ray& ray, const Scene& scene, int bouncesLeft) {
    std::optional<HitInfo> hit = scene.nearestHit(ray);
    if (!hit) {
        return scene.background(); // no hit: the sky
    }

    // The normal faces the ray, so a triangle is seen from both sides.
    if (hit->normal.dot(ray.direction()) > 0) {
        hit->normal = hit->normal * -1;
    }

    // In shadow when any shape is between the point and the sun.
    Vector toSun = (scene.light().direction() * -1).normalised();
    bool inShadow = scene.nearestHit(Ray(hit->point, toSun)).has_value();
    Colour colour = hit->material.shade(*hit, scene.light(), scene.ambient(), inShadow);

    // A polished surface adds r x what it reflects, while bounces are left.
    double reflectivity = hit->material.reflectivity();
    if (reflectivity > 0 && bouncesLeft > 0) {
        Vector d = ray.direction().normalised();
        Vector reflected = d - 2 * d.dot(hit->normal) * hit->normal;
        colour = colour + trace(Ray(hit->point, reflected), scene, bouncesLeft - 1) * reflectivity;
    }
    return colour;
}

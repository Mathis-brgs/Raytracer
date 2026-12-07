#include "render/trace.hpp"

#include <optional>

#include "geometry/hit_info.hpp"

Colour trace(const Ray& ray, const Scene& scene) {
    std::optional<HitInfo> hit = scene.nearestHit(ray);
    if (!hit) {
        return scene.background(); // no hit: the sky
    }
    return hit->material.shade(*hit, scene.light());
}

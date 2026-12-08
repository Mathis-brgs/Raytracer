#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "geometry/hit_info.hpp"
#include "geometry/ray.hpp"
#include "geometry/shape.hpp"
#include "colour/colour.hpp"
#include "light/light.hpp"

// Everything the camera looks at: the shapes and the light.
class Scene {
private:
    Light _light;
    Colour _background;
    double _ambient;
    int _reflections;
    // unique_ptr: the scene owns its shapes, and deletes them when it goes.
    // A pointer, not a Shape, because each shape is a different subclass.
    std::vector<std::unique_ptr<Shape>> _shapes;

public:
    // The background is the colour of a ray that hits nothing: the sky.
    // ambient: how much of its colour a surface keeps where the sun doesn't reach it.
    // reflections: how many times a ray may bounce off a polished surface.
    Scene(const Light& light, const Colour& background = Colour(0, 0, 0), double ambient = 0.0, int reflections = 0);

    const Light& light() const;
    Colour background() const;
    double ambient() const;
    int reflections() const;

    // Takes the shape over: call it as add(std::make_unique<Sphere>(...)).
    void add(std::unique_ptr<Shape> shape);

    // Of all the shapes the ray hits, the nearest one (smallest t), or nothing.
    std::optional<HitInfo> nearestHit(const Ray& ray) const;
};

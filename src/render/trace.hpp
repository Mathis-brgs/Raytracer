#pragma once

#include "colour/colour.hpp"
#include "geometry/ray.hpp"
#include "scene/scene.hpp"

// The colour a ray sees (RFC part 02): the nearest shape it hits, lit by the sun or in shadow,
// plus what it reflects if polished. The scene's background if it hits nothing.
// The ray may bounce as many times as the scene's reflections.
Colour trace(const Ray& ray, const Scene& scene);

// The same, with bouncesLeft bounces left instead of the scene's reflections.
Colour trace(const Ray& ray, const Scene& scene, int bouncesLeft);

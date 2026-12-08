#pragma once

#include "geometry/ray.hpp"
#include "scene/scene.hpp"
#include "image/image.hpp"
#include "math/vector.hpp"

// An eye and a screen in front of it. The screen is level: its top and bottom edges are horizontal (RFC part 01).
class Camera {
private:
    Vector _eye;
    Vector _screenCentre;
    double _screenWidth;

public:
    Camera(const Vector& eye, const Vector& screenCentre, double screenWidth);

    // The ray from the eye through the centre of pixel (column, row),
    // in an image width x height pixels that covers the whole screen.
    Ray rayThroughPixel(int column, int row, int width, int height) const;

    // An image of width x height pixels, each with the colour its ray sees.
    Image render(const Scene& scene, int width, int height) const;

    // Only a tile of that image: tileWidth x tileHeight pixels, its top left at (x, y).
    Image renderTile(const Scene& scene, int width, int height, int x, int y, int tileWidth, int tileHeight) const;
};

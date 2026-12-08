#include "render/camera.hpp"

#include "render/trace.hpp"

Camera::Camera(const Vector& eye, const Vector& screenCentre, double screenWidth)
    : _eye(eye), _screenCentre(screenCentre), _screenWidth(screenWidth) {}

Ray Camera::rayThroughPixel(int column, int row, int width, int height) const {
    double pixelSize = _screenWidth / width;
    // 2.0, not 2: an int divided by an int drops the decimals (5 / 2 is 2).
    // Image rows go down and world y goes up, so y is turned round.
    double x = (column + 0.5 - width / 2.0) * pixelSize;
    double y = (height / 2.0 - row - 0.5) * pixelSize;

    // The screen's right and up. Looking along +z, they are +x and +y.
    Vector forward = (_screenCentre - _eye).normalised();
    Vector right = Vector(0, 1, 0).cross(forward).normalised();
    Vector up = forward.cross(right);

    Vector pixel = _screenCentre + right * x + up * y;
    return Ray(_eye, pixel - _eye);
}

Image Camera::render(const Scene& scene, int width, int height) const {
    return renderTile(scene, width, height, 0, 0, width, height);
}

// Row by row from the top, left to right: the order the image stores its pixels.
Image Camera::renderTile(const Scene& scene, int width, int height, int x, int y, int tileWidth, int tileHeight) const {
    Image tile(tileWidth, tileHeight);
    for (int row = 0; row < tileHeight; row++) {
        for (int column = 0; column < tileWidth; column++) {
            Ray ray = rayThroughPixel(x + column, y + row, width, height);
            tile.setPixel(column, row, trace(ray, scene));
        }
    }
    return tile;
}

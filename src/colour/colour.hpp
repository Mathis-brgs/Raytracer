#pragma once

class Colour {
private:
    double _r;
    double _g;
    double _b;

public:
    Colour(double r, double g, double b);

    double r() const;
    double g() const;
    double b() const;

    // Channel by channel. Not clamped: only the final pixel is (RFC part 02).
    Colour operator+(const Colour& other) const;
    Colour operator*(double factor) const;
};

#ifndef TRIANGLE_H
#define TRIANGLE_H

struct Point {
    double x;
    double y;
};

class Triangle {
public:
    Point A, B, C;

    double area() const;
    int containsByArea(const Point &p) const;
    int containsByVector(const Point &p) const;
};

void run();

#endif
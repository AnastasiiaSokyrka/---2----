#include <iostream>
#include <cmath>
#include "triangle.h"

using namespace std;

const double EPS = 1e-9;

double dist(const Point &a, const Point &b) {
    return sqrt((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y));
}

double cross(const Point &a, const Point &b, const Point &c) {
    return (b.x - a.x)*(c.y - a.y) - (b.y - a.y)*(c.x - a.x);
}

bool onSeg(const Point &a, const Point &b, const Point &p) {
    if (fabs(cross(a, b, p)) > EPS) return false;

    return p.x >= min(a.x, b.x) - EPS && p.x <= max(a.x, b.x) + EPS &&
           p.y >= min(a.y, b.y) - EPS && p.y <= max(a.y, b.y) + EPS;
}

double Triangle::area() const {
    double cr = cross(A, B, C);
    if (fabs(cr) < EPS) return 0;

    double a = dist(A, B);
    double b = dist(B, C);
    double c = dist(C, A);

    double s = (a + b + c) / 2.0;
    double val = s*(s-a)*(s-b)*(s-c);

    if (val <= 0) return 0;
    return sqrt(val);
}

int checkLine(const Triangle &t, const Point &p) {
    double d1 = dist(t.A, t.B);
    double d2 = dist(t.B, t.C);
    double d3 = dist(t.C, t.A);

    Point s = t.A, e = t.B;
    double mx = d1;

    if (d2 > mx) { s = t.B; e = t.C; mx = d2; }
    if (d3 > mx) { s = t.C; e = t.A; }

    if (onSeg(s, e, p)) return 0;
    return -1;
}

int Triangle::containsByArea(const Point &p) const {
    double S = area();

    if (S < EPS) return checkLine(*this, p);

    Triangle t1{A, B, p};
    Triangle t2{B, C, p};
    Triangle t3{C, A, p};

    double s1 = t1.area();
    double s2 = t2.area();
    double s3 = t3.area();

    if (fabs(S - (s1 + s2 + s3)) < EPS) {
        if (s1 < EPS || s2 < EPS || s3 < EPS)
            return 0;
        return 1;
    }

    return -1;
}

int Triangle::containsByVector(const Point &p) const {
    if (area() < EPS) return checkLine(*this, p);

    double c1 = cross(A, B, p);
    double c2 = cross(B, C, p);
    double c3 = cross(C, A, p);

    if (onSeg(A, B, p) || onSeg(B, C, p) || onSeg(C, A, p))
        return 0;

    bool pos = (c1 > 0 && c2 > 0 && c3 > 0);
    bool neg = (c1 < 0 && c2 < 0 && c3 < 0);

    if (pos || neg) return 1;

    return -1;
}

void run() {
    Triangle t;

    cout << "Enter point A (x y): ";
    cin >> t.A.x >> t.A.y;

    cout << "Enter point B (x y): ";
    cin >> t.B.x >> t.B.y;

    cout << "Enter point C (x y): ";
    cin >> t.C.x >> t.C.y;

    double cr = (t.B.x - t.A.x)*(t.C.y - t.A.y) -
            (t.B.y - t.A.y)*(t.C.x - t.A.x);

    if (fabs(cr) < 1e-12) {
        cout << "Triangle is degenerate\n";
    }

    int n;
    cout << "How many points to check?: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Point p;
        cout << "Point " << i+1 << ": ";
        cin >> p.x >> p.y;

        int a = t.containsByArea(p);
        int v = t.containsByVector(p);

        cout << "Area method: ";
        if (a == 1) cout << "The point is inside\n";
        else if (a == 0) cout << "The point is on the border\n";
        else cout << "The point is outside\n";

        cout << "Vector method: ";
        if (v == 1) cout << "The point is inside\n";
        else if (v == 0) cout << "The point is on the border\n";
        else cout << "The point is outside\n";
    }
}
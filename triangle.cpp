#include "Triangle.h"

using namespace std;

double distance(const Point &p1, const Point &p2) {
    return sqrt((p2.x - p1.x)*(p2.x - p1.x) +
                (p2.y - p1.y)*(p2.y - p1.y));
}

double heronArea(const Triangle &t) {
    double a = distance(t.A, t.B);
    double b = distance(t.B, t.C);
    double c = distance(t.C, t.A);

    double s = (a + b + c) / 2.0;
    double val = s*(s-a)*(s-b)*(s-c);

    if (val < 0) val = 0;
    return sqrt(val);
}

double Triangle::area() const {
    return heronArea(*this);
}

bool onSegment(Point a, Point b, Point p) {
    return min(a.x, b.x) - EPS <= p.x && p.x <= max(a.x, b.x) + EPS &&
           min(a.y, b.y) - EPS <= p.y && p.y <= max(a.y, b.y) + EPS;
}

static int checkDegenerate(const Triangle &t, const Point &p) {
    double cross = (t.B.x - t.A.x)*(t.C.y - t.A.y) -
                   (t.B.y - t.A.y)*(t.C.x - t.A.x);

    if (fabs(cross) < EPS) {
        double crossP = (t.B.x - t.A.x)*(p.y - t.A.y) -
                        (t.B.y - t.A.y)*(p.x - t.A.x);

        if (fabs(crossP) < EPS) return 0;
        return -1;
    }
    return -2;
}

int Triangle::containsByArea(const Point &p) const {
    double S = area();

    double S1 = Triangle{A, B, p}.area();
    double S2 = Triangle{B, C, p}.area();
    double S3 = Triangle{C, A, p}.area();

    if (S < EPS) {
        if (onSegment(A, C, p)) return 0; 
        return -1; 
    }

    if (fabs(S - (S1 + S2 + S3)) < EPS) {
        if (S1 < EPS || S2 < EPS || S3 < EPS)
            return 0;
        return 1;
    }

    return -1;
}

int Triangle::containsByVector(const Point &p) const {
    double c1 = (B.x - A.x)*(p.y - A.y) -
                (B.y - A.y)*(p.x - A.x);

    double c2 = (C.x - B.x)*(p.y - B.y) -
                (C.y - B.y)*(p.x - B.x);

    double c3 = (A.x - C.x)*(p.y - C.y) -
                (A.y - C.y)*(p.x - C.x);

    double cross = (B.x - A.x)*(C.y - A.y) -
                   (B.y - A.y)*(C.x - A.x);

    if (fabs(cross) < EPS) {
        if (onSegment(A, C, p)) return 0;
        return -1;
    }

    if (fabs(c1) < EPS || fabs(c2) < EPS || fabs(c3) < EPS)
        return 0;

    bool allPos = (c1 > 0 && c2 > 0 && c3 > 0);
    bool allNeg = (c1 < 0 && c2 < 0 && c3 < 0);

    if (allPos || allNeg) return 1;

    return -1;
}

void run() {
    Triangle t;

    cout << "triangle check program\n\n";

    cout << "Enter coordinates of point A (x y): ";
    cin >> t.A.x >> t.A.y;

    cout << "Enter coordinates of point B (x y): ";
    cin >> t.B.x >> t.B.y;

    cout << "Enter coordinates of point C (x y): ";
    cin >> t.C.x >> t.C.y;

    if (t.area() < EPS) {
        cout << "\nThe triangle is degenerate \n";
    }

    int n;
    cout << "\nEnter number of points to check: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Point p;

        cout << "\nEnter point " << i + 1 << " (x y): ";
        cin >> p.x >> p.y;

        int resA = t.containsByArea(p);
        int resV = t.containsByVector(p);

        cout << "\nArea method: ";
        if (resA == 1)
            cout << "the point is inside the triangle\n";
        else if (resA == 0)
            cout << "the point lies on the side of the triangle\n";
        else
            cout << "the point is outside the triangle\n";

        cout << "Vector method: ";
        if (resV == 1)
            cout << "the point is inside the triangle\n";
        else if (resV == 0)
            cout << "the point lies on the side of the triangle\n";
        else
            cout << "the point is outside the triangle\n";
    }

    cout << "\nProgram finished.\n";
}
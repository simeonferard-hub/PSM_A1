#include "egeom.h"
#include <math.h>
#include <stddef.h>

#define EGEOM_PI 3.14159265358979323846

EPoint egeom_pt(double x, double y) {
    EPoint p = {x, y};
    return p;
}

EPoint egeom_add(EPoint a, EPoint b) {
    return egeom_pt(a.x + b.x, a.y + b.y);
}

EPoint egeom_sub(EPoint a, EPoint b) {
    return egeom_pt(a.x - b.x, a.y - b.y);
}

EPoint egeom_scale(EPoint a, double s) {
    return egeom_pt(a.x * s, a.y * s);
}

double egeom_dist(EPoint a, EPoint b) {
    EPoint d = egeom_sub(b, a);
    return sqrt(d.x * d.x + d.y * d.y);
}

EPoint egeom_midpoint(EPoint a, EPoint b) {
    return egeom_scale(egeom_add(a, b), 0.5);
}

double egeom_dot(EPoint a, EPoint b) {
    return a.x * b.x + a.y * b.y;
}

double egeom_angle_deg(EPoint a, EPoint vertex, EPoint b) {
    EPoint u = egeom_sub(a, vertex);
    EPoint v = egeom_sub(b, vertex);
    double du = sqrt(egeom_dot(u, u));
    double dv = sqrt(egeom_dot(v, v));
    if (du < 1e-9 || dv < 1e-9) {
        return 0.0;
    }
    double c = egeom_dot(u, v) / (du * dv);
    if (c > 1.0) c = 1.0;
    if (c < -1.0) c = -1.0;
    return acos(c) * (180.0 / EGEOM_PI);
}

bool egeom_circle_intersect(EPoint c1, double r1, EPoint c2, double r2, EPoint *out1, EPoint *out2) {
    if (out1 == NULL || out2 == NULL || r1 <= 0.0 || r2 <= 0.0) {
        return false;
    }
    double d = egeom_dist(c1, c2);
    if (d < 1e-9 || d > r1 + r2 + 1e-9 || d < fabs(r1 - r2) - 1e-9) {
        return false;
    }
    double a = (r1 * r1 - r2 * r2 + d * d) / (2.0 * d);
    double h_sq = r1 * r1 - a * a;
    if (h_sq < 0.0) h_sq = 0.0;
    double h = sqrt(h_sq);
    double xm = c1.x + a * (c2.x - c1.x) / d;
    double ym = c1.y + a * (c2.y - c1.y) / d;
    double rx = -(c2.y - c1.y) * (h / d);
    double ry = (c2.x - c1.x) * (h / d);
    *out1 = egeom_pt(xm + rx, ym + ry);
    *out2 = egeom_pt(xm - rx, ym - ry);
    return true;
}

bool egeom_line_circle_intersect(EPoint a, EPoint b, EPoint c, double r, EPoint *out1, EPoint *out2) {
    if (out1 == NULL || out2 == NULL || r <= 0.0) {
        return false;
    }
    double len = egeom_dist(a, b);
    if (len < 1e-9) {
        return false;
    }
    EPoint u = egeom_scale(egeom_sub(b, a), 1.0 / len);
    EPoint f = egeom_sub(a, c);
    double bh = egeom_dot(f, u);
    double cc = egeom_dot(f, f) - r * r;
    double disc = bh * bh - cc;
    if (disc < 0.0) {
        return false;
    }
    double sq = sqrt(disc);
    *out1 = egeom_add(a, egeom_scale(u, -bh - sq));
    *out2 = egeom_add(a, egeom_scale(u, -bh + sq));
    return true;
}
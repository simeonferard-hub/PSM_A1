#ifndef EGEOM_H
#define EGEOM_H

#include <stdbool.h>

typedef struct {
    double x;
    double y;
} EPoint;

EPoint egeom_pt(double x, double y);
EPoint egeom_add(EPoint a, EPoint b);
EPoint egeom_sub(EPoint a, EPoint b);
EPoint egeom_scale(EPoint a, double s);
double egeom_dist(EPoint a, EPoint b);
EPoint egeom_midpoint(EPoint a, EPoint b);
double egeom_dot(EPoint a, EPoint b);
double egeom_angle_deg(EPoint a, EPoint vertex, EPoint b);
bool egeom_circle_intersect(EPoint c1, double r1, EPoint c2, double r2, EPoint *out1, EPoint *out2);
bool egeom_line_circle_intersect(EPoint a, EPoint b, EPoint c, double r, EPoint *out1, EPoint *out2);

#endif
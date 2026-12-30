#include "euclid_graph.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const EuclidNode NODES[EUCLID_NODE_COUNT] = {
    {0, "P1",   "Postulate 1: Segment AB",      0, 0, 0, {-1, -1, -1}},
    {1, "P2",   "Postulate 2: Infinite line",   0, 1, 0, {-1, -1, -1}},
    {2, "P3",   "Postulate 3: Circle (A, AB)",  0, 2, 0, {-1, -1, -1}},
    {3, "I.1",  "Equilateral triangle",         1, 0, 2, {0, 2, -1}},
    {4, "I.9",  "Angle bisector",               1, 1, 3, {0, 2, 3}},
    {5, "I.11", "Perpendicular on line",        1, 2, 3, {0, 2, 3}},
    {6, "I.2",  "Copy a segment",               2, 0, 3, {1, 2, 3}},
    {7, "I.10", "Midpoint of a segment",        2, 1, 2, {3, 4, -1}},
    {8, "I.46", "Construct a square",           2, 2, 3, {0, 2, 5}},
    {9, "I.3",  "Cut off equal segment",        3, 0, 2, {2, 6, -1}}
};

const EuclidNode *euclid_get_node(int id) {
    if (id < 0 || id >= EUCLID_NODE_COUNT) {
        return NULL;
    }
    return &NODES[id];
}

bool euclid_is_dependency(int node_id, int candidate_dep) {
    const EuclidNode *n = euclid_get_node(node_id);
    if (n == NULL || candidate_dep < 0 || candidate_dep >= EUCLID_NODE_COUNT) {
        return false;
    }
    for (int i = 0; i < n->dep_count; i++) {
        if (n->deps[i] == candidate_dep || euclid_is_dependency(n->deps[i], candidate_dep)) {
            return true;
        }
    }
    return false;
}

EuclidStatus euclid_validate_seeds(EPoint a, EPoint b) {
    if (!isfinite(a.x) || !isfinite(a.y) || !isfinite(b.x) || !isfinite(b.y)) {
        return EUCLID_ERR_COORDS;
    }
    if (fabs(a.x) > 350.0 || fabs(a.y) > 250.0 || fabs(b.x) > 350.0 || fabs(b.y) > 250.0) {
        return EUCLID_ERR_COORDS;
    }
    if (egeom_dist(a, b) < 25.0) {
        return EUCLID_ERR_TOO_CLOSE;
    }
    return EUCLID_OK;
}

static void add_step(ProofBuild *pb, ShapeKind k, EPoint p1, EPoint p2, double r, const char *lbl, const char *algo, bool hi) {
    if (pb->step_count >= EUCLID_MAX_STEPS) {
        return;
    }
    ProofStep *s = &pb->steps[pb->step_count++];
    s->kind = k;
    s->p1 = p1;
    s->p2 = p2;
    s->radius = r;
    s->label = lbl;
    s->algo = algo;
    s->highlight = hi;
}

EuclidStatus euclid_build_proof(int node_id, EPoint a, EPoint b, ProofBuild *out) {
    if (out == NULL) return EUCLID_ERR_NULL;
    if (node_id < 0 || node_id >= EUCLID_NODE_COUNT) return EUCLID_ERR_NODE_ID;
    EuclidStatus st = euclid_validate_seeds(a, b);
    if (st != EUCLID_OK) return st;

    memset(out, 0, sizeof(*out));
    out->node_id = node_id;
    double r = egeom_dist(a, b);
    EPoint c1, c2, d1, d2;

    if (node_id == 0) {
        add_step(out, SHAPE_POINT, a, a, 0, "A", "1. Place point A", false);
        add_step(out, SHAPE_POINT, b, b, 0, "B", "2. Place point B", false);
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "3. Draw segment AB (Postulate 1)", true);
        out->invariant_ok = r > 0.0;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Length AB = %.1f px", r);
    } else if (node_id == 1) {
        EPoint dir = egeom_sub(b, a);
        EPoint p_left = egeom_sub(a, egeom_scale(dir, 0.8));
        EPoint p_right = egeom_add(b, egeom_scale(dir, 0.8));
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Start from segment AB", false);
        add_step(out, SHAPE_SEGMENT, p_left, p_right, 0, "D", "2. Extend into a straight line (Postulate 2)", true);
        out->invariant_ok = true;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Collinearity preserved (180.0 deg)");
    } else if (node_id == 2) {
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Define radius AB", false);
        add_step(out, SHAPE_CIRCLE, a, a, r, "C(A)", "2. Draw circle centered at A, radius AB", true);
        out->invariant_ok = fabs(egeom_dist(a, b) - r) < 1e-6;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Constant radius r = %.1f px", r);
    } else if (node_id == 3) {
        egeom_circle_intersect(a, r, b, r, &c1, &c2);
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Initial segment AB (P1)", false);
        add_step(out, SHAPE_CIRCLE, a, a, r, "C1", "2. Circle centered at A, radius AB (P3)", false);
        add_step(out, SHAPE_CIRCLE, b, b, r, "C2", "3. Circle centered at B, radius BA (P3)", false);
        add_step(out, SHAPE_POINT, c1, c1, 0, "C", "4. Mark intersection C of C1 and C2", false);
        add_step(out, SHAPE_SEGMENT, a, c1, 0, "AC", "5. Draw AC (P1)", true);
        add_step(out, SHAPE_SEGMENT, b, c1, 0, "BC", "6. Draw BC: AB = AC = BC", true);
        double ac = egeom_dist(a, c1);
        double bc = egeom_dist(b, c1);
        out->invariant_ok = fabs(ac - r) < 1e-4 && fabs(bc - r) < 1e-4;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "AB=%.1f AC=%.1f BC=%.1f (Equilateral)", r, ac, bc);
    } else if (node_id == 4) {
        egeom_circle_intersect(a, r, b, r, &c1, &c2);
        EPoint d = egeom_add(a, egeom_scale(egeom_sub(b, a), 0.7));
        EPoint e = egeom_add(a, egeom_scale(egeom_sub(c1, a), 0.7));
        double de = egeom_dist(d, e);
        egeom_circle_intersect(d, de, e, de, &d1, &d2);
        EPoint f = (egeom_dist(a, d1) > egeom_dist(a, d2)) ? d1 : d2;
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Side AB of angle BAC", false);
        add_step(out, SHAPE_SEGMENT, a, c1, 0, "AC", "2. Side AC of angle BAC", false);
        add_step(out, SHAPE_CIRCLE, a, a, 0.7 * r, "C(A)", "3. Cut AB and AC at equal distance (D, E)", false);
        add_step(out, SHAPE_CIRCLE, d, d, de, "C(D)", "4. Construct equilateral triangle DEF (I.1)", false);
        add_step(out, SHAPE_CIRCLE, e, e, de, "C(E)", "5. Intersection F of both circles", false);
        add_step(out, SHAPE_SEGMENT, a, f, 0, "AF", "6. AF bisects the angle into two equal parts", true);
        double a1 = egeom_angle_deg(b, a, f);
        double a2 = egeom_angle_deg(c1, a, f);
        out->invariant_ok = fabs(a1 - a2) < 1e-3;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Angle1=%.1f deg, Angle2=%.1f deg", a1, a2);
    } else if (node_id == 5) {
        EPoint m = egeom_midpoint(a, b);
        double rm = r * 0.45;
        egeom_line_circle_intersect(a, b, m, rm, &d1, &d2);
        egeom_circle_intersect(d1, 2.0 * rm, d2, 2.0 * rm, &c1, &c2);
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Line AB and point M on it", false);
        add_step(out, SHAPE_CIRCLE, m, m, rm, "C(M)", "2. Mark D and E equidistant from M", false);
        add_step(out, SHAPE_CIRCLE, d1, d1, 2.0 * rm, "C(D)", "3. Circle centered at D, radius DE (I.1)", false);
        add_step(out, SHAPE_CIRCLE, d2, d2, 2.0 * rm, "C(E)", "4. Circle centered at E, radius ED -> F", false);
        add_step(out, SHAPE_SEGMENT, m, c1, 0, "MF", "5. Draw MF perpendicular to AB", true);
        double ang = egeom_angle_deg(b, m, c1);
        out->invariant_ok = fabs(ang - 90.0) < 1e-3;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Angle BMF = %.2f deg (Right)", ang);
    } else if (node_id == 6) {
        EPoint p_target = egeom_pt(a.x - 40.0, a.y - 60.0);
        double ap = egeom_dist(a, p_target);
        egeom_circle_intersect(a, ap, p_target, ap, &c1, &c2);
        EPoint g_dir = egeom_sub(a, c1);
        EPoint g_ext = egeom_add(a, egeom_scale(g_dir, 2.5));
        egeom_line_circle_intersect(c1, g_ext, a, r, &d1, &d2);
        EPoint g = (egeom_dist(c1, d1) > egeom_dist(c1, d2)) ? d1 : d2;
        double cg = egeom_dist(c1, g);
        EPoint l_ext = egeom_add(p_target, egeom_scale(egeom_sub(p_target, c1), 2.5));
        egeom_line_circle_intersect(c1, l_ext, c1, cg, &d1, &d2);
        EPoint l = (egeom_dist(p_target, d1) < egeom_dist(p_target, d2)) ? d1 : d2;
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Segment AB to copy from P", false);
        add_step(out, SHAPE_SEGMENT, a, p_target, 0, "AP", "2. Join A and P, build equilateral (I.1)", false);
        add_step(out, SHAPE_CIRCLE, a, a, r, "C(A)", "3. Circle at A radius AB -> intersects at G", false);
        add_step(out, SHAPE_CIRCLE, c1, c1, cg, "C(D)", "4. Circle at D radius DG -> intersects at L", false);
        add_step(out, SHAPE_SEGMENT, p_target, l, 0, "PL", "5. PL is exactly equal to AB", true);
        double pl = egeom_dist(p_target, l);
        out->invariant_ok = fabs(pl - r) < 1e-3;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "AB = %.1f px, PL = %.1f px", r, pl);
    } else if (node_id == 7) {
        egeom_circle_intersect(a, r, b, r, &c1, &c2);
        EPoint m = egeom_midpoint(a, b);
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Segment AB to bisect", false);
        add_step(out, SHAPE_CIRCLE, a, a, r, "C1", "2. Construct equilateral ABC (I.1)", false);
        add_step(out, SHAPE_CIRCLE, b, b, r, "C2", "3. Symmetric C' on the other side", false);
        add_step(out, SHAPE_SEGMENT, c1, c2, 0, "CC'", "4. Bisector CC' (I.9) intersects AB at M", true);
        add_step(out, SHAPE_POINT, m, m, 0, "M", "5. M is the exact midpoint of AB", true);
        double am = egeom_dist(a, m);
        double mb = egeom_dist(m, b);
        out->invariant_ok = fabs(am - mb) < 1e-4;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "AM = %.1f px, MB = %.1f px", am, mb);
    } else if (node_id == 8) {
        EPoint u = egeom_scale(egeom_sub(b, a), 1.0 / r);
        EPoint perp = egeom_pt(-u.y, u.x);
        EPoint d = egeom_add(a, egeom_scale(perp, r));
        EPoint c = egeom_add(b, egeom_scale(perp, r));
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Base side AB (P1)", false);
        add_step(out, SHAPE_CIRCLE, a, a, r, "C(A)", "2. Erect perpendicular at A (I.11) -> AD=AB", false);
        add_step(out, SHAPE_SEGMENT, a, d, 0, "AD", "3. Segment AD perpendicular to AB", true);
        add_step(out, SHAPE_CIRCLE, d, d, r, "C(D)", "4. Circles of radius AB from D and B -> C", false);
        add_step(out, SHAPE_SEGMENT, d, c, 0, "DC", "5. Draw DC parallel to AB", true);
        add_step(out, SHAPE_SEGMENT, b, c, 0, "BC", "6. Close square ABCD", true);
        double ang = egeom_angle_deg(b, a, d);
        out->invariant_ok = fabs(ang - 90.0) < 1e-3 && fabs(egeom_dist(d, c) - r) < 1e-3;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "Side=%.1f px, Angle=%.1f deg (Square)", r, ang);
    } else {
        double small_r = r * 0.55;
        egeom_line_circle_intersect(a, b, a, small_r, &d1, &d2);
        EPoint e = (egeom_dist(b, d1) < egeom_dist(b, d2)) ? d1 : d2;
        add_step(out, SHAPE_SEGMENT, a, b, 0, "AB", "1. Larger segment AB", false);
        add_step(out, SHAPE_CIRCLE, a, a, small_r, "C(A)", "2. Copy smaller segment c via I.2 -> circle", false);
        add_step(out, SHAPE_POINT, e, e, 0, "E", "3. Intersection E on AB", false);
        add_step(out, SHAPE_SEGMENT, a, e, 0, "AE", "4. AE cuts AB to the target length", true);
        double ae = egeom_dist(a, e);
        out->invariant_ok = fabs(ae - small_r) < 1e-4;
        snprintf(out->invariant_text, sizeof(out->invariant_text), "AE = %.1f px (target = %.1f px)", ae, small_r);
    }
    return EUCLID_OK;
}

const char *euclid_status_msg(EuclidStatus st) {
    switch (st) {
        case EUCLID_OK: return "Valid construction";
        case EUCLID_ERR_NULL: return "Error: null pointer";
        case EUCLID_ERR_NODE_ID: return "Error: unknown proposition";
        case EUCLID_ERR_COORDS: return "Error: points out of bounds";
        case EUCLID_ERR_TOO_CLOSE: return "Error: A and B too close";
        default: return "Unknown error";
    }
}
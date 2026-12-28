#include "egeom.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_basic_geom(void) {
    EPoint a = egeom_pt(0.0, 0.0);
    EPoint b = egeom_pt(3.0, 4.0);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 5.0, egeom_dist(a, b));
    EPoint m = egeom_midpoint(a, b);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 1.5, m.x);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 90.0, egeom_angle_deg(egeom_pt(1, 0), a, egeom_pt(0, 1)));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, egeom_angle_deg(a, a, b));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 180.0, egeom_angle_deg(egeom_pt(-1, 0), a, egeom_pt(1, 0)));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, egeom_angle_deg(egeom_pt(1, 0), a, egeom_pt(2, 0)));
}

void test_intersections(void) {
    EPoint p1, p2;
    TEST_ASSERT_FALSE(egeom_circle_intersect(egeom_pt(0, 0), 5, egeom_pt(1, 0), 5, NULL, &p2));
    TEST_ASSERT_FALSE(egeom_circle_intersect(egeom_pt(0, 0), -1, egeom_pt(1, 0), 5, &p1, &p2));
    TEST_ASSERT_FALSE(egeom_circle_intersect(egeom_pt(0, 0), 2, egeom_pt(10, 0), 2, &p1, &p2));
    TEST_ASSERT_TRUE(egeom_circle_intersect(egeom_pt(0, 0), 5, egeom_pt(6, 0), 5, &p1, &p2));
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, 3.0, p1.x);
    TEST_ASSERT_TRUE(egeom_circle_intersect(egeom_pt(0, 0), 5, egeom_pt(10, 0), 5, &p1, &p2));

    TEST_ASSERT_FALSE(egeom_line_circle_intersect(egeom_pt(0, 0), egeom_pt(1, 0), egeom_pt(0, 0), 2, NULL, &p2));
    TEST_ASSERT_FALSE(egeom_line_circle_intersect(egeom_pt(0, 0), egeom_pt(0, 0), egeom_pt(0, 0), 2, &p1, &p2));
    TEST_ASSERT_FALSE(egeom_line_circle_intersect(egeom_pt(0, 10), egeom_pt(5, 10), egeom_pt(0, 0), 2, &p1, &p2));
    TEST_ASSERT_TRUE(egeom_line_circle_intersect(egeom_pt(-5, 0), egeom_pt(5, 0), egeom_pt(0, 0), 3, &p1, &p2));
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, -3.0, p1.x);
    TEST_ASSERT_DOUBLE_WITHIN(1e-6, 3.0, p2.x);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_basic_geom);
    RUN_TEST(test_intersections);
    return UNITY_END();
}
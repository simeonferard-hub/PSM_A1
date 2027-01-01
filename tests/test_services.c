#include "euclid_graph.h"
#include "unity.h"
#include <math.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

void test_graph_and_validation(void) {
    TEST_ASSERT_NULL(euclid_get_node(-1));
    TEST_ASSERT_NULL(euclid_get_node(EUCLID_NODE_COUNT));
    TEST_ASSERT_NOT_NULL(euclid_get_node(0));
    TEST_ASSERT_TRUE(euclid_is_dependency(9, 0));
    TEST_ASSERT_FALSE(euclid_is_dependency(0, 9));
    TEST_ASSERT_FALSE(euclid_is_dependency(-1, 0));

    TEST_ASSERT_EQUAL(EUCLID_ERR_COORDS, euclid_validate_seeds(egeom_pt(NAN, 0), egeom_pt(50, 0)));
    TEST_ASSERT_EQUAL(EUCLID_ERR_COORDS, euclid_validate_seeds(egeom_pt(500, 0), egeom_pt(50, 0)));
    TEST_ASSERT_EQUAL(EUCLID_ERR_TOO_CLOSE, euclid_validate_seeds(egeom_pt(0, 0), egeom_pt(5, 0)));
    TEST_ASSERT_EQUAL(EUCLID_OK, euclid_validate_seeds(egeom_pt(-60, 0), egeom_pt(60, 0)));

    ProofBuild pb;
    TEST_ASSERT_EQUAL(EUCLID_ERR_NULL, euclid_build_proof(0, egeom_pt(-50, 0), egeom_pt(50, 0), NULL));
    TEST_ASSERT_EQUAL(EUCLID_ERR_NODE_ID, euclid_build_proof(99, egeom_pt(-50, 0), egeom_pt(50, 0), &pb));
    TEST_ASSERT_EQUAL(EUCLID_ERR_TOO_CLOSE, euclid_build_proof(0, egeom_pt(0, 0), egeom_pt(1, 0), &pb));

    for (int st = EUCLID_OK; st <= EUCLID_ERR_TOO_CLOSE + 1; st++) {
        TEST_ASSERT_TRUE(strlen(euclid_status_msg((EuclidStatus)st)) > 0);
    }
}

void test_all_ten_proofs(void) {
    ProofBuild pb;
    EPoint a = egeom_pt(-70.0, 15.0);
    EPoint b = egeom_pt(70.0, 25.0);
    for (int i = 0; i < EUCLID_NODE_COUNT; i++) {
        TEST_ASSERT_EQUAL(EUCLID_OK, euclid_build_proof(i, a, b, &pb));
        TEST_ASSERT_TRUE(pb.step_count >= 2);
        TEST_ASSERT_TRUE(pb.invariant_ok);
    }
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_graph_and_validation);
    RUN_TEST(test_all_ten_proofs);
    return UNITY_END();
}
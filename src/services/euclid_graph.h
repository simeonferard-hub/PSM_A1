#ifndef EUCLID_GRAPH_H
#define EUCLID_GRAPH_H

#include "egeom.h"
#include <stdbool.h>
#include <stddef.h>

#define EUCLID_NODE_COUNT 10
#define EUCLID_MAX_DEPS 3
#define EUCLID_MAX_STEPS 8

typedef enum {
    EUCLID_OK = 0,
    EUCLID_ERR_NULL,
    EUCLID_ERR_NODE_ID,
    EUCLID_ERR_COORDS,
    EUCLID_ERR_TOO_CLOSE
} EuclidStatus;

typedef enum {
    SHAPE_POINT = 0,
    SHAPE_SEGMENT,
    SHAPE_CIRCLE
} ShapeKind;

typedef struct {
    int id;
    const char *code;
    const char *title;
    int depth;
    int col;
    int dep_count;
    int deps[EUCLID_MAX_DEPS];
} EuclidNode;

typedef struct {
    ShapeKind kind;
    EPoint p1;
    EPoint p2;
    double radius;
    const char *label;
    const char *algo;
    bool highlight;
} ProofStep;

typedef struct {
    int node_id;
    size_t step_count;
    ProofStep steps[EUCLID_MAX_STEPS];
    bool invariant_ok;
    char invariant_text[96];
} ProofBuild;

const EuclidNode *euclid_get_node(int id);
bool euclid_is_dependency(int node_id, int candidate_dep);
EuclidStatus euclid_validate_seeds(EPoint a, EPoint b);
EuclidStatus euclid_build_proof(int node_id, EPoint a, EPoint b, ProofBuild *out);
const char *euclid_status_msg(EuclidStatus st);

#endif
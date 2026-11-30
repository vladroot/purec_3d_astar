#ifndef PATHNODE_H
#define PATHNODE_H

#include "Vector3.h"
#include <stdbool.h>

typedef struct PathNode PathNode;
typedef struct PathNodeVT PathNodeVT;

struct PathNodeVT
{
    float (*EstimateFullPathLength)(const PathNode *);
    bool (*Equals)(const PathNode *pn, const PathNode *otherpn);
};

struct PathNode
{
    // our position with the array
    Vector3 position;
    // Previous node
    PathNode *cameFrom;
    const PathNodeVT *vt;
    // Length from the start (G)
    float pathLengthFromStart;
    // Approximated distance to the end (H)
    float heuristicEstimatePathLength;
};

#define CreatePathNode() malloc(sizeof(PathNode))

PathNode *new_PathNode(const Vector3);
void delete_PathNode(PathNode *);

// Approximated full path length (F)
static float PathNode_EstimateFullPathLength(const PathNode *);
static bool PathNode_Equals(const PathNode *pn, const PathNode *otherpn);

#endif
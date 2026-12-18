#ifndef PATHNODE_H
#define PATHNODE_H

#include "Vector3.h"
#include <stdbool.h>

typedef struct PathNode PathNode;
typedef struct PathNodeVT PathNodeVT;

struct PathNodeVT
{
    double (*EstimateFullPathLength)(const PathNode *);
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
    double pathLengthFromStart;
    // Approximated distance to the end (H)
    double heuristicEstimatePathLength;
};

#define CreatePathNode() malloc(sizeof(PathNode))

PathNode *new_PathNode(const Vector3);
void delete_PathNode(PathNode *);

// Approximated full path length (F)
static double PathNode_EstimateFullPathLength(const PathNode *);
static bool PathNode_Equals(const PathNode *pn, const PathNode *otherpn);

#endif
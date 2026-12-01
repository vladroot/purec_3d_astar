#include "PathNode.h"
#include <stdlib.h>
#include <stdio.h>

static const PathNodeVT __pathnode_vtable =
    {.EstimateFullPathLength = PathNode_EstimateFullPathLength, .Equals = PathNode_Equals};

PathNode *new_PathNode(const Vector3 v)
{
    PathNode *node = CreatePathNode();
    node->vt = &__pathnode_vtable;
    node->position = v;
    node->cameFrom = NULL;
    node->pathLengthFromStart = 0;
    node->heuristicEstimatePathLength = 0;

    return node;
}

void delete_PathNode(PathNode *node)
{
    if (node == NULL)
        return;

    free(node);
    node = NULL;
}

// Approximated full path length (F)
static double PathNode_EstimateFullPathLength(const PathNode *node)
{
    return node->heuristicEstimatePathLength + node->pathLengthFromStart;
}

static bool PathNode_Equals(const PathNode *pn, const PathNode *otherpn)
{
    if (pn == NULL || otherpn == NULL)
        return false;
    return pn->position.x == otherpn->position.x && pn->position.y == otherpn->position.y && pn->position.z == otherpn->position.z;
}
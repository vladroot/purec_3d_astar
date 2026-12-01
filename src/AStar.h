#ifndef ASTAR_H
#define ASTAR_H

#include "Vector3.h"
#include "PathNode.h"
#include "PathNodeList.h"

Vector3 *FindPath(short *map, long *outputSize, const Vector3 *size, const Vector3 *start, const Vector3 *goal);
static double Distance(const Vector3 *start, const Vector3 *end);
static long GetHeuristicPathLength(const Vector3 *start, const Vector3 *goal);
static PathNode *GetBestNode(PathNodeList *pathNodeList);
static Vector3 *GetPathForNode(PathNode *pathNode, long *outputSize);
static void FillNeighbours(PathNodeList *list, short *hashmap, const Vector3 *size, const PathNode *pathNode, const Vector3 *goal);

#endif
#ifndef ASTAR_H
#define ASTAR_H

#include "Vector3.h"
#include "Vector3List.h"
#include "PathNode.h"
#include "PathNodeList.h"
#include "HashmapV3.h"

Vector3List *FindPath(HashmapV3 *hashmap, const Vector3 *border, const Vector3 *start, const Vector3 *goal);
static double Distance(const Vector3 *start, const Vector3 *end);
static long GetHeuristicPathLength(const Vector3 *start, const Vector3 *goal);
static PathNode *GetBestNode(PathNodeList *pathNodeList);
static Vector3List *GetPathForNode(PathNode *pathNode);
static void FillNeighbours(PathNodeList *list, PathNodeLink *link, HashmapV3 *hashmap, const Vector3 *border, const PathNode *pathNode, const Vector3 *goal);
static PathNodeLink *CreateNextPathNodeLink(PathNodeLink *link, const PathNode *node);
static void FreePathNodes(PathNodeLink *link);

#endif
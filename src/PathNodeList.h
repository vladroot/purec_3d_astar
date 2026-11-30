#ifndef PATHNODE_LIST_H
#define PATHNODE_LIST_H

#include "PathNode.h"
#include <stdbool.h>

typedef struct PathNodeList PathNodeList;
typedef struct PathNodeItem PathNodeItem;
typedef struct PathNodeListVT PathNodeListVT;
typedef struct PathNodeLink PathNodeLink;

struct PathNodeListVT
{
    bool (*Add)(PathNodeList *, const PathNode *);
    bool (*Remove)(PathNodeList *, PathNode *);
    void (*Clear)(PathNodeList *);
};

struct PathNodeItem
{
    PathNode *pathNode;
    PathNodeItem *next;
};

struct PathNodeList
{
    PathNodeItem *head;
    long size;
    const PathNodeListVT *vt;
};

struct PathNodeLink
{
    PathNodeLink *next;
    PathNode *pathNode;
};

PathNodeList *new_PathNodeList(PathNode *);
void delete_PathNodeList(PathNodeList *);

static bool PathNodeList_Add(PathNodeList *, const PathNode *);
static bool PathNodeList_Remove(PathNodeList *, PathNode *);
static void PathNodeList_Clear(PathNodeList *);

#endif
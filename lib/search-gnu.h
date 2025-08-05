#pragma once

#ifdef __APPLE__
#define _SEARCH_PRIVATE
#include <search.h>
#include <stdlib.h>
static void
tdestroy_recurse (node_t *root, void (*free_node)(void *nodep))
{
  if (root->llink != NULL)
    tdestroy_recurse (root->llink, free_node);
  if (root->rlink != NULL)
    tdestroy_recurse (root->rlink, free_node);
  (*free_node) ((void *) root->key);
  /* Free the node itself.  */
  free (root);
}
static void
tdestroy (void *vroot, void (*free_node)(void *nodep))
{
  node_t *root = (node_t *) vroot;

  // CHECK_TREE (root);

  if (root != NULL)
    tdestroy_recurse (root, free_node);
}
#endif

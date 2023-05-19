#ifndef RBTREE_H
#define RBTREE_H

#include <stdlib/limits.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rbnode {
	struct rbnode *parent;
	struct rbnode *lchild, *rchild;
	unsigned long data : (WORD_BITS - 1);
	unsigned color : 1;
} rbnode_t;

void rbtree_insert(rbnode_t *tree, rbnode_t *node,
		   int (*compare_less)(rbnode_t *lhs, rbnode_t *rhs));

void rbtree_delete(rbnode_t *tree, rbnode_t *node);

rbnode_t *rbtree_find(const rbnode_t *tree, unsigned long data,
		      int (*compare)(rbnode_t *lhs, unsigned long data));

rbnode_t *rbtree_left_most(const rbnode_t *tree);

rbnode_t *rbnode_next(const rbnode_t *tree, const rbnode_t *node);

void rbtree_head_init(rbnode_t *head);

#ifdef RBTREE_TEST_TOOL

int tree_check(rbnode_t *tree, int *depth, int *nodes);
#endif

#ifdef __cplusplus
}
#endif

#endif

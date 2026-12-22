/*
 * Name:        svtree.h
 * Description: Trees interface.
 * Author:      cosh.cage#hotmail.com
 * File ID:     0809171737V1221261919L00645
 * License:     LGPLv3
 * Copyright (C) 2017-2026 John Cage
 *
 * This file is part of StoneValley.
 *
 * StoneValley is free software: you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later version.
 *
 * StoneValley is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License along with StoneValley.
 * If not, see <https://www.gnu.org/licenses/>.
 *
 */

#ifndef _SVTREE_H_
#define _SVTREE_H_

#include "svstring.h"

/* The following two macros are used to direct nodes for TNODE_BY structures in binary trees. */
#define LEFT  0
#define RIGHT 1

/* An enumeration for red black tree nodes. */
typedef enum en_RBTColor {
	RED,
	BLACK
} RBTColor; /* RED and BLACK shall not be identical. */

/* Types for binary trees. */
typedef NODE_D     TNODE_BY;   /* Node for binary trees. */
typedef P_NODE_D   P_TNODE_BY; /* Pointer of binary tree nodes. */
typedef P_NODE_D   BYTREE;     /* Binary tree. */
typedef P_NODE_D * P_BYTREE;   /* Pointer to a binary tree. */

/* It says a binary tree node is actually identical to a double pointer node. */
#define ENT_TNODE_BY ENT_DOUBLE

/* Align a NODE_D structure onto the head of BSTNODE structure,
 * then put the rest of node's information such as parameter and parent pointer after the NODE_D structure,
 * so that we are able to traverse a binary tree and cope with a BSTNODE structure at the same time.
 */
typedef struct st_BSTNODE { /* Binary node with additional information to from a binary search tree node. */
	TNODE_BY knot;  /* A knot contains left and right children and the data pointer. */
	size_t   param; /* Parameter for a Treap node. Color for a red black tree node. Balance factor for an AVL tree node. */
} BSTNODE, * P_BSTNODE, * BST, ** P_BST;

/* Binary search tree node with parent pointer for red black tree. */
typedef struct st_RBTNODE { /* Put a BSTNODE on top of this structure, so that we can treat this node as a regular binary tree node. */
	BSTNODE /* Space */ bstn;   /* Binary search tree block. */
	struct st_RBTNODE * parent; /* A pointer to parent node. */
} RBTNODE, * P_RBTNODE, * RBT, ** P_RBT;

#define P2P_TNODE_BY(pnode) ((P_TNODE_BY) (pnode)) /* Cast a pointer to P_TNODE_BY. */
#define P2P_BSTNODE(pnode)  ((P_BSTNODE)  (pnode)) /* Cast a pointer to P_BSTNODE. */
#define P2P_RBTNODE(pnode)  ((P_RBTNODE)  (pnode)) /* Cast a pointer to P_RBTNODE. */

/* Types for generic tree nodes. */
typedef struct st_TNODE_G {
	ARRAY_Z children; /* An array for children pointers. */
	PUCHAR  pdata;    /* Data pointer of a node. */
} TNODE_G, * P_TNODE_G, * GTREE, ** P_GTREE;

/* Binary heap tree uses a fixed array. */
typedef struct st_HEAP_A {
	ARRAY_Z hdarr; /* Heap data array. */
	size_t  irear; /* Index of the last element. */
} HEAP_A, * P_HEAP_A;

/* Types for doubly linked binary heap tree nodes. */
typedef struct st_TNODE_HD {
	TNODE_BY knot; /* A knot is actually a binary tree node. */
	struct st_TNODE_HD * parent; /* Parent to the current node. */
	size_t degree; /* Number of nodes in the following sub tree. */
	size_t height; /* Height of the current heap tree node. */
} TNODE_HD, * P_TNODE_HD;

/* Types for binary heap trees that use double pointer nodes. */
typedef P_TNODE_HD   HEAP_D;   /* Binary heap tree. */
typedef P_TNODE_HD * P_HEAP_D; /* Pointer to a binary heap tree. */

#define P2P_TNODE_HD(ptr) ((P_TNODE_HD) (ptr)) /* Cast a pointer to P_TNODE_HD. */

/* Types for in-memory B-plus trees. */
typedef struct st_BPTNODE {
	struct st_BPTNODE * parent; /* A pointer to parent node. */
	struct st_BPTNODE * pnext;  /* A pointer to the next node. */
	struct st_BPTNODE * phead;  /* A pointer to left most child node. */
	size_t /* Stuffs */ keynum; /* Number of keys being used in array. */
	ARRAY_Z /* Space */ keyarr; /* Array of keys and children pointers. */
	/* Each element in the above array is of type BPT_KEY which is described bellow. */
} BPTNODE, * P_BPTNODE, * BPT, ** P_BPT;

/* Key and child pointer for element in the array of a B-plus tree node. */
typedef struct _st_BPT_KEY {
	PUCHAR    pkey;   /* Key pointer. */
	P_BPTNODE pchild; /* Child pointer. */
} BPT_KEY, * P_BPT_KEY;

/* An enumeration for tree traversal methods. */
typedef enum en_TvsMtd {
	ETM_PREORDER        = 001, /* Pre-order. */
	ETM_INORDER         = 002, /* In-order. */
	ETM_POSTORDER       = 004, /* Post-order. */
	/* ETM_DEPTHFIRST = ETM_PREORDER + ETM_INORDER + ETM_POSTORDER, */
	ETM_LEVELORDER      = 010, /* Breadth first. */
	/* ETM_BREADTHFIRST = ETM_LEVELORDER */
	/* WARNING: Do NOT embed any form of binary tree traversal inside a Morris traversal.
	 * The reason why we cannot do this is that a Morris traversal would interrupt a tree structure during working.
	 * A Morris traversal can only be done as an ACID transaction/procedure in a whole to a binary tree.
	 */
	ETM_PREORDER_MORRIS = 021,
	ETM_INORDER_MORRIS  = 022
} TvsMtd;

/* Binary tree traversal callback function type definition. This type is used by set facilities. */
typedef int (* CBF_TRAVERSE_BYTREE) (P_TNODE_BY pnode, CBF_TRAVERSE cbftvs, size_t param);

/* This structure describes a symbol of a Huffman coding tree. */
typedef struct st_HFM_SYMBOL {
	size_t sgnb; /* Significant bits in the symbol name. */
	UCHART name; /* Symbol name. */
	UCHART bits; /* Number of bits in a symbol. */
} HFM_SYMBOL, * P_HFM_SYMBOL;

/* Types for array implemented tries. */
typedef P_ARRAY_Z TRIE_A, * P_TRIE_A;

/* Functions for binary trees. */
int             treTraverseBYPre       (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
int             treTraverseBYIn        (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
int             treTraverseBYPost      (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
int             treTraverseBYLevel     (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
int             treTraverseBYArray     (char            order[3], P_TNODE_BY   pnode,  CBF_TRAVERSE cbftvs1, CBF_TRAVERSE cbftvs2, CBF_TRAVERSE cbftvs3, size_t      param);
int             treMorrisTraverseBYPre (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
int             treMorrisTraverseBYIn  (P_TNODE_BY      pnode,    CBF_TRAVERSE cbftvs, size_t       param);
void            treInitBY_O            (P_BYTREE        ptreb);
void            treFreeBY              (P_BYTREE        ptreb);
P_BYTREE        treCreateBY            (void);
void            treDeleteBY_O          (P_BYTREE        ptreb);
P_TNODE_BY      treInsertLeftBY        (P_TNODE_BY      pnode,    const void * pitem,  size_t       size);
P_TNODE_BY      treInsertRightBY       (P_TNODE_BY      pnode,    const void * pitem,  size_t       size);
void            treRemoveLeftBY        (P_TNODE_BY      pnode);
void            treRemoveRightBY       (P_TNODE_BY      pnode);
size_t          treArityBY             (P_TNODE_BY      pnode);
size_t          treHeightBY            (P_TNODE_BY      pnode);
P_TNODE_BY      treGetParentNodeBY     (P_TNODE_BY      proot,    P_TNODE_BY   pchild);
P_TNODE_BY      treSearchDataBY        (P_TNODE_BY      pnode,    const void * pitem,  CBF_COMPARE  cbfmch,  TvsMtd       tm);
bool            treDescendantBY        (P_TNODE_BY      proot,    P_TNODE_BY   pnode);
P_TNODE_BY      treMergeNodesBY        (P_TNODE_BY      proot,    const void * pitem,  size_t       size,    P_TNODE_BY   pleft,   P_TNODE_BY   pright);
P_TNODE_BY      treSwapNodesBY         (P_TNODE_BY      proot1,   P_TNODE_BY   pnode1, P_TNODE_BY   proot2,  P_TNODE_BY   pnode2);
P_TNODE_BY      treCopyBY              (P_TNODE_BY      proot,    size_t       size);
/* Functions for generic trees. */
int             treTraverseGLevel      (P_TNODE_G       pnode,    CBF_TRAVERSE cbftvs, size_t       param);
size_t          treArityG              (P_TNODE_G       pnode);
size_t          treHeightG             (P_TNODE_G       pnode);
void *          treInitTNodeG          (P_TNODE_G       pnode,    const void * pitem,  size_t       size);
void            treFreeTNodeG          (P_TNODE_G       pnode);
P_TNODE_G       treCreateTNodeG        (const void *    pitem,    size_t       size);
void            treDeleteTNodeG        (P_TNODE_G       pnode);
void            treInitG_O             (P_GTREE         ptreg);
void            treFreeG               (P_GTREE         ptreg);
P_GTREE         treCreateG             (void);
void            treDeleteG             (P_GTREE         ptreg);
P_TNODE_G       treInsertG             (P_TNODE_G       pnode,    const void * pitem,  size_t       size);
P_TNODE_G       treRemoveSubtreeG      (P_TNODE_G       parent,   P_TNODE_G    pchild, bool         bclear);
P_TNODE_G       treGetParentNodeG      (P_TNODE_G       proot,    P_TNODE_G    pchild);
P_TNODE_G       treSearchDataG         (P_TNODE_G       proot,    const void * pitem,  CBF_COMPARE  cbfmch);
P_TNODE_G       treSwapNodesG          (P_TNODE_G       proot1,   P_TNODE_G    pnode1, P_TNODE_G    proot2,  P_TNODE_G    pnode2);
P_TNODE_G       treCopyG               (P_TNODE_G       proot,    size_t       size);
P_TNODE_BY      treG2BYConvert         (P_TNODE_G       pnode,    size_t       size);
/* Functions for heap trees. */
void            treInitHeapA           (P_HEAP_A        pheap,    size_t       num,    size_t       size);
void            treFreeHeapA           (P_HEAP_A        pheap);
P_HEAP_A        treCreateHeapA         (size_t          num,      size_t       size);
void            treDeleteHeapA         (P_HEAP_A        pheap);
bool            treIsEmptyHeapA_O      (P_HEAP_A        pheap);
bool            treIsFullHeapA_O       (P_HEAP_A        pheap);
void            treMakeEmptyHeapA_O    (P_HEAP_A        pheap);
bool            treInsertHeapA         (P_HEAP_A        pheap,    const void * pitem,  void *       ptemp,   size_t       size,    CBF_COMPARE  cbfcmp,  bool        bmax);
bool            treRemoveHeapA         (void *          pitem,    void *       ptemp,  size_t       size,    P_HEAP_A     pheap,   CBF_COMPARE  cbfcmp,  bool        bmax);
bool            trePeepHeapA           (void *          pitem,    size_t       size,   P_HEAP_A     pheap);
void *          treInitNodeHeapD       (P_TNODE_HD      pnode,    const void * pval,   size_t       size,    P_TNODE_HD   parent,  size_t       degree,  size_t      height);
void            treFreeNodeHeapD_O     (P_TNODE_HD      pnode);
P_TNODE_HD      treCreateNodeHeapD     (const void *    pval,     size_t       size,   P_TNODE_HD   parent,  size_t       degree,  size_t       height);
void            treDeleteNodeHeapD_O   (P_TNODE_HD      pnode);
void            treInitHeapD_O         (P_HEAP_D        pheap);
void            treFreeHeapD           (P_HEAP_D        pheap);
P_HEAP_D        treCreateHeapD         (void);
void            treDeleteHeapD_O       (P_HEAP_D        pheap);
bool            treIsEmptyHeapD_O      (P_HEAP_D        pheap);
bool            treIsFullHeapD_O       (P_TNODE_HD      pnode);
P_TNODE_HD      treInsertHeapD         (P_HEAP_D        pheap,    const void * pitem,  size_t       size,    CBF_COMPARE  cbfcmp,  bool         bmax);
bool            treRemoveHeapD         (void *          pitem,    size_t       size,   P_HEAP_D     pheap,   CBF_COMPARE  cbfcmp,  bool         bmax);
bool            trePeepHeapD           (void *          pitem,    size_t       size,   P_HEAP_D     pheap);
/* Functions for binary search trees(BSTs). */
void *          treInitBSTNode         (P_BSTNODE       pnode,    const void * pitem,  size_t       size,    size_t       param);
void            treFreeBSTNode_O       (P_BSTNODE       pnode);
P_BSTNODE       treCreateBSTNode       (const void *    pitem,    size_t       size,   size_t       param);
void            treDeleteBSTNode_O     (P_BSTNODE       pnode);
void            treInitBST_O           (P_BST           pbst);
void            treFreeBST             (P_BST           pbst);
P_BST           treCreateBST           (void);
void            treDeleteBST_O         (P_BST           pbst);
P_BSTNODE       treCopyBST             (P_BSTNODE       proot,   size_t       size);
P_BSTNODE       treBSTFindData_R       (P_BSTNODE       proot,   const void * pitem,   CBF_COMPARE  cbfcmp);
P_BSTNODE       treBSTFindData_N       (P_BSTNODE       proot,   const void * pitem,   CBF_COMPARE  cbfcmp);
P_BSTNODE       treBSTInsertAA         (P_BSTNODE       pnode,   const void * pitem,   size_t       size,    CBF_COMPARE  cbfcmp);
P_BSTNODE       treBSTRemoveAA         (P_BSTNODE       pnode,   const void * pitem,   size_t       size,    CBF_COMPARE  cbfcmp);
P_BSTNODE       treBSTInsertAVL        (P_BSTNODE       pnode,   const void * pitem,   size_t       size,    CBF_COMPARE  cbfcmp);
P_BSTNODE       treBSTRemoveAVL        (P_BSTNODE       pnode,   const void * pitem,   size_t       size,    CBF_COMPARE  cbfcmp);
/* Functions for red black trees. */
void *          treInitRBTNode         (P_RBTNODE       pnode,   const void * pitem,   size_t       size,    RBTColor     color,   P_RBTNODE    parent);
void            treFreeRBTNode_O       (P_RBTNODE       pnode);
P_RBTNODE       treCreateRBTNode       (const void *    pitem,   size_t       size,    RBTColor     color,   P_RBTNODE    parent);
void            treDeleteRBTNode_O     (P_RBTNODE       pnode);
void            treInitRBT_O           (P_RBT           prbt);
void            treFreeRBT             (P_RBT           prbt);
P_RBT           treCreateRBT           (void);
void            treDeleteRBT_O         (P_RBT           prbt);
P_RBTNODE       treCopyRBT             (P_RBTNODE       proot,   size_t       size);
void            treInsertRBT           (P_RBT           prbt,    const void * pitem,   size_t       size,    CBF_COMPARE  cbfcmp);
void            treRemoveRBT           (P_RBT           prbt,    const void * pitem,   CBF_COMPARE  cbfcmp);
/* Functions for B-plus trees. */
void *          treInitBPTNode_O       (P_BPTNODE       pnode,   const size_t degree,  P_BPTNODE    parent,  P_BPTNODE    pnext);
void            treFreeBPTNode_O       (P_BPTNODE       pnode);
P_BPTNODE       treCreateBPTNode       (const size_t    degree,  P_BPTNODE    parent,  P_BPTNODE    pnext);
void            treDeleteBPTNode_O     (P_BPTNODE       pnode);
void            treInitBPT_O           (P_BPT           pbpt);
void            treFreeBPT             (P_BPT           pbpt);
P_BPT           treCreateBPT           (void);
void            treDeleteBPT_O         (P_BPT           pbpt);
int             treTraverseKeyBPT      (P_BPT           pbpt,    CBF_TRAVERSE cbftvs, size_t        param);
void *          treSearchDataBPT       (P_BPT           pbpt,    const void * pkey,   CBF_COMPARE   cbfcmp);
bool            treInsertBPT           (P_BPT           pbpt,    const size_t degree, const void *  pkey,    CBF_COMPARE  cbfcmp);
bool            treBulkLoadBPT         (P_BPT           pbpt,    const size_t degree, PUCHAR        pkeys[], size_t       num);
bool            treRemoveBPT           (P_BPT           pbpt,    const size_t degree, const void *  pkey,    CBF_COMPARE  cbfcmp);
/* Functions for tries. */
void            treInitTrieA_O         (P_TRIE_A        ptrie);
void            treFreeTrieA_O         (P_TRIE_A        ptrie,   size_t       size);
P_TRIE_A        treCreateTrieA         (void);
void            treDeleteTrieA_O       (P_TRIE_A        ptrie,   size_t       size);
size_t *        treSearchTrieA         (P_TRIE_A        ptrie,   const void * pstr,   size_t        num,     size_t       size,    CBF_COMPARE  cbfcmp);
bool            treInsertTrieA         (P_TRIE_A        ptrie,   const void * pstr,   size_t        num,     size_t       size,    size_t       vapdx,   CBF_COMPARE cbfcmp);
bool            treRemoveTrieA         (P_TRIE_A        ptrie,   const void * pstr,   size_t        num,     size_t       size,    CBF_COMPARE  cbfcmp);
/* Functions for Huffman coding trees. */
P_ARRAY_Z       treCreateHuffmanTable  (const char *    str,     size_t       num);
P_BITSTREAM     treHuffmanEncode       (P_ARRAY_Z       ptable,  const char * str,    size_t        num);
P_ARRAY_Z       treHuffmanDecode       (P_ARRAY_Z       ptable,  P_BITSTREAM  pbstm);

/* Macros for inline functions to accelerate execution speed. */
/* Functions in svbytree.c. */
#define treInitBY_M(ptreb_M) do { \
	(*(ptreb_M)) = NULL; \
} while (0)
#define treDeleteBY_M(ptreb_M) do { \
	treFreeBY(ptreb_M); \
	free(ptreb_M); \
} while (0)
/* Functions in svgtree.c. */
#define treInitG_M(ptreg_M) do { \
	*(ptreg_M) = NULL; \
} while (0)
/* Functions in svhtree.c. */
#define treIsEmptyHeapA_M(pheap_M) (0 == (pheap_M)->irear)
#define treIsFullHeapA_M(pheap_M) ((pheap_M)->irear == (pheap_M)->hdarr.num)
#define treMakeEmptyHeapA_M(pheap_M) do { \
	(pheap_M)->irear = 0; \
} while (0)
#define treFreeNodeHeapD_M(pnode_M) do { \
	free((pnode_M)->knot.pdata); \
	(pnode_M)->knot.pdata = NULL; \
} while(0)
#define treDeleteNodeHeapD_M(pnode_M) do { \
	treFreeNodeHeapD_M(pnode_M); \
	free(pnode_M); \
} while (0)
#define treInitHeapD_M(pheap_M) do { \
	*(pheap_M) = NULL; \
} while (0)
#define treDeleteHeapD_M(pheap_M) do { \
	treFreeHeapD(pheap_M); \
	free(pheap_M); \
} while (0)
#define treIsEmptyHeapD_M(pheap_M) (NULL != *(pheap_M) ? true : false)
#define treIsFullHeapD_M(pnode_M) ((2 << (pnode_M)->height) - 1U == (pnode_M)->degree ? true : false)
/* Functions in svstree.c. */
#define treFreeBSTNode_M(pnode_M) do { \
	strFreeNodeD(&(pnode_M)->knot); \
} while (0)
#define treDeleteBSTNode_M(pnode_M) do { \
	treFreeBSTNode_M(pnode_M); \
	free(pnode_M); \
} while (0)
#define treInitBST_M(pbst_M) do { \
	*(pbst_M) = NULL; \
} while (0)
#define treDeleteBST_M(pbst_M) do { \
	treFreeBST(pbst_M); \
	free(pbst_M); \
} while (0)
/* Macros for red black trees. */
#define treFreeRBTNode_M(pnode_M) do { \
	treFreeBSTNode(&(pnode_M)->bstn); \
} while (0)
#define treDeleteRBTNode_M(pnode_M) do { \
	treFreeRBTNode_M(pnode_M); \
	free(pnode_M); \
} while (0)
#define treInitRBT_M(prbt_M) do { \
	*(prbt_M) = NULL; \
} while (0)
#define treDeleteRBT_M(prbt_M) do { \
	treFreeRBT(prbt_M); \
	free(prbt_M); \
} while (0)
/* Macros for B-plus trees. */
#define treInitBPTNode_M(pnode_M, degree_M, parent_M, pnext_M) ( \
	(pnode_M)->parent = (parent_M), \
	(pnode_M)->pnext  = (pnext_M), \
	(pnode_M)->phead  = NULL, \
	(pnode_M)->keynum = (degree_M), \
	strInitArrayZ(&(pnode_M)->keyarr, (degree_M), sizeof(BPT_KEY)) \
)
#define treFreeBPTNode_M(pnode_M) do { \
	if (0 != strLevelArrayZ(&(pnode_M)->keyarr)) \
		strFreeArrayZ(&(pnode_M)->keyarr); \
} while (0)
#define treDeleteBPTNode_M(pnode_M) do { \
	treFreeBPTNode_M(pnode_M); \
	free(pnode_M); \
} while (0)
#define treInitBPT_M(pbpt_M) do { \
	*(pbpt_M) = NULL; \
} while (0)
#define treDeleteBPT_M(pbpt_M) do { \
	treFreeBPT(pbpt_M); \
	free(pbpt_M); \
} while (0)
/* Macros for tries. */
#define treInitTrieA_M(ptrie_M) do { \
	*(ptrie_M) = NULL; \
} while (0)
#define treFreeTrieA_M(ptrie_M, size_M) do { \
	extern void _treFreeTrieNode(P_TRIE_A ptrie, size_t size); \
	_treFreeTrieNode(ptrie_M, size_M); \
	*(ptrie_M) = NULL; \
} while(0)
#define treDeleteTrieA_M(ptrie_M, size_M) do { \
	extern void _treFreeTrieNode(P_TRIE_A ptrie, size_t size); \
	_treFreeTrieNode(ptrie_M, size_M); \
	free(ptrie_M); \
} while (0)

/* Library optimal switch. */
#if   SV_OPTIMIZATION == SV_OPT_MINISIZE
	#include <stdlib.h> /* Use function free. */
	/* Functions in svbtree.c. */
	#define treInitBY            treInitBY_M
	#define treDeleteBY          treDeleteBY_O
	/* Functions in svgtree.c. */
	#define treInitG             treInitG_M
	/* Functions in svhtree.c. */
	#define treIsEmptyHeapA      treIsEmptyHeapA_M
	#define treIsFullHeapA       treIsFullHeapA_M
	#define treMakeEmptyHeapA    treMakeEmptyHeapA_M
	#define treFreeNodeHeapD     treFreeNodeHeapD_O
	#define treDeleteNodeHeapD   treDeleteNodeHeapD_O
	#define treInitHeapD         treInitHeapD_M
	#define treDeleteHeapD       treDeleteHeapD_O
	#define treIsEmptyHeapD      treIsEmptyHeapD_M
	#define treIsFullHeapD       treIsFullHeapD_M
	/* Functions in svstree.c. */
	#define treBSTFindData_X     treBSTFindData_R
	#define treFreeBSTNode       treFreeBSTNode_O
	#define treDeleteBSTNode     treDeleteBSTNode_O
	#define treInitBST           treInitBST_M
	#define treDeleteBST         treDeleteBST_M
	/* Macros for red black trees. */
	#define treFreeRBTNode       treFreeRBTNode_M
	#define treDeleteRBTNode     treDeleteRBTNode_O
	#define treInitRBT           treInitRBT_M
	#define treDeleteRBT         treDeleteRBT_M
	/* Macros for B-plus trees. */
	#define treInitBPTNode       treInitBPTNode_O
	#define treFreeBPTNode       treFreeBPTNode_O
	#define treDeleteBPTNode     treDeleteBPTNode_O
	#define treInitBPT           treInitBPT_M
	#define treDeleteBPT         treDeleteBPT_O
	/* Macros for tries. */
	#define treInitTrieA         treInitTrieA_M
	#define treFreeTrieA         treFreeTrieA_O
	#define treDeleteTrieA       treDeleteTrieA_O
#elif SV_OPTIMIZATION == SV_OPT_MAXSPEED
	#include <stdlib.h> /* Use function free. */
	/* Functions in svbtree.c. */
	#define treInitBY            treInitBY_M
	#define treDeleteBY          treDeleteBY_M
	/* Functions in svgtree.c. */
	#define treInitG             treInitG_M
	/* Functions in svhtree.c. */
	#define treIsEmptyHeapA      treIsEmptyHeapA_M
	#define treIsFullHeapA       treIsFullHeapA_M
	#define treMakeEmptyHeapA    treMakeEmptyHeapA_M
	#define treFreeNodeHeapD     treFreeNodeHeapD_M
	#define treDeleteNodeHeapD   treDeleteNodeHeapD_M
	#define treInitHeapD         treInitHeapD_M
	#define treDeleteHeapD       treDeleteHeapD_M
	#define treIsEmptyHeapD      treIsEmptyHeapD_M
	#define treIsFullHeapD       treIsFullHeapD_M
	/* Functions in svstree.c. */
	#define treBSTFindData_X     treBSTFindData_N
	#define treFreeBSTNode       treFreeBSTNode_M
	#define treDeleteBSTNode     treDeleteBSTNode_M
	#define treInitBST           treInitBST_M
	#define treDeleteBST         treDeleteBST_M
	/* Macros for red black trees. */
	#define treFreeRBTNode       treFreeRBTNode_M
	#define treDeleteRBTNode     treDeleteRBTNode_M
	#define treInitRBT           treInitRBT_M
	#define treDeleteRBT         treDeleteRBT_M
	/* Macros for B-plus trees. */
	#define treInitBPTNode       treInitBPTNode_M
	#define treFreeBPTNode       treFreeBPTNode_M
	#define treDeleteBPTNode     treDeleteBPTNode_M
	#define treInitBPT           treInitBPT_M
	#define treDeleteBPT         treDeleteBPT_M
	/* Macros for tries. */
	#define treInitTrieA         treInitTrieA_M
	#define treFreeTrieA         treFreeTrieA_M
	#define treDeleteTrieA       treDeleteTrieA_M
#elif SV_OPTIMIZATION == SV_OPT_FULLOPTM
	/* Functions in svbtree.c. */
	#define treInitBY            treInitBY_M
	#define treDeleteBY          treDeleteBY_O
	/* Functions in svgtree.c. */
	#define treInitG             treInitG_M
	/* Functions in svhtree.c. */
	#define treIsEmptyHeapA      treIsEmptyHeapA_M
	#define treIsFullHeapA       treIsFullHeapA_M
	#define treMakeEmptyHeapA    treMakeEmptyHeapA_M
	#define treFreeNodeHeapD     treFreeNodeHeapD_O
	#define treDeleteNodeHeapD   treDeleteNodeHeapD_O
	#define treInitHeapD         treInitHeapD_M
	#define treDeleteHeapD       treDeleteHeapD_O
	#define treIsEmptyHeapD      treIsEmptyHeapD_M
	#define treIsFullHeapD       treIsFullHeapD_M
	/* Functions in svstree.c. */
	#define treBSTFindData_X     treBSTFindData_N
	#define treFreeBSTNode       treFreeBSTNode_O
	#define treDeleteBSTNode     treDeleteBSTNode_O
	#define treInitBST           treInitBST_M
	#define treDeleteBST         treDeleteBST_O
	/* Macros for red black trees. */
	#define treFreeRBTNode       treFreeRBTNode_M
	#define treDeleteRBTNode     treDeleteRBTNode_M
	#define treInitRBT           treInitRBT_M
	#define treDeleteRBT         treDeleteRBT_M
	/* Macros for B-plus trees. */
	#define treInitBPTNode       treInitBPTNode_O
	#define treFreeBPTNode       treFreeBPTNode_M
	#define treDeleteBPTNode     treDeleteBPTNode_O
	#define treInitBPT           treInitBPT_M
	#define treDeleteBPT         treDeleteBPT_M
	/* Macros for tries. */
	#define treInitTrieA         treInitTrieA_M
	#define treFreeTrieA         treFreeTrieA_M
	#define treDeleteTrieA       treDeleteTrieA_O
#else /* Optimization has been disabled. */
	/* Functions in svbtree.c. */
	#define treInitBY            treInitBY_O
	#define treDeleteBY          treDeleteBY_O
	/* Functions in svgtree.c. */
	#define treInitG             treInitG_O
	/* Functions in svhtree.c. */
	#define treIsEmptyHeapA      treIsEmptyHeapA_O
	#define treIsFullHeapA       treIsFullHeapA_O
	#define treMakeEmptyHeapA    treMakeEmptyHeapA_O
	#define treFreeNodeHeapD     treFreeNodeHeapD_O
	#define treDeleteNodeHeapD   treDeleteNodeHeapD_O
	#define treInitHeapD         treInitHeapD_O
	#define treDeleteHeapD       treDeleteHeapD_O
	#define treIsEmptyHeapD      treIsEmptyHeapD_O
	#define treIsFullHeapD       treIsFullHeapD_O
	/* Functions in svstree.c. */
	#define treBSTFindData_X     treBSTFindData_R
	#define treFreeBSTNode       treFreeBSTNode_O
	#define treDeleteBSTNode     treDeleteBSTNode_O
	#define treInitBST           treInitBST_O
	#define treDeleteBST         treDeleteBST_O
	/* Macros for red black trees. */
	#define treFreeRBTNode       treFreeRBTNode_O
	#define treDeleteRBTNode     treDeleteRBTNode_O
	#define treInitRBT           treInitRBT_O
	#define treDeleteRBT         treDeleteRBT_O
	/* Macros for B-plus trees. */
	#define treInitBPTNode       treInitBPTNode_O
	#define treFreeBPTNode       treFreeBPTNode_O
	#define treDeleteBPTNode     treDeleteBPTNode_O
	#define treInitBPT           treInitBPT_O
	#define treDeleteBPT         treDeleteBPT_O
	/* Macros for tries. */
	#define treInitTrieA         treInitTrieA_O
	#define treFreeTrieA         treFreeTrieA_O
	#define treDeleteTrieA       treDeleteTrieA_O
#endif

#endif

/* Some guidance listed below as a reference to illustrate tree memory diagrams.
 * __________________________________________
 * # A valid AA binary search tree will be...
 *  _P_BST__    2
 * |*_______|  / \
 *  |         1   3
 *  +_BSTNODE________________________
 *  |_TNODE_B_________________ size_t|
 *  |_knot____________________|______|
 *  |ppnode[0]|ppnode[1]|pdata| param|
 *  |*________|*________|*____|_____2|
 *   |         |         | _int______
 *   |         |         +|0x00000002|
 *   |         +_BSTNODE________________________
 *   |         |_TNODE_B_________________ size_t|
 *   |         |_knot____________________|______|
 *   |         |ppnode[0]|ppnode[1]|pdata| param|
 *   |         |_____NULL|_____NULL|*____|_____1|
 *   |                   _int______ |
 *   |                  |0x00000003|+
 *   +_BSTNODE________________________
 *   |_TNODE_B_________________ size_t|
 *   |_knot____________________|______|
 *   |ppnode[0]|ppnode[1]|pdata| param|
 *   |_____NULL|_____NULL|*____|_____1|
 *             _int______ |
 *            |0x00000001|+
 * __________________________________________________________________________________________________________________________
 * # A trie which is formed after inserting "cat", "cd" and "c", and an appendix to (const char *)"lynx" tailed string "cat".
 *  _P_TRIE_
 * |*_______|
 *  |
 *  +_ARRAY_Z_
 *  |num|pdata|
 *  |__1|*____|
 *       |
 *       +_size_ _name_____________ _value_
 *       |size  |              data|    'c'|
 *       |TRIE_A|         next_trie|      *--+_ARRAY_Z_
 *       |size_t| reference_counter|      3| |num|pdata|
 *       |size_t|          appendix|       | |__2|*____|
 *       |UCHART|______________flag|___TRUE|      |
 *               _value_ _name_____________ _size_+
 *              |'a'    |data              |  size|
 *   _ARRAY_Z_+--*      |next_trie         |TRIE_A|
 *  |num|pdata| |1      |reference_counter |size_t|
 *  |__1|*____| |       |appendix          |size_t|
 *       |      |false__|flag______________|UCHART|
 *       |      |'d'    |data              |  size|
 *       |      |NULL   |next_trie         |TRIE_A|
 *       |      |1      |reference_counter |size_t|
 *       |      |       |appendix          |size_t|
 *       |      |TRUE___|flag______________|UCHART|
 *       +_size_ _name_____________ _value_
 *       |size  |              data|    't'|
 *       |TRIE_A|         next_trie|   NULL|
 *       |size_t| reference_counter|      1|
 *       |size_t|          appendix|      *--+_char[5]_
 *       |UCHART|______________flag|___TRUE| |_"lynx"__|
 *
 * Because it uses reference counters, this trie implementation allows users to insert a same string repeatedly.
 * _____________________________________________________________________________________________________________
 * # A 3 degree B-plus tree in memory.
 *  _P_BPT_  # To understand this diagram,
 * |*______| # consider that you are playing a game,
 *  |        # that each structure is a room and each '*' is a door.
 *  +>+>+>--+_BPTNODE__________________________
 *  | | |   |value |name             |type     |
 *  | | |   |NULL__|parent___________|P_BPTNODE|
 *  | | |   |NULL__|pnext____________|P_BPTNODE|
 *  | | | +<-*_____|phead____________|P_BPTNODE|:(Internal node)
 *  | | | V |______|keyarr___________|ARRAY_Z__| +>+_BPT_KEY____________ ____________________
 *  | | | | |  type|             name|    value| | |PUCHAR____|P_BPTNODE|PUCHAR____|P_BPTNODE|
 *  | | | | |size_t|______________num|________2| | |pkey______|pchild___|pkey______|pchild___|
 *  | | | | |PUCHAR|____________pdata|________*->+ |0x0000FFF8|*________|0x0000FFF0|*________|
 *  | | | |                                         ^          |_______  |          |
 *  | | | +>+_BPTNODE__________________________     |                  | Fly to data|
 *  | | ^   |value |name             |type     |    Fly to data array. | array.     |
 *  | | +<---*_____|parent___________|P_BPTNODE|                       |__   _______|
 *  | | +<---*_____|pnext____________|P_BPTNODE|:(List head)              | |
 *  | | V   |NULL__|phead____________|P_BPTNODE|:(Leaf node)              | |
 *  | | |   |______|keyarr___________|ARRAY_Z__| +>+_BPT_KEY____________  | |
 *  | | |   |  type|             name|    value| | |PUCHAR____|P_BPTNODE| | |
 *  | | |   |size_t|______________num|________1| | |pkey______|pchild___| | |
 *  | | |   |PUCHAR|____________pdata|________*->+ |0x0000FFF4|NULL_____| | |
 *  | | |                                           |                     | |
 *  | | |                                           Fly to data array.    | |
 *  | | |  _______________________________________________________________| |
 *  | | | V                                                                 |
 *  | | +>+>+_BPTNODE__________________________                             |
 *  | ^     |value |name             |type     |                            |
 *  | +<-----*_____|parent___________|P_BPTNODE|                            |
 *  | +<-----*_____|pnext____________|P_BPTNODE|                            |
 *  | V     |NULL__|phead____________|P_BPTNODE|:(Leaf node)                |
 *  | |     |______|keyarr___________|ARRAY_Z__| +>+_BPT_KEY____________    |
 *  | |     |  type|             name|    value| | |PUCHAR____|P_BPTNODE|   |
 *  | |     |size_t|______________num|________1| | |pkey______|pchild___|   |
 *  | |     |PUCHAR|____________pdata|________*->+ |0x0000FFF8|NULL_____|   |
 *  | |                                             |                       |
 *  | |                                             Fly to data array.      |
 *  | |    _________________________________________________________________|
 *  | |   V
 *  | +>--+>+_BPTNODE__________________________
 *  ^       |value |name             |type     |
 *  +<-------*_____|parent___________|P_BPTNODE|
 *          |NULL__|pnext____________|P_BPTNODE|:(List tail)
 *          |NULL__|phead____________|P_BPTNODE|:(Leaf node)
 *          |______|keyarr___________|ARRAY_Z__| +>+_BPT_KEY____________
 *          |  type|             name|    value| | |PUCHAR____|P_BPTNODE|
 *          |size_t|______________num|________1| | |pkey______|pchild___|
 *          |PUCHAR|____________pdata|________*->+ |0x0000FFF0|NULL_____|
 * The   ___________________________________________|
 * Data /                                           Fly to data array to index.
 * Array____________________________________  Note that this B-plus tree implementation actually stores pointers as keys rather than values of keys.
 * |Address|0x0000FFF0|0x0000FFF4|0x0000FFF8| Therefore, data values must be stored in another place in main memory, typically, an array.
 * |Data___|_________3|_________1|_________2| Furthermore, data alteration without noticing the B-plus tree can cause this tree fails to index.
 *
 * This is the equivalent B-plus tree to the aforementioned one.
 * You can see that a B-plus tree stores item pointers rather than items.
 * Pointers are repeated in both internal nodes and leaves, it is the feature of B-plus trees.
 *      ___
 *     |2|3|
 *   _/  |  \_
 *  |1|>|2|>|3|>(NULL)
 * Leaves nodes are sorted linked list to link items from the smallest one to the biggest one.
 */


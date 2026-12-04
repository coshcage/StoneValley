/*
 * Name:        svstree.c
 * Description: Search trees.
 * Author:      cosh.cage#hotmail.com
 * File ID:     0809171737I1202261615L01474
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

#include <stdlib.h> /* Use function malloc, free. */
#include <string.h> /* Use function memcpy, memmove. */
#include "svtree.h"

/* A macro describes children nodes pointers of a BST node. */
#define pbstchild(pnode) *(P_BSTNODE *)&(pnode)->knot.ppnode

/* A macro to the node parameter which represented the level of an AA-tree node
 * or the balance factor of an AVL-tree node is defined below
 * of use _NODE_PARAM(pnode, act_type) to set value;
 * Use _NODE_PARAM(pnode, const act_type) to get value or triggering a compiling error
 * of l-value specifies constant object while users are attempting to set value.
 */
#define _NODE_PARAM(pnode, act_type) (*(act_type *)&(pnode)->param)

/* File level function declarations here. */
int _treCBFFreeNodeBST(void * pitem, size_t param);

/* Function name: treInitBSTNode
 * Description:   Initialize a node of binary search tree.
 * Parameters:
 *      pnode Pointer to the node you want to initialize.
 *      pitem Pointer to an element.
 *       size Size of the element.
 *      param Additional information of the current node.
 * Return value:  knot.pdata pointer of a BSTNODE structure.
 *                If function could not initialize a node, it would return NULL.
 * Caution:       Address of pnode Must Be Allocated first.
 */
void * treInitBSTNode(P_BSTNODE pnode, const void * pitem, size_t size, size_t param)
{
	if (NULL == strInitNodeD(&pnode->knot, pitem, size))
		return NULL;
	pnode->param = param;
	return pnode->knot.pdata;
}

/* Function name: treFreeBSTNode_O
 * Description:   Retract a node which is allocated by function treInitBSTNode.
 * Parameter:
 *     pnode Pointer to the node you want to release.
 * Return value:  N/A.
 * Caution:       Address of pnode Must Be Allocated first.
 * Tip:           A macro version of this function named treFreeBSTNode_M is available.
 */
void treFreeBSTNode_O(P_BSTNODE pnode)
{
	strFreeNodeD(&pnode->knot);
}

/* Function name: treCreateBSTNode
 * Description:   Dynamically allocate a node of a binary search tree.
 * Parameters:
 *      pitem Pointer to an element.
 *       size Size of the element.
 *      param Additional information of the current node.
 * Return value:  Pointer to a new allocated node.
 *                If function could not create a node, it would return NULL.
 */
P_BSTNODE treCreateBSTNode(const void * pitem, size_t size, size_t param)
{
	REGISTER P_BSTNODE pnew = P2P_BSTNODE(malloc(sizeof(BSTNODE)));
	if (NULL != pnew)
	{
		if (NULL == treInitBSTNode(pnew, pitem, size, param))
		{
			free(pnew);
			pnew = NULL;
		}
	}
	return pnew;
}

/* Function name: treDeleteBSTNode_O
 * Description:   Retract a node which is allocated by function treCreateBSTNode.
 * Parameter:
 *     pnode Pointer to the node you want to release.
 * Return value:  N/A.
 * Caution:       Address of pnode Must Be Allocated first.
 * Tip:           A macro version of this function named treDeleteBSTNode_M is available.
 */
void treDeleteBSTNode_O(P_BSTNODE pnode)
{
	treFreeBSTNode(pnode);
	free(pnode);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCBFFreeNodeBST
 * Description:   This function is used to free nodes in a binary search tree.
 * Parameters:
 *      pitem Pointer to each node in the tree.
 *      param N/A.
 * Return value:  CBF_CONTINUE only.
 */
int _treCBFFreeNodeBST(void * pitem, size_t param)
{
	treDeleteBSTNode(P2P_BSTNODE(pitem));
	DISUSE(param);
	return CBF_CONTINUE;
}

/* Function name: treInitBST_O
 * Description:   Initialize a binary search tree.
 * Parameter:
 *      pbst Pointer to the binary search tree you want to initialize.
 * Return value:  N/A.
 * Caution:       Address of pbst Must Be Allocated first.
 * Tip:           A macro version of this function named treInitBST_M is available.
 */
void treInitBST_O(P_BST pbst)
{
	*pbst = NULL;
}

/* Function name: treFreeBST
 * Description:   Retract a binary search tree which is allocated by function treInitBST_O.
 * Parameter:
 *      pbst Pointer to the binary search tree you want to release.
 * Return value:  N/A.
 * Caution:       Address of pbst Must Be Allocated first.
 */
void treFreeBST(P_BST pbst)
{	/* A post-order traversal is needed here.
	 * Because we have to free nodes from crown to root.
	 */
	treTraverseBYPost(P2P_TNODE_BY(*pbst), _treCBFFreeNodeBST, 0);
	*pbst = NULL;
}

/* Function name: treCreateBST
 * Description:   Dynamically allocate a binary search tree.
 * Parameter:     N/A.
 * Return value:  Pointer to the new allocated tree.
 *                If function could not create a pointer, it would return NULL.
 */
P_BST treCreateBST(void)
{
	REGISTER P_BST pbst = (P_BST) malloc(sizeof(BST));
	if (NULL != pbst)
		treInitBST(pbst);
	return pbst;
}

/* Function name: treDeleteBST_O
 * Description:   Retract a binary search tree which is allocated by function treCreateBST.
 * Parameter:
 *      pbst Pointer to the tree you want to release.
 * Return value:  N/A.
 * Caution:       Address of pbst Must Be Allocated first.
 * Tip:           A macro version of this function named treDeleteBST_M is available.
 */
void treDeleteBST_O(P_BST pbst)
{
	treFreeBST(pbst);
	free(pbst);
}

/* Function name: treCopyBST
 * Description:   Copy a binary search tree recursively.
 * Parameters:
 *      proot Pointer to the root node of the original BST.
 *       size Size of each element in the original BST.
 * Return value:  Pointer to the new root node.
 * Caution:       Address of proot Must Be Allocated first.
 */
P_BSTNODE treCopyBST(P_BSTNODE proot, size_t size)
{
	REGISTER P_BSTNODE pp;
	if (NULL == proot)
		return NULL;
	if (NULL != (pp = treCreateBSTNode(proot->knot.pdata, size, proot->param)))
	{
		pp->knot.ppnode[LEFT]  = P2P_TNODE_BY(treCopyBST(P2P_BSTNODE(proot->knot.ppnode[LEFT]),  size));
		pp->knot.ppnode[RIGHT] = P2P_TNODE_BY(treCopyBST(P2P_BSTNODE(proot->knot.ppnode[RIGHT]), size));
	}
	return pp;
}

/* Function name: treBSTFindData_R
 * Description:   Find data in a binary search tree recursively.
 * Parameters:
 *      proot Pointer to the root node.
 *      pitem Pointer to an element that contains the data you want to search.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the node that contains the data.
 *                NULL indicates function cannot find the data that pitem pointed.
 * Caution:       Address of proot Must Be Allocated first.
 * Tip:           Turn tail recursive optimization of your compiler on to accelerate the execution speed of this function.
 *                Otherwize, choose function treBSTFindData_N for a better performance.
 */
P_BSTNODE treBSTFindData_R(P_BSTNODE proot, const void * pitem, CBF_COMPARE cbfcmp)
{
	REGISTER int r;
	if (NULL == proot)
		return NULL;
	if (CBF_CMP_EQUAL == (r = cbfcmp(pitem, proot->knot.pdata)))
		return proot;
	return treBSTFindData_R(pbstchild(proot)[r > 0], pitem, cbfcmp);
}

/* Function name: treBSTFindData_N
 * Description:   Find data in a binary search tree using a loop.
 * Parameters:
 *      proot Pointer to the root node.
 *      pitem Pointer to an element that contains the data you want to search.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the node that contains the data.
 *                NULL indicates function cannot find the data that pitem pointed.
 * Caution:       Address of proot Must Be Allocated first.
 * Tip:           This function always performs faster than treBSTFindData_R unless your compiler optimized treBSTFindData_R.
 */
P_BSTNODE treBSTFindData_N(P_BSTNODE proot, const void * pitem, CBF_COMPARE cbfcmp)
{
	REGISTER P_BSTNODE pnode = proot;
	REGISTER int r;
	while (NULL != pnode)
	{
		if (CBF_CMP_EQUAL == (r = cbfcmp(pitem, pnode->knot.pdata)))
			return pnode;
		pnode = pbstchild(pnode)[r > 0];
	}
	return NULL;
}

/* AA-tree implementation is achieved in the following section. */

/* Function declarations for AA-trees. */
P_BSTNODE _treBSTSkewAA  (P_BSTNODE pnode);
P_BSTNODE _treBSTSplitAA (P_BSTNODE pnode);

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTSkewAA
 * Description:   Skew a node in an AA-tree.
 * Parameter:
 *     pnode Pointer to the node that you want to skew.
 * Return value:  Pointer to the replaced node after skewing.
 */
P_BSTNODE _treBSTSkewAA(P_BSTNODE pnode)
{
	if (NULL != pnode && (NULL != pbstchild(pnode)[LEFT] && _NODE_PARAM(pbstchild(pnode)[LEFT], const size_t) == _NODE_PARAM(pnode, const size_t)))
	{	/* Rotate right. */
		REGISTER P_BSTNODE ptemp = pnode;
		pnode = pbstchild(pnode)[LEFT];
		pbstchild(ptemp)[LEFT]  = pbstchild(pnode)[RIGHT];
		pbstchild(pnode)[RIGHT] = ptemp;
	}
	return pnode;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTSplitAA
 * Description:   Split a node in an AA-tree.
 * Parameter:
 *     pnode Pointer to the node that you want to split on.
 * Return value:  Pointer to the replaced node after splitting.
 */
P_BSTNODE _treBSTSplitAA(P_BSTNODE pnode)
{
	if
	(
		NULL != pnode &&
		(
			NULL != pbstchild(pnode)[RIGHT] &&
			NULL != (pbstchild(pnode)[RIGHT])->knot.ppnode[RIGHT] &&
			_NODE_PARAM(P2P_BSTNODE((pbstchild(pnode)[RIGHT])->knot.ppnode[RIGHT]), const size_t) == _NODE_PARAM(pnode, const size_t)
		)
	)
	{	/* Rotate left. */
		REGISTER P_BSTNODE ptemp = pnode;
		pnode = pbstchild(pnode)[RIGHT];
		pbstchild(ptemp)[RIGHT] = pbstchild(pnode)[LEFT];
		pbstchild(pnode)[LEFT]  = ptemp;
		++_NODE_PARAM(pnode, size_t);
	}
	return pnode;
}

/* Function name: treBSTInsertAA
 * Description:   Insert data into an AA-tree.
 * Parameters:
 *      pnode Pointer to the root node of an AA-tree.
 *      pitem Pointer to an element that contains the data you want to insert.
 *       size Size of the element.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the new root node of an AA-tree.
 * Caution:       Function would not insert pitem successfully, if it met an allocation error.
 * Usage:         P_BST pbst = treCreateBST(); // Create a new AA-binary-search tree.
 *                P_BSTNODE pnode = treBSTInsertAA(*pbst, &a, sizeof(a), cbfcmp);
 *                if (NULL != pnode) *pbst = pnode; // Assign new root for tree.
 *                else treDeleteBST(pbst); // Destroy AA-tree in case of an allocation failure.
 */
P_BSTNODE treBSTInsertAA(P_BSTNODE pnode, const void * pitem, size_t size, CBF_COMPARE cbfcmp)
{
	if (NULL == pnode)
		pnode = treCreateBSTNode(pitem, size, 1);
	else
	{
		REGISTER int r = cbfcmp(pitem, pnode->knot.pdata);
		if (r < 0)
			pbstchild(pnode)[LEFT]  = treBSTInsertAA(pbstchild(pnode)[LEFT],  pitem, size, cbfcmp);
		else if (r > 0)
			pbstchild(pnode)[RIGHT] = treBSTInsertAA(pbstchild(pnode)[RIGHT], pitem, size, cbfcmp);
		pnode = _treBSTSkewAA(pnode);
		pnode = _treBSTSplitAA(pnode);
	}
	return pnode;
}

/* Function name: treBSTRemoveAA
 * Description:   Remove data from an AA-tree.
 * Parameters:
 *      pnode Pointer to the root node of an AA-tree.
 *      pitem Pointer to an element that contains the data you want to remove.
 *       size Size of the element.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the new root node of an AA-tree.
 * Usage:         P_BST pbst = treCreateBST(); // Create a new AA-binary-search tree.
 *                P_BSTNODE pnode = treBSTInsertAA(*pbst, &a, sizeof(a), cbfcmp); // Insertion.
 *                if (NULL != pnode) *pbst = pnode; // Assign new root for tree.
 *                *pbst = treBSTRemoveAA(*pbst, &a, sizeof(a), cbfcmp); // Removal.
 *                treDeleteBST(pbst); // Destroy AA-tree.
 */
P_BSTNODE treBSTRemoveAA(P_BSTNODE pnode, const void * pitem, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER P_BSTNODE plast = NULL, pdelete = NULL;
	if (NULL != pnode)
	{
		plast = pnode;
		if (cbfcmp(pitem, pnode->knot.pdata) < 0)
			pbstchild(pnode)[LEFT]  = treBSTRemoveAA(pbstchild(pnode)[LEFT],  pitem, size, cbfcmp);
		else
		{
			pdelete = pnode;
			pbstchild(pnode)[RIGHT] = treBSTRemoveAA(pbstchild(pnode)[RIGHT], pitem, size, cbfcmp);
		}
		/* If pnode is a leaf node, remove it directly. */
		if (pnode == plast)
		{
			if (NULL != pdelete && CBF_CMP_EQUAL == cbfcmp(pitem, pdelete->knot.pdata))
			{
				REGISTER P_BSTNODE temp = pbstchild(pnode)[RIGHT];
				memcpy(pdelete->knot.pdata, pnode->knot.pdata, size);
				pdelete = NULL;
				if (NULL != temp && NULL != pbstchild(pnode)[LEFT])
				{	/* Search down to the bottom. */
					while (NULL != pbstchild(temp)[LEFT])
						temp = pbstchild(temp)[LEFT];
					pbstchild(temp)[LEFT] = pbstchild(pnode)[LEFT];
					pnode = pbstchild(pnode)[RIGHT];
				}
				else
					pnode = NULL != pbstchild(pnode)[LEFT] ? pbstchild(pnode)[LEFT] : pbstchild(pnode)[RIGHT];
				treDeleteBSTNode(plast);
			}
		}
		else /* pnode is not a leaf. */
		{
			if ((NULL != pbstchild(pnode)[LEFT]  ? _NODE_PARAM(pbstchild(pnode)[LEFT],  const size_t) : 0) < _NODE_PARAM(pnode, const size_t) - 1 ||
				(NULL != pbstchild(pnode)[RIGHT] ? _NODE_PARAM(pbstchild(pnode)[RIGHT], const size_t) : 0) < _NODE_PARAM(pnode, const size_t) - 1)
			{
				if (NULL != pbstchild(pnode)[RIGHT] && _NODE_PARAM(pbstchild(pnode)[RIGHT], const size_t) > --_NODE_PARAM(pnode, size_t))
					_NODE_PARAM(pbstchild(pnode)[RIGHT], size_t) = _NODE_PARAM(pnode, const size_t);
				pnode = _treBSTSkewAA(pnode);
				pbstchild(pnode)[RIGHT] = _treBSTSkewAA(pbstchild(pnode)[RIGHT]);
				if (NULL != pbstchild(pnode)[RIGHT])
					(pbstchild(pnode)[RIGHT])->knot.ppnode[RIGHT] = P2P_TNODE_BY(_treBSTSkewAA(P2P_BSTNODE((pbstchild(pnode)[RIGHT])->knot.ppnode[RIGHT])));
				pnode = _treBSTSplitAA(pnode);
				pbstchild(pnode)[RIGHT] = _treBSTSplitAA(pbstchild(pnode)[RIGHT]);
			}
		}
	}
	return pnode;
}

/* An implementation for AVL-tree is listed below. */

/* An enumeration describes the balance factor for AVL-tree nodes. */
enum _en_AVLBalanceFactor {
	_ABF_HEAVY_RT = -1,
	_ABF_BALANCED = 00,
	_ABF_HEAVY_LT = 01
};
typedef ptrdiff_t _en_BalanceFactor; /* Redefine it for lower C standards. */

/* Sub section of function declarations for AVL-trees. */
ptrdiff_t _treBSTGetBalanceFactorAVL_O  (P_BSTNODE pnode);
ptrdiff_t _treBSTMaxBalanceFactorAVL_O  (ptrdiff_t lbf,   ptrdiff_t rbf);
ptrdiff_t _treBSTReadBalanceFactorAVL_O (P_BSTNODE pnode);
P_BSTNODE _treBSTRotateAVL              (P_BSTNODE pnode, bool      bright);

/* Inline function macros are defined here. */
#define _treBSTGetBalanceFactorAVL_M(pnode_M) (NULL == (pnode_M) ? _ABF_BALANCED : _NODE_PARAM((pnode_M), const ptrdiff_t))
#define _treBSTMaxBalanceFactorAVL_M(lbf_M, rbf_M) ((lbf_M) > (rbf_M) ? (lbf_M) : (rbf_M))
#define _treBSTReadBalanceFactorAVL_M(pnode_M) (NULL == (pnode_M) ? _ABF_BALANCED : \
	_treBSTGetBalanceFactorAVL(pbstchild(pnode_M)[LEFT]) - \
	_treBSTGetBalanceFactorAVL(pbstchild(pnode_M)[RIGHT]))

/* Library optimal switch. */
#if   SV_OPTIMIZATION == SV_OPT_MINISIZE
	#define _treBSTGetBalanceFactorAVL  _treBSTGetBalanceFactorAVL_M
	#define _treBSTMaxBalanceFactorAVL  _treBSTMaxBalanceFactorAVL_M
	#define _treBSTReadBalanceFactorAVL _treBSTReadBalanceFactorAVL_M
#elif SV_OPTIMIZATION == SV_OPT_MAXSPEED
	#define _treBSTGetBalanceFactorAVL  _treBSTGetBalanceFactorAVL_M
	#define _treBSTMaxBalanceFactorAVL  _treBSTMaxBalanceFactorAVL_M
	#define _treBSTReadBalanceFactorAVL _treBSTReadBalanceFactorAVL_M
#elif SV_OPTIMIZATION == SV_OPT_FULLOPTM
	#define _treBSTGetBalanceFactorAVL  _treBSTGetBalanceFactorAVL_M
	#define _treBSTMaxBalanceFactorAVL  _treBSTMaxBalanceFactorAVL_M
	#define _treBSTReadBalanceFactorAVL _treBSTReadBalanceFactorAVL_M
#else /* Optimization has been disabled. */
	#define _treBSTGetBalanceFactorAVL  _treBSTGetBalanceFactorAVL_O
	#define _treBSTMaxBalanceFactorAVL  _treBSTMaxBalanceFactorAVL_O
	#define _treBSTReadBalanceFactorAVL _treBSTReadBalanceFactorAVL_O
#endif

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTGetBalanceFactorAVL_O
 * Description:   Get an AVL node's balance factor.
 * Parameter:
 *     pnode Pointer to a node of an AVL-tree.
 * Return value:  Balance factor.
 */
ptrdiff_t _treBSTGetBalanceFactorAVL_O(P_BSTNODE pnode)
{
	return NULL == pnode ? _ABF_BALANCED : _NODE_PARAM(pnode, const ptrdiff_t);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTMaxBalanceFactorAVL_O
 * Description:   Get the maximize value between two balance factors.
 * Parameters:
 *        lbf A balance factor.
 *        rbf Another balance factor.
 * Return value:  The max value.
 */
ptrdiff_t _treBSTMaxBalanceFactorAVL_O(ptrdiff_t lbf, ptrdiff_t rbf)
{
	return lbf > rbf ? lbf : rbf;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTReadBalanceFactorAVL_O
 * Description:   Read the difference of a node's children's balance factor.
 * Parameter:
 *     pnode Pointer to a node of an AVL-tree.
 * Return value:  The difference between left child's and right child's balance factor.
 */
ptrdiff_t _treBSTReadBalanceFactorAVL_O(P_BSTNODE pnode)
{
	/* Check if node existed, if so then it applies the difference between it's children's heights. */
	return NULL == pnode ? _ABF_BALANCED :
		_treBSTGetBalanceFactorAVL_O(pbstchild(pnode)[LEFT]) -
		_treBSTGetBalanceFactorAVL_O(pbstchild(pnode)[RIGHT]);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treBSTRotateAVL
 * Description:   Rotate AVL-tree nodes.
 * Parameters:
 *      pnode Pointer to a node of an AVL tree.
 *     bright true/RIGHT for right rotate.
 *            false/LEFT for left  rotate.
 * Return value:  Pointer to the rotated node in an AVL-tree.
 */
P_BSTNODE _treBSTRotateAVL(P_BSTNODE pnode, bool bright)
{
	P_BSTNODE pnodex = pbstchild(pnode) [(size_t) ! bright];
	P_BSTNODE pnodey = pbstchild(pnodex)[(size_t) bright];

	/* Adjust pointers. */
	pbstchild(pbstchild(pnode)[(size_t) ! bright])[(size_t) bright] = pnode;
	pbstchild(pnode)[(size_t) ! bright] = pnodey;

	/* Recalculating Balance Factors */
	_NODE_PARAM(pnode, ptrdiff_t) = _ABF_HEAVY_LT +
	_treBSTMaxBalanceFactorAVL
	(
		_treBSTGetBalanceFactorAVL(pbstchild(pnode)[LEFT]),
		_treBSTGetBalanceFactorAVL(pbstchild(pnode)[RIGHT])
	);
	_NODE_PARAM(pnodex, ptrdiff_t) = _ABF_HEAVY_LT +
	_treBSTMaxBalanceFactorAVL
	(
		_treBSTGetBalanceFactorAVL(pbstchild(pnodex)[LEFT]),
		_treBSTGetBalanceFactorAVL(pbstchild(pnodex)[RIGHT])
	);

	return pnodex;
}

/* Function name: treBSTInsertAVL
 * Description:   Insert data into an AVL-tree.
 * Parameters:
 *      pnode Pointer to the root node of an AVL-tree.
 *      pitem Pointer to an element that contains the data you want to insert.
 *       size Size of the element.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the new root node of an AVL-tree.
 * Usage:         P_BST pbst = treCreateBST(); // Create a new AVL-binary-search tree.
 *                *pbst = treBSTInsertAVL(*pbst, &a, sizeof(a), cbfcmp); // Insertion.
 *                treDeleteBST(pbst); // Destroy AVL-tree.
 */
P_BSTNODE treBSTInsertAVL(P_BSTNODE pnode, const void * pitem, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER int r;
	REGISTER ptrdiff_t cb;

	if (NULL == pnode)
	{
		pnode = treCreateBSTNode(pitem, size, _ABF_BALANCED);
		return pnode;
	}

	r = cbfcmp(pitem, pnode->knot.pdata);
	if (r < 0)
		pbstchild(pnode)[LEFT] = treBSTInsertAVL(pbstchild(pnode)[LEFT], pitem, size, cbfcmp);
	else /* r >= 0. */
		pbstchild(pnode)[RIGHT] = treBSTInsertAVL(pbstchild(pnode)[RIGHT], pitem, size, cbfcmp);

	/* Recalculate current height. */
	_NODE_PARAM(pnode, ptrdiff_t) = _ABF_HEAVY_LT + _treBSTMaxBalanceFactorAVL
		(
			_treBSTGetBalanceFactorAVL(pbstchild(pnode)[LEFT]),
			_treBSTGetBalanceFactorAVL(pbstchild(pnode)[RIGHT])
		);

	/* Test rotation cases. */
	cb = _treBSTReadBalanceFactorAVL(pnode);

	/* Left left case. */
	if (cb > _ABF_HEAVY_LT && cbfcmp(pitem, (pbstchild(pnode)[LEFT])->knot.pdata) <= 0)
		return _treBSTRotateAVL(pnode, RIGHT);

	/* Right right case. */
	if (cb < _ABF_HEAVY_RT && cbfcmp(pitem, (pbstchild(pnode)[RIGHT])->knot.pdata) >= 0)
		return _treBSTRotateAVL(pnode, LEFT);

	/* Right left case. */
	if (cb < _ABF_HEAVY_RT && cbfcmp(pitem, (pbstchild(pnode)[RIGHT])->knot.pdata) <= 0)
	{
		pbstchild(pnode)[RIGHT] = _treBSTRotateAVL(pbstchild(pnode)[RIGHT], RIGHT);
		return _treBSTRotateAVL(pnode, LEFT);
	}

	/* Left right case. */
	if (cb > _ABF_HEAVY_LT && cbfcmp(pitem, (pbstchild(pnode)[LEFT])->knot.pdata) >= 0)
	{
		pbstchild(pnode)[LEFT] = _treBSTRotateAVL(pbstchild(pnode)[LEFT], LEFT);
		return _treBSTRotateAVL(pnode, RIGHT);
	}

	return pnode;
}

/* Function name: treBSTRemoveAVL
 * Description:   Remove data from an AVL-tree.
 * Parameters:
 *      pnode Pointer to the root node of an AVL-tree.
 *      pitem Pointer to an element that contains the data you want to remove.
 *       size Size of the element.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  Pointer to the new root node of an AVL-tree.
 * Usage:         P_BST pbst = treCreateBST(); // Create a new AVL-binary-search tree.
 *                *pbst = treBSTInsertAVL(*pbst, &a, sizeof(a), cbfcmp); // Insertion.
 *                *pbst = treBSTRemoveAVL(*pbst, &a, sizeof(a), cbfcmp); // Removal.
 *                treDeleteBST(pbst); // Destroy AVL-tree.
 */
P_BSTNODE treBSTRemoveAVL(P_BSTNODE pnode, const void * pitem, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER int r;
	REGISTER ptrdiff_t cb;

	/* Check if node exists. */
	if (NULL == pnode)
		return NULL;

	r = cbfcmp(pnode->knot.pdata, pitem);

	/* Check if we find the exact node. */
	if (CBF_CMP_EQUAL == r)
	{
		REGISTER P_BSTNODE ptemp;
		if (NULL == pbstchild(pnode)[LEFT] && NULL == pbstchild(pnode)[RIGHT])
		{	/* No child. */
			treDeleteBSTNode(pnode);
			return NULL;
		}
		else if (NULL == pbstchild(pnode)[LEFT])
		{	/* One right child. */
			ptemp = pnode;
			pnode = pbstchild(pnode)[RIGHT];
			treDeleteBSTNode(ptemp);
		}
		else if (NULL == pbstchild(pnode)[RIGHT])
		{	/* One left child. */
			ptemp = pnode;
			pnode = pbstchild(pnode)[LEFT];
			treDeleteBSTNode(ptemp);
		}
		else /* Two children. */
		{
			ptemp = pbstchild(pnode)[RIGHT];
			if (NULL != ptemp) /* Walk down the tree to find the least one. */
				while (NULL != pbstchild(ptemp)[LEFT])
					ptemp = pbstchild(ptemp)[LEFT];
			if (NULL != ptemp)
			{
				memcpy(pnode->knot.pdata, ptemp->knot.pdata, size);
				pbstchild(pnode)[RIGHT] = treBSTRemoveAVL(pbstchild(pnode)[RIGHT], ptemp->knot.pdata, size, cbfcmp);
			}
		}
	}
	else if (r > 0)
		pbstchild(pnode)[LEFT] = treBSTRemoveAVL(pbstchild(pnode)[LEFT], pitem, size, cbfcmp);
	else
		pbstchild(pnode)[RIGHT] = treBSTRemoveAVL(pbstchild(pnode)[RIGHT], pitem, size, cbfcmp);

	/* The tree has only one node. */
	if (NULL == pnode)
		return NULL;

	/* Recalculate current height. */
	_NODE_PARAM(pnode, ptrdiff_t) = _ABF_HEAVY_LT + _treBSTMaxBalanceFactorAVL
		(
			_treBSTGetBalanceFactorAVL(pbstchild(pnode)[LEFT]),
			_treBSTGetBalanceFactorAVL(pbstchild(pnode)[RIGHT])
		);

	/* Test rotation cases. */
	cb = _treBSTReadBalanceFactorAVL(pnode);

	/* Left left case. */
	if (cb > _ABF_HEAVY_LT && _treBSTReadBalanceFactorAVL(pbstchild(pnode)[LEFT]) >= _ABF_BALANCED)
		return _treBSTRotateAVL(pnode, RIGHT);

	/* Right right case. */
	if (cb < _ABF_HEAVY_RT && _treBSTReadBalanceFactorAVL(pbstchild(pnode)[RIGHT]) <= _ABF_BALANCED)
		return _treBSTRotateAVL(pnode, LEFT);

	/* Right left case. */
	if (cb < _ABF_HEAVY_RT && _treBSTReadBalanceFactorAVL(pbstchild(pnode)[RIGHT]) >= _ABF_BALANCED)
	{
		pbstchild(pnode)[RIGHT] = _treBSTRotateAVL(pbstchild(pnode)[RIGHT], RIGHT);
		return _treBSTRotateAVL(pnode, LEFT);
	}

	/* Left right case. */
	if (cb > _ABF_HEAVY_LT && _treBSTReadBalanceFactorAVL(pbstchild(pnode)[LEFT]) <= _ABF_BALANCED)
	{
		pbstchild(pnode)[LEFT] = _treBSTRotateAVL(pbstchild(pnode)[LEFT], LEFT);
		return _treBSTRotateAVL(pnode, RIGHT);
	}

	return pnode;
}

#undef _NODE_PARAM
#undef pbstchild
/* Undefine used macros for this section. */

/* This following section is for red black trees.
 * Red black tree refers to the book Introduction to Algorithms Third Edition by
 * Thomas H Cormen, Charles E. Leiserson, Ronald L. Rivest and Clifford Stein,
 * with ISBN 978-0-262-03384-8, page 174 to 191.
 */

/* Fetch the parent pointer for a red black tree node pointer. */
#define prbtparent(pnode) ((pnode)->parent)

/* A macro describes children nodes pointers of a RBT node. */
#define prbtchild(pnode) *(P_RBTNODE *)&(pnode)->bstn.knot.ppnode

/* A macro to the node parameter which represented the color of a red black tree node.
 * This macro has the same usage as _NODE_PARAM.
 */
#define _NODE_COLOR(pnode, act_type) (*(act_type *)&(pnode)->bstn.param)

/* File level function declarations. */
P_RBTNODE _treCopyRBTPuppet       (P_RBTNODE pnode, P_RBTNODE proot, size_t    size);
int       _treCBFFreeNodeRBT      (void *    pitem, size_t    param);
void      _treRBRotate            (P_RBT     prbt,  P_RBTNODE x,     bool      bright);
void      _treRBInsertFixupPuppet (P_RBT     prbt,  P_RBTNODE z,     bool      bright);
void      _treRBInsertFixup       (P_RBT     prbt,  P_RBTNODE z);
void      _treRBTransplant        (P_RBT     prbt,  P_RBTNODE u,     P_RBTNODE v);
void      _treRBDeleteFixup       (P_RBT     prbt,  P_RBTNODE x);

/* Function name: treInitRBTNode
 * Description:   Initialize a node for red black tree.
 * Parameters:
 *      pnode Pointer to the node you want to initialize.
 *      pitem Pointer to an element.
 *       size Size of the element.
 *      color Color of the current node.
 *     parent Pointer to parent node of the current node.
 * Return value:  bstn.knot.pdata pointer of a RBTNODE structure.
 *                If function could not initialize a node, it would return NULL.
 * Caution:       Address of pnode Must Be Allocated first.
 */
void * treInitRBTNode(P_RBTNODE pnode, const void * pitem, size_t size, RBTColor color, P_RBTNODE parent)
{
	pnode->parent = parent;
	return treInitBSTNode(&pnode->bstn, pitem, size, color);
}

/* Function name: treFreeRBTNode_O
 * Description:   Retract a node which is allocated by function treInitRBTNode.
 * Parameter:
 *     pnode Pointer to the node you want to release.
 * Return value:  N/A.
 * Caution:       Address of pnode Must Be Allocated first.
 * Tip:           A macro version of this function named treFreeRBTNode_M is available.
 */
void treFreeRBTNode_O(P_RBTNODE pnode)
{
	treFreeBSTNode(&pnode->bstn);
}
/* Function name: treCreateRBTNode
 * Description:   Dynamically allocate a node for red black tree.
 * Parameters:
 *      pitem Pointer to an element.
 *       size Size of the element.
 *      color Color of the current node.
 *     parent Pointer to parent node of the current node.
 * Return value:  Pointer to the new allocated node.
 *                If function could not create a node, it would return NULL.
 */
P_RBTNODE treCreateRBTNode(const void * pitem, size_t size, RBTColor color, P_RBTNODE parent)
{
	REGISTER P_RBTNODE pnew = P2P_RBTNODE(malloc(sizeof(RBTNODE)));
	if (NULL != pnew)
	{
		if (NULL == treInitRBTNode(pnew, pitem, size, color, parent))
		{
			free(pnew);
			pnew = NULL;
		}
	}
	return pnew;
}

/* Function name: treDeleteRBTNode_O
 * Description:   Retract a node which is allocated by function treCreateRBTNode.
 * Parameter:
 *     pnode Pointer to the node you want to release.
 * Return value:  N/A.
 * Caution:       Address of pnode Must Be Allocated first.
 * Tip:           A macro version of this function named treDeleteRBTNode_M is available.
 */
void treDeleteRBTNode_O(P_RBTNODE pnode)
{
	treFreeRBTNode(pnode);
	free(pnode);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCBFFreeNodeRBT
 * Description:   This function is used to free nodes in a red black tree.
 * Parameters:
 *      pitem Pointer to each RBTNODE node in the tree.
 *      param N/A.
 * Return value:  CBF_CONTINUE only.
 */
int _treCBFFreeNodeRBT(void * pitem, size_t param)
{
	treDeleteRBTNode(P2P_RBTNODE(pitem));
	DISUSE(param);
	return CBF_CONTINUE;
}

/* Function name: treInitRBT_O
 * Description:   Initialize a red black tree.
 * Parameter:
 *      prbt Pointer to the red black tree you want to initialize.
 * Return value:  N/A.
 * Caution:       Address of prbt Must Be Allocated first.
 * Tip:           A macro version of this function named treInitRBT_M is available.
 */
void treInitRBT_O(P_RBT prbt)
{
	*prbt = NULL;
}

/* Function name: treFreeRBT
 * Description:   Retract a red black tree which is allocated by function treInitRBT_O.
 * Parameter:
 *      prbt Pointer to the red black tree you want to release.
 * Return value:  N/A.
 * Caution:       Address of prbt Must Be Allocated first.
 */
void treFreeRBT(P_RBT prbt)
{	/* A post-order traversal is needed here.
	 * Because we have to free nodes from crown to root.
	 */
	treTraverseBYPost(P2P_TNODE_BY(*prbt), _treCBFFreeNodeRBT, 0);
	*prbt = NULL;
}

/* Function name: treCreateRBT
 * Description:   Dynamically allocate a red black tree.
 * Parameter:     N/A.
 * Return value:  Pointer to the new allocated tree.
 *                If function could not create a pointer, it would return NULL.
 */
P_RBT treCreateRBT(void)
{
	REGISTER P_RBT prbt = (P_RBT) malloc(sizeof(RBT));
	if (NULL != prbt)
		treInitRBT(prbt);
	return prbt;
}

/* Function name: treDeleteRBT_O
 * Description:   Retract a red black tree which is allocated by function treCreateRBT.
 * Parameter:
 *      prbt Pointer to the tree you want to release.
 * Return value:  N/A.
 * Caution:       Address of prbt Must Be Allocated first.
 * Tip:           A macro version of this function named treDeleteRBT_M is available.
 */
void treDeleteRBT_O(P_RBT prbt)
{
	treFreeRBT(prbt);
	free(prbt);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCopyRBTPuppet
 * Description:   This function is used by function treCopyRBT to copy a red black tree.
 * Parameters:
 *      pnode Pointer to the root node of the original RBT.
 *      proot This parameter is used to store the root node of pnode.
 *            Assign NULL to proot at the beginning of duplication.
 *       size Size of each element in the original RBT.
 * Return value:  Pointer to the new root node.
 * Caution:       Address of pnode Must Be Allocated first.
 */
P_RBTNODE _treCopyRBTPuppet(P_RBTNODE pnode, P_RBTNODE proot, size_t size)
{
	REGISTER P_RBTNODE pp; /* Whose daddy is pp? Oh my bad! */
	if (NULL == pnode)
		return NULL;
	if (NULL != (pp = treCreateRBTNode(pnode->bstn.knot.pdata, size, _NODE_COLOR(pnode, const RBTColor), proot)))
	{
		prbtchild(pp)[LEFT]  = _treCopyRBTPuppet(prbtchild(pnode)[LEFT],  pp, size);
		prbtchild(pp)[RIGHT] = _treCopyRBTPuppet(prbtchild(pnode)[RIGHT], pp, size);
	}
	return pp;
}

/* Function name: treCopyRBT
 * Description:   Copy a red black tree.
 * Parameters:
 *      proot Pointer to the root node of the original RBT.
 *       size Size of each element in the original RBT.
 * Return value:  Pointer to the new root node.
 * Caution:       Address of proot Must Be Allocated first.
 */
P_RBTNODE treCopyRBT(P_RBTNODE proot, size_t size)
{
	return _treCopyRBTPuppet(proot, NULL, size);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treRBRotate
 * Description:   This function is used to rotate a red black tree node.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *          x Pointer to the red black tree node you want to rotate.
 *     bright true/RIGHT for right rotate.
 *            false/LEFT for left  rotate.
 * Return value:  N/A.
 */
void _treRBRotate(P_RBT prbt, P_RBTNODE x, bool bright)
{
	REGISTER P_RBTNODE y;
	
	y = prbtchild(x)[(size_t) ! bright];
	
	if (NULL != y)
	{
		prbtchild(x)[(size_t) ! bright] = prbtchild(y)[(size_t) bright];
		
		if (NULL != prbtchild(y)[(size_t) bright])
			prbtparent(prbtchild(y)[(size_t) bright]) = x;
		
		prbtparent(y) = prbtparent(x);
		
		if (NULL == prbtparent(x))
			*prbt = y;
		else if (x == prbtchild(prbtparent(x))[(size_t) bright])
			prbtchild(prbtparent(x))[(size_t) bright] = y;
		else
			prbtchild(prbtparent(x))[(size_t) ! bright] = y;
		
		prbtchild(y)[(size_t) bright] = x;
		prbtparent(x) = y;
	}
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treRBInsertFixupPuppet
 * Description:   This function is used to cooperate with function _treRBInsertFixup to balance a red black tree.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *          z Pointer to a red black tree node.
 *     bright This parameter can either be LEFT/false or RIGHT/true.
 * Return value:  N/A.
 */
void _treRBInsertFixupPuppet(P_RBT prbt, P_RBTNODE z, bool bright)
{
	REGISTER P_RBTNODE y = prbtchild(prbtparent(prbtparent(z)))[(size_t) bright];
			
	if (NULL != y && RED == _NODE_COLOR(y, const RBTColor))
	{	/* Case 1. */
		_NODE_COLOR(prbtparent(z), RBTColor) = BLACK;
		_NODE_COLOR(y, RBTColor) = BLACK;
		_NODE_COLOR(prbtparent(prbtparent(z)), RBTColor) = RED;
		z = prbtparent(prbtparent(z));
	}
	else
	{
		if (z == prbtchild(prbtparent(z))[(size_t) bright])
		{	/* Case 2. */
			z = prbtparent(z);
			_treRBRotate(prbt, z, ! bright);
		}
		
		/* Case 3. */
		_NODE_COLOR(prbtparent(z), RBTColor) = BLACK;
		_NODE_COLOR(prbtparent(prbtparent(z)), RBTColor) = RED;
		
		_treRBRotate(prbt, prbtparent(prbtparent(z)), bright);
	}
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treRBInsertFixup
 * Description:   This function is used to balance a red black tree after insertion.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *          z Pointer to a red black tree node.
 * Return value:  N/A.
 */
void _treRBInsertFixup(P_RBT prbt, P_RBTNODE z)
{
	if (NULL != prbtparent(z))
	{
		while (RED == _NODE_COLOR(prbtparent(z), const RBTColor))
		{
			if (prbtparent(z) == prbtchild(prbtparent(prbtparent(z)))[LEFT])
				_treRBInsertFixupPuppet(prbt, z, RIGHT);
			else
				_treRBInsertFixupPuppet(prbt, z, LEFT);
		}
	}
	_NODE_COLOR(*prbt, RBTColor) = BLACK;
}

/* Function name: treInsertRBT
 * Description:   Insert data into a red black tree.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *      pitem Pointer to an element that contains the data you want to insert.
 *       size Size of the element.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  N/A.
 * Caution:       Function would not insert pitem successfully, if it met an allocation error.
 * Usage:         P_RBT prbt = treCreateRBT(); // Create a new red black tree.
 *                treInsertRBT(prbt, &a, sizeof(a), cbfcmp);
 *                treDeleteRBT(prbt); // Destroy the red black tree.
 */
void treInsertRBT(P_RBT prbt, const void * pitem, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER P_RBTNODE y = NULL;
	REGISTER P_RBTNODE x = *prbt;
	REGISTER P_RBTNODE z = treCreateRBTNode(pitem, size, RED, NULL);
	
	while (NULL != x)
	{
		y = x;
		
		if (cbfcmp(z->bstn.knot.pdata, x->bstn.knot.pdata) < 0)
			x = prbtchild(x)[LEFT];
		else
			x = prbtchild(x)[RIGHT];
	}
	
	prbtparent(z) = y;
	
	if (NULL == y)
		*prbt = z;
	else if (cbfcmp(z->bstn.knot.pdata, y->bstn.knot.pdata) < 0)
		prbtchild(y)[LEFT] = z;
	else
		prbtchild(y)[RIGHT] = z;
	
	_treRBInsertFixup(prbt, z);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treRBTransplant
 * Description:   This function is used to convert nodes in a red black tree during deletion.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *          u Pointer to a red black tree node.
 *          v Pointer to another red black tree node.
 * Return value:  N/A.
 */
void _treRBTransplant(P_RBT prbt, P_RBTNODE u, P_RBTNODE v)
{
	if (NULL == prbtparent(u))
		*prbt = v;
	else if (u == prbtchild(prbtparent(u))[LEFT])
		prbtchild(prbtparent(u))[LEFT] = v;
	else
		prbtchild(prbtparent(u))[RIGHT] = v;
	if (NULL != v)
		prbtparent(v) = prbtparent(u);
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treRBDeleteFixup
 * Description:   This function is used to balance a red black tree after deletion.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *          x Pointer to a red black tree node.
 * Return value:  N/A.
 */
void _treRBDeleteFixup(P_RBT prbt, P_RBTNODE x)
{
	while (NULL != x && x != *prbt && BLACK == _NODE_COLOR(x, const RBTColor))
	{
		REGISTER P_RBTNODE w;
		REGISTER size_t dir = BOOLIZE(x != prbtchild(prbtparent(x))[LEFT]);
		
		w = prbtchild(prbtparent(x))[! dir];
		
		if (RED == _NODE_COLOR(w, const RBTColor))
		{
			_NODE_COLOR(w, RBTColor) = BLACK;
			_NODE_COLOR(prbtparent(x), RBTColor) = RED;
			_treRBRotate(prbt, prbtparent(x), LEFT);
			w = prbtchild(prbtparent(x))[! dir];
		}
		if (BLACK == _NODE_COLOR(prbtchild(w)[dir], const RBTColor) && BLACK == _NODE_COLOR(prbtchild(w)[! dir], const RBTColor))
		{
			_NODE_COLOR(w, RBTColor) = RED;
			x = prbtparent(x);
		}
		else if (BLACK == _NODE_COLOR(prbtchild(w)[! dir], const RBTColor))
		{
			_NODE_COLOR(prbtchild(w)[dir], RBTColor) = BLACK;
			_NODE_COLOR(w, RBTColor) = RED;
			_treRBRotate(prbt, w, RIGHT);
			w = prbtchild(prbtparent(x))[! dir];
		}
		
		_NODE_COLOR(w, RBTColor) = _NODE_COLOR(prbtparent(x), const RBTColor);
		_NODE_COLOR(prbtparent(x), RBTColor) = BLACK;
		_NODE_COLOR(prbtchild(w)[! dir], RBTColor) = BLACK;
		_treRBRotate(prbt, prbtparent(x), LEFT);
		x = *prbt;
	}
	
	if (NULL != x)
		_NODE_COLOR(x, RBTColor) = BLACK;
}

/* Function name: treRemoveRBT
 * Description:   Remove data from a red black tree.
 * Parameters:
 *       prbt Pointer to a red black tree.
 *      pitem Pointer to an element that contains the data you want to delete.
 *     cbfcmp Pointer to a callback comparison function.
 * Return value:  N/A.
 * Usage:         P_RBT prbt = treCreateRBT(); // Create a new red black tree.
 *                treInsertRBT(prbt, &a, sizeof a, cbfcmp);
 *                treRemoveRBT(prbt, &a, cbfcmp);
 *                treDeleteRBT(prbt); // Destroy the red black tree.
 */
void treRemoveRBT(P_RBT prbt, const void * pitem, CBF_COMPARE cbfcmp)
{
	REGISTER P_RBTNODE z = P2P_RBTNODE(treBSTFindData_N(P2P_BSTNODE(*prbt), pitem, cbfcmp));
	if (NULL != z)
	{
		REGISTER P_RBTNODE x;
		REGISTER P_RBTNODE y = z;
		REGISTER RBTColor yorigcol = _NODE_COLOR(y, const RBTColor);
		
		if (NULL == prbtchild(z)[LEFT])
		{
			x = prbtchild(z)[RIGHT];
			_treRBTransplant(prbt, z, prbtchild(z)[RIGHT]);
		}
		else if (NULL == prbtchild(z)[RIGHT])
		{
			x = prbtchild(z)[LEFT];
			_treRBTransplant(prbt, z, prbtchild(z)[LEFT]);
		}
		else
		{
			REGISTER P_RBTNODE a = prbtchild(z)[RIGHT];
			while (NULL != prbtchild(a)[RIGHT])
				a = prbtchild(a)[RIGHT];
			y = a;
			
			yorigcol = _NODE_COLOR(y, const RBTColor);
			x = prbtchild(y)[RIGHT];
			
			if (prbtparent(y) == z)
				prbtparent(x) = y;
			else
			{
				_treRBTransplant(prbt, y, prbtchild(y)[RIGHT]);
				prbtchild(y)[RIGHT] = prbtchild(z)[RIGHT];
				prbtparent(prbtchild(y)[RIGHT]) = y;
			}
			
			_treRBTransplant(prbt, z, y);
			prbtchild(x)[LEFT] = prbtchild(z)[LEFT];
			prbtparent(prbtchild(y)[LEFT]) = y;
			_NODE_COLOR(y, RBTColor) = _NODE_COLOR(z, const RBTColor);
		}
		
		treDeleteRBTNode(z);
		
		if (BLACK == yorigcol)
			_treRBDeleteFixup(prbt, x);
	}
}

#undef prbtparent
#undef prbtchild
#undef _NODE_COLOR
/* Undefine used macros for this section. */

/* Functions that implemented tries are listed here. */
#include "svstack.h"

/* A macro used to calculate the length of an element in a trie's array. */
#define _ELESIZ(size) (ALIGN_SIZET(size) + sizeof(TRIE_A) + sizeof(size_t) + sizeof(size_t) + sizeof(size_t))
/**                                ^              ^                ^                ^                ^
 * An element consists of: --------data--------next_trie---reference_counter--------appendix---------flag.
 * We make the flag sign as size_t to further align structure to a suitable size.
 */

/* File level function declarations. */
void _treFreeTrieNode(P_TRIE_A ptrie, size_t size);

/* Function name: treInitTrieA_O
 * Description:   Initialize an array implemented trie.
 * Parameters:
 *      ptrie Pointer to a trie you want to initialize.
 * Return value:  N/A.
 * Caution:       Address of ptrie Must Be Allocated first.
 * Tip:           A macro version of this function named treInitTrieA_M is available.
 */
void treInitTrieA_O(P_TRIE_A ptrie)
{
	*ptrie = NULL;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treFreeTrieNode
 * Description:   This function is used to free array implemented nodes in a trie.
 * Parameters:
 *      ptrie Pointer to a trie you want to release.
 *       size Size of an element in the string which had been inserted into trie before.
 * Return value:  N/A.
 * Caution:       Address of ptrie Must Be Allocated first.
 *                Size shall not equal to 0.
 */
void _treFreeTrieNode(P_TRIE_A ptrie, size_t size)
{
	if (NULL != *ptrie)
	{
		REGISTER size_t i;
		REGISTER PUCHAR pdat = (*ptrie)->pdata;
		for (i = 0; i < strLevelArrayZ(*ptrie); ++i, pdat += _ELESIZ(size))
		{
			P_TRIE_A pt = (P_TRIE_A) (pdat + size);
			if (NULL != *pt)
				_treFreeTrieNode(pt, size);
		}
		strDeleteArrayZ(*ptrie);
	}
}

/* Function name: treFreeTrieA_O
 * Description:   Retract a trie which is allocated by function treInitTrieA_O.
 * Parameters:
 *      ptrie Pointer to a trie you want to release.
 *       size Size of an element in the string which had been inserted into trie before.
 * Return value:  N/A.
 * Caution:       Address of ptrie Must Be Allocated first.
 *                Size shall not equal to 0.
 * Tip:           A macro version of this function named treFreeTrieA_M is available.
 */
void treFreeTrieA_O(P_TRIE_A ptrie, size_t size)
{
	_treFreeTrieNode(ptrie, size);
	*ptrie = NULL;
}

/* Function name: treCreateTrieA
 * Description:   Allocate a new array implemented trie dynamically.
 * Parameters:    N/A.
 * Return value:  Pointer to the new allocated trie.
 */
P_TRIE_A treCreateTrieA(void)
{
	REGISTER P_TRIE_A ptrie = (P_TRIE_A) malloc(sizeof(TRIE_A));
	if (NULL != ptrie)
		treInitTrieA(ptrie);
	return ptrie;
}

/* Function name: treDeleteTrieA_O
 * Description:   Delete a trie which is allocated by function treCreateTrieA.
 * Parameters:
 *      ptrie Pointer to a trie you want to allocate.
 *       size Size of an element in the string which had been inserted into trie before.
 * Return value:  N/A.
 * Caution:       Address of ptrie Must Be Allocated first.
 *                Size shall not equal to 0.
 * Tip:           A macro version of this function named treDeleteTrieA_M is available.
 */
void treDeleteTrieA_O(P_TRIE_A ptrie, size_t size)
{
	_treFreeTrieNode(ptrie, size);
	free(ptrie);
}

/* Function name: treSearchTrieA
 * Description:   Search a string in a trie.
 * Parameters:
 *      ptrie Pointer to a trie of which you want to operate on.
 *       pstr Pointer to the first element to a string and cast it into (const void *).
 *        num Number of elements in the string.
 *       size Size of each element in the string.
 *     cbfcmp Pointer to a callback comparison function.
 *            Two parameters of this callback function may point to any element in the string and in the trie.
 *            Please refer to the prototype of callback function CBF_COMPARE in file svdef.h.
 * Return value:  Pointer to the value that contains vapdx stored in a trie.
 *                If this function returned value NULL, it should indicate that the string pstr pointed cannot be found in trie.
 * Caution:       ptrie must be allocated first.
 * Tip:           The following codes may give you an example for the usage of tries:
 *                const char ptip[] = "lynx"; size_t apdx = (size_t)ptip; P_TRIE_A pt = treCreateTrieA();
 *                treInsertTrieA(pt, "cat", strlen("cat"), sizeof(char), apdx, cbfcmp);
 *                apdx = *treSearchTrieA(pt, "cat", strlen("cat"), sizeof(char), cbfcmp);
 *                printf("%s\n", (const char *)apdx); treDeleteTrieA(pt, sizeof(char));
 */
size_t * treSearchTrieA(P_TRIE_A ptrie, const void * pstr, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	if (SV_ASSERT(0 != num && 0 != size))
	{
		REGISTER PUCHAR pbase = (PUCHAR) pstr;
		while (NULL != *ptrie && 0 != num)
		{
			REGISTER PUCHAR pdat;
			if (NULL == (pdat = (PUCHAR) strBinarySearchArrayZ(*ptrie, pbase, _ELESIZ(size), cbfcmp)))
				return NULL;
			ptrie = (P_TRIE_A) &pdat[size];
			--num;
			pbase += size;
		}
		if (0 == num) /* Searching reaches at the end of string. */
			if (BOOLIZE(*((size_t *) &(sizeof(TRIE_A) + sizeof(size_t) + sizeof(size_t))[(PUCHAR) ptrie])))
				return ((size_t *) &(sizeof(TRIE_A) + sizeof(size_t))[(PUCHAR) ptrie]);
	}
	return NULL;
}

/* Function name: treInsertTrieA
 * Description:   Insert a string into a trie.
 * Parameters:
 *      ptrie Pointer to a trie of which you want to operate on.
 *       pstr Pointer to the first element to a string and cast the pointer into (const void *).
 *        num Number of elements in the string.
 *       size Size of each element in the string.
 *      vapdx An integer in size_t as an appendix that can store a pointer in a trie.
 *            You may get a pointer to the value that contains vapdx stored in a trie after calling function treSearchTrieA.
 *     cbfcmp Pointer to a callback comparison function.
 *            Two parameters of this callback function may point to any element in the string and in the trie.
 *            Please refer to the prototype of callback function CBF_COMPARE in file svdef.h.
 * Return value:  true  Insertion succeeded.
 *                false Insertion failed.
 * Caution:       ptrie must be allocated first.
 *                Value vapdx that stored with a string in trie will be replaced if users insert the same string repeatedly.
 * Tip:           Inserting the same string in multiple times is allowed for this trie implementation;
 *                Then deletion of the same string needs to be perform on the same trie in the same times.
 */
bool treInsertTrieA(P_TRIE_A ptrie, const void * pstr, size_t num, size_t size, size_t vapdx, CBF_COMPARE cbfcmp)
{
	REGISTER size_t j;
	REGISTER PUCHAR pdat;
	REGISTER PUCHAR pbase = (PUCHAR) pstr;
	for (j = 0; j < num; ++j, pbase += size, ptrie = (P_TRIE_A) &pdat[size])
	{
		if (NULL != *ptrie)
		{
			if (NULL != (pdat = (PUCHAR) strBinarySearchArrayZ(*ptrie, pbase, _ELESIZ(size), cbfcmp)))
			{
				++ *(size_t *) &pdat[size + sizeof(TRIE_A)]; /* Increase reference counter. */
				continue; /* Found, then search the next element in string. */
			}
			else
			{	/* Find the maximal value that is less than (*pbase) to index i.
				 * This procedure would reduce the worst case of searching complexity to approximately O(log n),
				 * but not restrict to the worst case of O(n) by using linear search.
				 */
				REGISTER PUCHAR p = (PUCHAR)svBinarySearchDispatch
				(
					pbase,
					(*ptrie)->pdata,
					strLevelArrayZ(*ptrie),
					_ELESIZ(size),
					cbfcmp,
					EBS_LST_LE
				);
				REGISTER size_t i = NULL == p ? 0 : (size_t)svIndexOf((*ptrie)->pdata, p, _ELESIZ(size)) + 1;
				if (NULL == strResizeArrayZ(*ptrie, strLevelArrayZ(*ptrie) + 1, _ELESIZ(size)))
					return false; /* Allocation failure. */
				else
				{	/* Insert new item. */
					pdat = (PUCHAR)memcpy
					(	/* Leave spaces to the new element. */
						(PUCHAR)memmove
						(
							(*ptrie)->pdata + (i + 1) * _ELESIZ(size),
							(*ptrie)->pdata + i * _ELESIZ(size),
							(strLevelArrayZ(*ptrie) - 1 - i) * _ELESIZ(size)
						) - _ELESIZ(size),
						pbase,
						size
					);
				}
			}
		}
		else
		{
			if (NULL == (*ptrie = strCreateArrayZ(1, _ELESIZ(size))))
				return false; /* Allocation failure. */
			else
				pdat = (PUCHAR) memcpy((*ptrie)->pdata, pbase, size);
		}
		/* Initialize new block. */
		*(P_TRIE_A)  &pdat[size] = NULL; /* pnext. */
		*(size_t *)  &pdat[size + sizeof(TRIE_A)] = 1; /* Reference counter. */
		*((size_t *) &pdat[size + sizeof(TRIE_A) + sizeof(size_t)]) = 0; /* Appendix. */
		*((size_t *) &pdat[size + sizeof(TRIE_A) + sizeof(size_t) + sizeof(size_t)]) = false; /* Flag. */
	}
	/* Bypass reference counter and assign appendix onto the right position. */
	*((size_t *) &(sizeof(TRIE_A) + sizeof(size_t))[(PUCHAR) ptrie]) = vapdx;
	/* Set the flag on the tail of string in trie into valid. */
	*((size_t *) &(sizeof(TRIE_A) + sizeof(size_t) + sizeof(size_t))[(PUCHAR) ptrie]) = true;
	return true;
}

/* Function name: treRemoveTrieA
 * Description:   Remove a string from a trie.
 * Parameters:
 *      ptrie Pointer to a trie that you want to operate on.
 *       pstr Pointer to the first element to a string and cast the pointer into (const void *).
 *        num Number of elements in the string.
 *       size Size of each element in the string.
 *     cbfcmp Pointer to a callback comparison function.
 *            Two parameters of this callback function may point to any element in the string and in the trie.
 *            Please refer to the prototype of callback function CBF_COMPARE in file svdef.h.
 * Return value:  true  Removal succeeded.
 *                false Removal failed.
 * Caution:       ptrie must be allocated first.
 */
bool treRemoveTrieA(P_TRIE_A ptrie, const void * pstr, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	bool r = false;
	P_STACK_L pstk; /* Stores every data to be erased. */
	const P_TRIE_A pot = ptrie; /* Stores the original header of trie. */
	REGISTER PUCHAR pbase = (PUCHAR) pstr;
	/* In the following structure, pdat is the pointer that leads data in array (*trie). */
	struct { TRIE_A trie; PUCHAR pdat; } eleset;
	if ((0 == num || 0 == size) || NULL == (pstk = stkCreateL()))
		return false; /* Allocation failure. */
	/* Traverse trie to pick elements that to be deleted into a stack. */
	while (NULL != *ptrie && 0 != num)
	{
		REGISTER PUCHAR pdat = (PUCHAR) strBinarySearchArrayZ(*ptrie, pbase, _ELESIZ(size), cbfcmp);
		if (NULL == pdat)
			goto Lbl_Clear;
		else
		{
			eleset.trie = *ptrie;
			eleset.pdat = pdat;
			if (NULL == stkPushL(pstk, &eleset, sizeof(eleset)))
				goto Lbl_Clear;
		}
		ptrie = (P_TRIE_A) &pdat[size];
		--num;
		pbase += size;
	}
	if (0 == num)
	{
		size_t * pflag = ((size_t *) &(sizeof(TRIE_A) + sizeof(size_t) + sizeof(size_t))[(PUCHAR) ptrie]);
		if (! (*pflag)) /* Avoid to delete a found sub string. false == *pflag */
			goto Lbl_Clear;
		else
		{
			REGISTER TRIE_A tprev = NULL; /* Previous trie record. */
			if (*((size_t *) &(sizeof(TRIE_A))[(PUCHAR) ptrie]) < 2)
				*pflag = false; /* Unflag. */
			while (! stkIsEmptyL(pstk))
			{	/* Pop elements to be deleted one by one that previously collected in the stack. */
				stkPopL(&eleset, sizeof(eleset), pstk);
				/* Erase the previous child pointer in parent node. */
				if (NULL != tprev)
				{
					*(P_TRIE_A)&eleset.pdat[size] = NULL;
					tprev = NULL;
				}
				/* Pick an element in array away by reducing reference counter. */
				if (0 == --*(size_t *)&eleset.pdat[size + sizeof(TRIE_A)])
				{
					strRemoveItemArrayZ
					(
						eleset.trie,
						_ELESIZ(size),
						(size_t)svIndexOf(eleset.trie->pdata, eleset.pdat, _ELESIZ(size)),
						true
					);
					/* If there are not exist elements in the set, then remove array entity either. */
					if (0 == strLevelArrayZ(eleset.trie))
					{
						tprev = eleset.trie; /* Save a deleted pointer and remove it in its parent later. */
						strDeleteArrayZ(eleset.trie);
						if (*pot == tprev)
							*pot = NULL; /* Removal reaches at the root of trie. */
					}
				}
			}
			r = true;
		}
	}
Lbl_Clear:
	stkDeleteL(pstk);
	return r;
}

#undef _ELESIZ /* Undefine a used macro here to avert users mistakenly touching it. */


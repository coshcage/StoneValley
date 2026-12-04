/*
 * Name:        svctree.c
 * Description: Huffman coding tree.
 * Author:      cosh.cage#hotmail.com
 * File ID:     0914171200J1112261031L00506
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

#include <stdio.h>  /* Use macro BUFSIZ. */
#include <string.h> /* Use function memset. */
#include "svtree.h"

/* A macro that defines the maximum symbol table length. */
#define _SMB_TBL_LEN ((size_t) ((size_t)UCHAR_MAX + 1))

 /* Symbol information of Huffman trees. */
typedef struct _st_SMBINF {
	HFM_SYMBOL Symbol; /* Symbol structure. */
	size_t       freq; /* Symbol frequency. */
} _SMBINF, * _P_SMBINF;

/* Node data of Huffman trees. */
typedef struct _st_HFMNOD {
	P_TNODE_BY  parent;   /* Pointer to parent node. */
	union _ut_NodeData {  /* A union used to store both internal node data and leaf data. */
		size_t    sbfreq; /* Frequency value for internal nodes. */
		_P_SMBINF psbinf; /* Pointer to symbol info in symbol table for leaf nodes. */
		P_HFM_SYMBOL psb; /* Pointer to a HFM_SYMBOL structure in an outputted symbol table. */
	} NodeData;
} _HFMNOD, * _P_HFMNOD;

/* File-level function declarations here. */
P_ARRAY_Z  _treHFMCreateSymbolTable          (const char * str,   size_t       num);
int        _treCBFHFMCompareSymbolFreqInNode (const void * px,    const void * py);
P_TNODE_BY _treHFMBuildHuffmanTree           (P_ARRAY_Z    stbl);
int        _treCBFHFMFillSymbolTable         (void *       pitem, size_t       param);
int        _treCBFHFMCompareSymbolFreq       (const void * px,    const void * py);
P_TNODE_BY _treHFMRebuildHuffmanTree         (P_ARRAY_Z    stbl);

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treHFMCreateSymbolTable
 * Description:   This function is used to create a symbol by symbol frequency.
 * Parameters:
 *        str Pointer to the buffer you want to encoding with.
 *        num Length of the buffer.
 * Return value:  Pointer to a newly created array as a large semi-product symbol table.
 * Tip:           You need to delete array after using.
 */
P_ARRAY_Z _treHFMCreateSymbolTable(const char * str, size_t num)
{
	REGISTER P_ARRAY_Z pt = strCreateArrayZ(_SMB_TBL_LEN, sizeof(_SMBINF));
	if (NULL != pt)
	{
		REGISTER size_t i;
		REGISTER _P_SMBINF psi = (_P_SMBINF)pt->pdata;

		/* Initialize the symbol table. */
		for (i = 0; i < _SMB_TBL_LEN; ++i)
		{
			(psi + i)->Symbol.name = (UCHART)i;
			(psi + i)->freq = 0;
		}

		/* Count symbol frequency. */
		for (i = 0; i < num; ++i)
			++(psi + (UCHART)*(str + i))->freq;
	}
	return pt;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCBFHFMCompareSymbolFreqInNode
 * Description:   Compare symbol by its frequency between nodes.
 * Parameters:
 *         px Pointer to any node pointer in a heap array. Cast into (void *).
 *         py Pointer to any node pointer in a heap array. Cast into (void *).
 * Return value:  Please refer to the type definition of CBF_COMPARE in svdef.h.
 */
int _treCBFHFMCompareSymbolFreqInNode(const void * px, const void * py)
{
	REGISTER size_t f0, f1;

	f0 = (NULL == (*(P_TNODE_BY *)px)->ppnode[LEFT] && NULL == (*(P_TNODE_BY *)px)->ppnode[RIGHT] ?
		((_P_HFMNOD) (*(P_TNODE_BY *)px)->pdata)->NodeData.psbinf->freq :
		((_P_HFMNOD) (*(P_TNODE_BY *)px)->pdata)->NodeData.sbfreq);
	f1 = (NULL == (*(P_TNODE_BY *)py)->ppnode[LEFT] && NULL == (*(P_TNODE_BY *)py)->ppnode[RIGHT] ?
		((_P_HFMNOD) (*(P_TNODE_BY *)py)->pdata)->NodeData.psbinf->freq :
		((_P_HFMNOD) (*(P_TNODE_BY *)py)->pdata)->NodeData.sbfreq);

	if (f0 > f1) return CBF_CMP_GT;
	if (f0 < f1) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treHFMBuildHuffmanTree
 * Description:   This function is used to build a Huffman tree for generating a Huffman symbol table.
 * Parameter:
 *      stbl Pointer to a primordial symbol table created by function _treHFMCreateSymbolTable.
 *           This symbol table will further be compacted in function treCreateHuffmanTable.
 * Return value:  Pointer to the root node of a new created binary tree.
 * Tip:           You need to free this binary tree after generating the final symbol table.
 */
P_TNODE_BY _treHFMBuildHuffmanTree(P_ARRAY_Z stbl)
{
	REGISTER size_t i;
	HEAP_A     heap;
	_HFMNOD    hfmnode;
	P_TNODE_BY pnode;
	
	memset(&hfmnode, 0, sizeof(_HFMNOD));
	treInitHeapA(&heap, _SMB_TBL_LEN, sizeof(P_TNODE_BY));

	/* Create leaf nodes and push them into heap. */
	for (i = 0; i < _SMB_TBL_LEN; ++i)
	{
		_P_SMBINF psi = (_P_SMBINF)strLocateItemArrayZ(stbl, sizeof(_SMBINF), i);
		if (psi->freq)
		{
			P_TNODE_BY ptemp;
			hfmnode.NodeData.psbinf = psi;
			if (NULL == (pnode = strCreateNodeD(&hfmnode, sizeof(_HFMNOD))))
				goto Lbl_Allocation_Error; /* Allocation failure. */
			treInsertHeapA(&heap, &pnode, &ptemp, sizeof(P_TNODE_BY), _treCBFHFMCompareSymbolFreqInNode, false);
		}
	}
	while (heap.irear > 1)
	{
		P_TNODE_BY pnode1, pnode2, ptemp;
		REGISTER _P_HFMNOD phnode1, phnode2;

		/* Pop two node pointers from heap. */
		treRemoveHeapA(&pnode1, &ptemp, sizeof(P_TNODE_BY), &heap, _treCBFHFMCompareSymbolFreqInNode, false);
		treRemoveHeapA(&pnode2, &ptemp, sizeof(P_TNODE_BY), &heap, _treCBFHFMCompareSymbolFreqInNode, false);

		phnode1 = (_P_HFMNOD)pnode1->pdata;
		phnode2 = (_P_HFMNOD)pnode2->pdata;

		/* Assign new frequency. */
		hfmnode.NodeData.sbfreq =
			(NULL == pnode1->ppnode[LEFT] && NULL == pnode1->ppnode[RIGHT] ? phnode1->NodeData.psbinf->freq : phnode1->NodeData.sbfreq) +
			(NULL == pnode2->ppnode[LEFT] && NULL == pnode2->ppnode[RIGHT] ? phnode2->NodeData.psbinf->freq : phnode2->NodeData.sbfreq);
		hfmnode.parent = NULL;

		/* Create a root node. */
		if (NULL == (ptemp = strCreateNodeD(&hfmnode, sizeof(_HFMNOD))))
			goto Lbl_Allocation_Error;

		/* Assign children. */
		ptemp->ppnode[LEFT]  = pnode1;
		ptemp->ppnode[RIGHT] = pnode2;

		/* Set parents pointer. */
		phnode1->parent = ptemp;
		phnode2->parent = ptemp;

		treInsertHeapA(&heap, &ptemp, &pnode1, sizeof(P_TNODE_BY), _treCBFHFMCompareSymbolFreqInNode, false);
	}

	/* Extract the last node pointer in the heap. */
	trePeepHeapA(&pnode, sizeof(P_TNODE_BY), &heap);
	treFreeHeapA(&heap);
	return pnode;

Lbl_Allocation_Error:
	while (! treIsEmptyHeapA(&heap))
	{	/* Treat every pointer in the heap as a tree. */
		P_TNODE_BY ptemp;

		treRemoveHeapA(&pnode, &ptemp, sizeof(P_TNODE_BY), &heap, _treCBFHFMCompareSymbolFreqInNode, false);
		treFreeBY(&pnode);
	}
	treFreeHeapA(&heap);
	return NULL;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCBFHFMFillSymbolTable
 * Description:   Fill symbol table from a Huffman tree.
 * Parameters:
 *      pitem Pointer to each node in the Huffman tree.
 *      param N/A.
 * Return value:  CBF_CONTINUE only.
 */
int _treCBFHFMFillSymbolTable(void * pitem, size_t param)
{	/* Current node is an external node. */
	REGISTER P_TNODE_BY pnode = (P_TNODE_BY)pitem;

	DISUSE(param); /* Disable warning. */

	if (NULL == pnode->ppnode[LEFT] && NULL == pnode->ppnode[RIGHT])
	{	/* Node is a leaf. */
		REGISTER P_TNODE_BY parent = ((_P_HFMNOD)pnode->pdata)->parent;
		REGISTER _P_SMBINF psi = (_P_SMBINF) ((_P_HFMNOD)pnode->pdata)->NodeData.psbinf;

		if (NULL != parent)
		{	/* Clear frequency. Get ready for bits assigning. */
			psi->Symbol.bits = 0;
			psi->Symbol.sgnb = 0;

			while (NULL != parent)
			{	/* Padding bit one onto value. */
				if (parent->ppnode[RIGHT] == pnode)
					psi->Symbol.sgnb |= (size_t) (1 << psi->Symbol.bits);

				/* Increase number of bits. */
				++psi->Symbol.bits;

				/* Propagate upward to root. */
				pnode = parent;
				parent = ((_P_HFMNOD)pnode->pdata)->parent;
			}
		}
		else
		{	/* Set unique symbol for one-root-node tree. */
			psi->Symbol.bits = 1;
			psi->Symbol.sgnb = 0;
		}
	}
	return CBF_CONTINUE;
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treCBFHFMCompareSymbolFreq
 * Description:   Compare symbols by their frequencices.
 * Parameters:
 *         px Pointer to any symbol in array. And cast it into (void *).
 *         py Pointer to any symbol in array. And cast it into (void *).
 * Return value:  Please refer to the type definition of CBF_COMPARE in svdef.h.
 */
int _treCBFHFMCompareSymbolFreq(const void * px, const void * py)
{	/* Sort frequency from high to low. This would speed up retrieving. */
	if (((_P_SMBINF)px)->freq < ((_P_SMBINF)py)->freq) return CBF_CMP_GT;
	if (((_P_SMBINF)px)->freq > ((_P_SMBINF)py)->freq) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: treCreateHuffmanTable
 * Description:   Create a Huffman encoding symbol table.
 * Parameters:
 *        str The buffer you want to encode.
 *        num Number of symbols in the buffer. The unit of num is sizeof(char).
 * Return value:  Pointer to a new created sized array.
 *                Each element in the sized array that this function returned is a HFM_SYMBOL structure.
 *                If any error occurred during encoding, function would be interrupted and return NULL.
 * Tip:           Symbol table is important for decoding. You may need to store the symbol table onto an external disk.
 */
P_ARRAY_Z treCreateHuffmanTable(const char * str, size_t num)
{
	REGISTER P_ARRAY_Z otbl = NULL;
	if (SV_ASSERT(NULL != str && 0 != num))
	{
		REGISTER P_ARRAY_Z stbl = _treHFMCreateSymbolTable(str, num);
		if (NULL != stbl)
		{
			P_TNODE_BY proot = _treHFMBuildHuffmanTree(stbl);
			if (NULL != proot)
			{
				REGISTER P_HFM_SYMBOL ptbl;
				REGISTER size_t i;

				/* Traverse the whole Huffman tree to fill symbol table. */
				treTraverseBYPre(proot, _treCBFHFMFillSymbolTable, 0);

				/* Delete Huffman tree. Tree is used to generate table. Drop it directly after generating. */
				treFreeBY(&proot);
				
				/* Sort symbol table by its frequency if possible, so that we can retrieve them much faster in the next decoding time. */
				strSortArrayZ(stbl, sizeof(_SMBINF), _treCBFHFMCompareSymbolFreq, false);
				
				/* Convert symbol table. */
				if (NULL != (otbl = strCreateArrayZ(strLevelArrayZ(stbl), sizeof(HFM_SYMBOL))))
					for (i = 0, ptbl = (P_HFM_SYMBOL)otbl->pdata; i[(_P_SMBINF)stbl->pdata].freq && i < _SMB_TBL_LEN; ++i)
						*(ptbl++) = i[(_P_SMBINF)stbl->pdata].Symbol; /* Copy a structure once a time. */
				else
				{
					strDeleteArrayZ(stbl);
					return NULL;
				}
				
				/* Resize output table. */
				strResizeArrayZ(otbl, i, sizeof(HFM_SYMBOL));
			}
			strDeleteArrayZ(stbl); /* Delete the original large table. */
		}	
	}
	return otbl;
}

/* Function name: treHuffmanEncode
 * Description:   Huffman encoding algorithm.
 * Parameters:
 *     ptable Input a pointer to a symbol table.
 *            Call function treCreateHuffmanTable to generate a symbol table.
 *            Each element in the array that ptable pointed is a HFM_SYMBOL structure.
 *        str The buffer you want to encode.
 *        num Number of elements in the buffer. The unit of num is sizeof(char).
 * Return value:  Pointer to a new created bit stream. This bit stream stores the encoded string.
 *                If any error occurred during encoding, function would be interrupted and return a NULL pointer.
 * Tip:           Symbol table is important for decoding.
 *                You may get a symbol table after invoking function treCreateHuffmanTable by transferring
 *                the same buffer str and its length of treHuffmanEncode into function treCreateHuffmanTable.
 *                This function can encode the sub string but uses the symbol table of a whole string.
 * Usage:         <test.c>
 *                #include <stdio.h>
 *                #include <string.h>
 *                #include "svtree.h"
 *                #define STR1 "This is a test, and that is another test."
 *                #define STR2 "This" // A sub string from STR1.
 *                int main() { // Use strlen(STR1) + 1) to ensure that '\0' has been encoded.
 *                    P_ARRAY_Z   pt = treCreateHuffmanTable(STR1, strlen(STR1) + 1); // Get a symbol table.
 *                    P_BITSTREAM pb = treHuffmanEncode(pt, STR2, strlen(STR2) + 1); // Use the same symbol to encode STR2.
 *                    P_ARRAY_Z   pa = treHuffmanDecode(pt, pb); // Decode from encoded bit stream.
 *                    printf("%s\n", (char *)pa->pdata); // Print This\0
 *                    strDeleteArrayZ(pa); strDeleteBitStream(pb);
 *                    strDeleteArrayZ(pt); return 0;
 *                }
 */
P_BITSTREAM treHuffmanEncode(P_ARRAY_Z ptable, const char * str, size_t num)
{
	if (SV_ASSERT(NULL != str && 0 != num && NULL != ptable))
	{	/* Both buffer and its length are not empty. */
		REGISTER P_ARRAY_Z pltbl = strCreateArrayZ(_SMB_TBL_LEN, sizeof(_SMBINF));
		/* Cannot create large table. */
		if (NULL != pltbl)
		{
			REGISTER P_BITSTREAM pbstm = strCreateBitStream();
			if (NULL != pbstm)
			{
				REGISTER size_t i, j, k, l, m;
				REGISTER P_HFM_SYMBOL pstbl;
				REGISTER _P_SMBINF psi;
				
				/* Expand symbol table. */
				for (i = 0, k = strLevelArrayZ(ptable); i < k; ++i)
				{
					pstbl = (P_HFM_SYMBOL)strLocateItemArrayZ(ptable, sizeof(HFM_SYMBOL), i);
					psi   = (_P_SMBINF)strLocateItemArrayZ(pltbl, sizeof(_SMBINF), (size_t)pstbl->name);
					psi->Symbol = *pstbl;
				}
				
				/* Compress. */
				for (i = 0, k = num; i < k; ++i)
				{
					psi = (_P_SMBINF)strLocateItemArrayZ(pltbl, sizeof(_SMBINF), (UCHART)str[i]);
					/* Fill bit stream. */
					for (j = 1, l = psi->Symbol.bits, m = psi->Symbol.sgnb; j <= l; ++j)
						strBitStreamAdd(pbstm, ((size_t)1 << (l - j)) & m);
				}
				
				/* Delete the large table after use. */
				strDeleteArrayZ(pltbl);
				return pbstm;
			}
		}
	}
	return NULL; /* Cannot find appropriate symbol table. */
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _treHFMRebuildHuffmanTree
 * Description:   This function is used to build a Huffman tree from a given symbol table.
 * Parameter:
 *      stbl Pointer to a sized array for symbol table.
 * Return value:  Pointer to the root node of a new created binary tree.
 * Tip:           You need to free binary tree after decoding.
 */
P_TNODE_BY _treHFMRebuildHuffmanTree(P_ARRAY_Z stbl)
{
	_HFMNOD hfmnode;
	P_TNODE_BY proot;
	REGISTER size_t i, j, k;
	REGISTER P_HFM_SYMBOL psmb;
	REGISTER P_TNODE_BY pnode, pnew;
	
	memset(&hfmnode, 0, sizeof(_HFMNOD));

	/* Create a root node. */
	if (NULL == (pnode = proot = strCreateNodeD(&hfmnode, sizeof(_HFMNOD))))
		return NULL; /* Allocation failure. */

	/* Scan symbol table. */
	for (i = 0; i < stbl->num; ++i)
	{
		psmb = (P_HFM_SYMBOL)strLocateItemArrayZ(stbl, sizeof(HFM_SYMBOL), i);
		for (j = 1; j <= psmb->bits; ++j)
		{
			if (j == psmb->bits) /* Searching reaches at leaf node. */
				hfmnode.NodeData.psb = psmb;
			else
				hfmnode.NodeData.sbfreq = 0;
			hfmnode.parent = pnode;

			k = (size_t)BOOLIZE(((size_t)1 << (psmb->bits - j)) & psmb->sgnb);
			if (NULL != pnode->ppnode[k])
				pnew = pnode->ppnode[k];
			else
			{
				if (NULL == (pnew = strCreateNodeD(&hfmnode, sizeof(_HFMNOD))))
					goto Lbl_Building_Failed; /* Allocation failure. */

				pnode->ppnode[k] = pnew;
			}

			pnode = pnew;
		}
		pnode = proot;
	}
	return proot;

Lbl_Building_Failed:
	treFreeBY(&proot);
	return NULL;
}

/* Function name: treHuffmanDecode
 * Description:   Huffman decoding algorithm.
 * Parameters:
 *     ptable Pointer to a symbol table which is used to decode.
 *            Each element in the array that ptable pointed is a HFM_SYMBOL structure.
 *      pbstm The encoded bit stream you want to decode.
 * Return value:  Pointer to a new created sized array. This array stores the decoded character string.
 *                If any error occurred during decoding, function would be interrupted and return NULL.
 * Caution:       Parameter ptable must be allocated first.
 * Tip:           You could get a symbol table after invoking function treCreateHuffmanTable by the same string you want to encode as a parameter.
 *                You may either get a bit stream as the parameter of this function to decode from the return value of function treHuffmanEncode.
 *                Please refer to function treHuffmanEncode for more details of usages in advance.
 */
P_ARRAY_Z treHuffmanDecode(P_ARRAY_Z ptable, P_BITSTREAM pbstm)
{
	if (SV_ASSERT(NULL != pbstm && NULL != ptable && strLevelArrayZ(ptable) > 0))
	{
		P_ARRAY_Z parrzo = strCreateArrayZ(BUFSIZ, sizeof(char)); /* Output array pointer. */
		if (NULL != parrzo)
		{
			REGISTER size_t i = 0, j = 0;
			P_TNODE_BY proot, pnode;

			if (NULL == (pnode = proot = _treHFMRebuildHuffmanTree(ptable)))
				goto Lbl_Decoding_Failure;
			for ( ;; )
			{
				if (NULL != pnode)
				{
					if (NULL == pnode->ppnode[LEFT] && NULL == pnode->ppnode[RIGHT]) /* Searching reaches at a leaf node. */
					{
						if (i >= strLevelArrayZ(parrzo))
						{	/* Increase the length of bit stream. */
							if (NULL == strResizeBufferedArrayZ(parrzo, sizeof(char), +BUFSIZ))
								goto Lbl_Decoding_Failure;
						}
						/* Assign symbol to bit stream. */
						parrzo->pdata[i] = ((_P_HFMNOD)pnode->pdata)->NodeData.psb->name;
						pnode = proot;
						++i;
						continue;
					}

					if (j >= (strLevelArrayZ(&pbstm->arrz) - 1) * BITSTREAM_BLOCK_BIT + pbstm->nbil)
						break;

					if (strBitStreamLocate(pbstm, j++))
						pnode = pnode->ppnode[RIGHT];
					else
						pnode = pnode->ppnode[LEFT];
				}
				else
				{
					treFreeBY(&proot);
					goto Lbl_Decoding_Failure; /* Can not find symbol. */
				}
			}

			if (NULL == strResizeArrayZ(parrzo, i, sizeof(char)))
			{
				if (NULL != parrzo)
					strDeleteArrayZ(parrzo);

				parrzo = NULL; /* Can not resize bit stream. */
			}

			treFreeBY(&proot);
			return parrzo;

	Lbl_Decoding_Failure:
			strDeleteArrayZ(parrzo);
		}
	}
	return NULL; /* No symbol table. */
}


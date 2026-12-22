/*
 * Name:        svmisc.c
 * Description: Miscellaneous data structures.
 * Author:      cosh.cage#hotmail.com
 * File ID:     0306170948D1222261614L01130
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

#include <stdio.h>  /* Use macro BUFSIZ, function printf. */
#include <stdlib.h> /* Use function malloc, free. */
#include <string.h> /* Use function memcpy, memmove. */
#include "svstring.h"

/* Function name: svPrintVersion
 * Description:   Print library version.
 * Parameter:     N/A.
 * Return value:  N/A.
 */
void svPrintVersion(void)
{
	printf("StoneValley %s\n", SV_LIB_VER);
	printf("%s\n", "Copyright (C) 2017-2026 John Cage.");
	printf("%s\n", "This is free software; see the source for copying conditions.");
	printf("%s\n", "There is NO warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.");
}

/* Function name: stdiv
 * Description:   Compute a quotient that truncates toward 0 and the corresponding remainder.
 * Parameters:
 *  numerator Numerator.
 *denominator Denominator.
 * Return value:  A stdiv_t structure which contains the result.
 */
stdiv_t stdiv(size_t numerator, size_t denominator)
{
	stdiv_t result;
	/* May your compiler optimize division of these two following codes into one instruction. */
	result.quot = numerator / denominator;
	result.rem  = numerator % denominator;
	return result;
}

/* Function name: svSwap
 * Description:   Swap contents of two memory blocks.
 * Parameters:
 *      pleft Pointer to the left block you want to swap with the right block.
 *      ptemp Pointer to a temporary buffer which has a size that equals to parameter size.
 *            (*) Users shall manage this temporary buffer manually in the caller function.
 *     pright Pointer to the right block you want to swap with the left block.
 *       size Size of memory that pleft, ptemp and pright pointed.
 * Return value:  N/A.
 * Caution:       Length of each memory that pleft, ptemp, and pright pointed shall be in the same size.
 *                (*) Memory blocks that pleft, ptemp and pright pointed shall not overlap.
 */
void svSwap(void * pleft, void * ptemp, void * pright, size_t size)
{	/* Swap two elements. */
	memmove(ptemp,  pleft, size);
	memmove(pleft, pright, size);
	memmove(pright, ptemp, size);
}

/* Embed some callbacks for convenience hereinafter.
 * However, usage-wise convenience may kill running efficiency without inline them.
 * Use them as you need by making up your own mind.
 */

/* Function name: svCBFCompareSizeTInteger
 * Description:   This function is used to compare two size_t integers.
 * Parameters:
 *         px Pointer to a size_t integer.
 *         py Pointer to another size_t integer.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFCompareSizeTInteger(const void * px, const void * py)
{
	if (*(size_t *)px > *(size_t *)py) return CBF_CMP_GT;
	if (*(size_t *)px < *(size_t *)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: svCBFComparePtrdiffTInteger
 * Description:   This function is used to compare two ptrdiff_t integers.
 * Parameters:
 *         px Pointer to a ptrdiff_t integer.
 *         py Pointer to another ptrdiff_t integer.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFComparePtrdiffTInteger(const void * px, const void * py)
{
	if (*(ptrdiff_t *)px > *(ptrdiff_t *)py) return CBF_CMP_GT;
	if (*(ptrdiff_t *)px < *(ptrdiff_t *)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: svCBFCompareUnsignedInteger
 * Description:   This function is used to compare two unsigned integers.
 * Parameters:
 *         px Pointer to an unsigned integer.
 *         py Pointer to another unsigned integer.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFCompareUnsignedInteger(const void * px, const void * py)
{
	if (*(unsigned int *)px > *(unsigned int *)py) return CBF_CMP_GT;
	if (*(unsigned int *)px < *(unsigned int *)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: svCBFCompareSignedInteger
 * Description:   This function is used to compare two signed integers.
 * Parameters:
 *         px Pointer to a signed integer.
 *         py Pointer to another signed integer.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFCompareSignedInteger(const void * px, const void * py)
{
	if (*(signed int *)px > *(signed int *)py) return CBF_CMP_GT;
	if (*(signed int *)px < *(signed int *)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: svCBFCompareUnsignedCharacter
 * Description:   This function is used to compare two unsigned characters.
 * Parameters:
 *         px Pointer to an unsigned character.
 *         py Pointer to another unsigned character.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFCompareUnsignedCharacter(const void * px, const void * py)
{
	if (*(PUCHAR)px > *(PUCHAR)py) return CBF_CMP_GT;
	if (*(PUCHAR)px < *(PUCHAR)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Function name: svCBFCompareSignedCharacter
 * Description:   This function is used to compare two signed characters.
 * Parameters:
 *         px Pointer to a signed character.
 *         py Pointer to another signed character.
 * Return value:  The same value as callback comparison function returns.
 *                Please refer to the prototype of CBF_COMPARE at svdef.h.
 * Tip:           This function is provided as one of a sort of comparison functions for this library.  
 */
int svCBFCompareSignedCharacter(const void * px, const void * py)
{
	if (*(signed char *)px > *(signed char *)py) return CBF_CMP_GT;
	if (*(signed char *)px < *(signed char *)py) return CBF_CMP_LT;
	return CBF_CMP_EQUAL;
}

/* Functions for bit streams. */

/* Function name: strInitBitStream
 * Description:   Initialize a bit stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate with.
 * Return value:  Pointer to the buffer of the bit stream.
 *                NULL indicates that initialization failed.
 * Caution:       Address of pbstm Must Be Allocated first.
 */
void * strInitBitStream(P_BITSTREAM pbstm)
{
	strInitArrayZ(&pbstm->arrz, 1, sizeof(bitstream_block_t));
	pbstm->nbil = 0;
	return pbstm->arrz.pdata;
}

/* Function name: strFreeBitStream
 * Description:   Retract the buffer of bit stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  N/A.
 * Caution:       Address of pbstm Must Be Allocated first.
 */
void strFreeBitStream(P_BITSTREAM pbstm)
{
	strFreeArrayZ(&pbstm->arrz);
	pbstm->nbil = 0;
}

/* Function name: strCreateBitStream
 * Description:   Create a bit stream.
 * Parameter:     N/A.
 * Return value:  Pointer to the new created bit stream.
 *                NULL indicates that bit stream creation failed.
 */
P_BITSTREAM strCreateBitStream(void)
{
	REGISTER P_BITSTREAM pbstm = (P_BITSTREAM) malloc(sizeof(BITSTREAM));
	if (NULL != pbstm)
	{
		if (NULL == strInitBitStream(pbstm))
		{	/* Allocation failure. */
			free(pbstm);
			pbstm = NULL;
		}
	}
	return pbstm;
}

/* Function name: strDeleteBitStream
 * Description:   Retract a bit stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  N/A.
 * Caution:       Address of pbstm Must Be Allocated by function strCreateBitStream first.
 */
void strDeleteBitStream(P_BITSTREAM pbstm)
{
	strFreeBitStream(pbstm);
	free(pbstm);
}

/* Function name: strCopyBitStream
 * Description:   Copy a bit stream from source to destination.
 * Parameters:
 *      pdest Pointer to the destination stream.
 *       psrc Pointer to the source stream whose content is to be copied from.
 * Return value:  pdest->arrz.pdata
 *                If function returned NULL, it indicates a duplicating failure.
 * Caution:       After calling, the size of pdest->arrz equaled to the size of psrc->arrz.
 *                Address of pdest and psrc Must Be Allocated first.
 *                Destination and source shall not overlap.
 */
void * strCopyBitStream(P_BITSTREAM pdest, P_BITSTREAM psrc)
{
	if (strLevelArrayZ(&pdest->arrz) != strLevelArrayZ(&psrc->arrz))
	{
		if (NULL != strResizeArrayZ(&pdest->arrz, strLevelArrayZ(&psrc->arrz), sizeof(bitstream_block_t))) /* Balance buffer length. */
		{
			if (NULL != strCopyArrayZ(&pdest->arrz, &psrc->arrz, sizeof(bitstream_block_t)))
			{
				pdest->nbil = psrc->nbil;
				return pdest->arrz.pdata;
			}
		}
	}
	else
	{
		if (NULL != strCopyArrayZ(&pdest->arrz, &psrc->arrz, sizeof(bitstream_block_t)))
		{
			pdest->nbil = psrc->nbil;
			return pdest->arrz.pdata;
		}
	}
	pdest->nbil = 0;
	return NULL;
}

/* Function name: strCreateCopyBitStream
 * Description:   Make a copy of a bit stream from source.
 * Parameter:
 *      psrc Pointer to the source stream whose content is to be copied from.
 * Return value:  A new pointer to a bit stream that is identical to psrc.
 *                If function returned NULL, it indicates a duplicating failure.
 * Caution:       Address of psrc Must Be Allocated first.
 */
P_BITSTREAM strCreateCopyBitStream(P_BITSTREAM psrc)
{
	REGISTER P_BITSTREAM prtn = (P_BITSTREAM) malloc(sizeof(BITSTREAM));
	if (NULL != prtn)
	{
		REGISTER size_t sn = strLevelArrayZ(&psrc->arrz);
		prtn->nbil = 0;
		if (NULL == strInitArrayZ(&prtn->arrz, sn, sizeof(bitstream_block_t)))
		{	/* Allocation failure. */
			free(prtn);
			prtn = NULL;
		}
		else
		{
			memcpy(prtn->arrz.pdata, psrc->arrz.pdata, sn * sizeof(bitstream_block_t));
			prtn->nbil = psrc->nbil;
		}
	}
	return prtn;
}

/* Function name: strBitStreamIsEmpty_O
 * Description:   Test a bit stream. Check Whether the bit stream is empty or not.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  true  indicates that the bit stream is empty.
 *                false indicates that the bit stream is NOT empty.
 * Caution:       Address of pbstm Must Be Allocated first.
 * Tip:           A macro version of this function named strBitStreamIsEmpty_M is available.
 */
bool strBitStreamIsEmpty_O(P_BITSTREAM pbstm)
{
	return strLevelArrayZ(&pbstm->arrz) <= 1 && 0 == pbstm->nbil;
}

/* Function name: strBitStreamPush
 * Description:   Push a bit onto the start of the stream.
 * Parameters:
 *      pbstm Pointer to the bit stream you want to operate on.
 *      value A bit value you are about to push.
 * Return value:  true  indicates that no error has been occurred.
 *                false indicates that error occurred while pushing a bit onto the stream.
 * Caution:       Address of pbstm Must Be Allocated first.
 */
bool strBitStreamPush(P_BITSTREAM pbstm, bool value)
{
	REGISTER size_t i;
	
	if (++pbstm->nbil > BITSTREAM_BLOCK_BIT)
	{
		if (NULL == strResizeArrayZ(&pbstm->arrz, strLevelArrayZ(&pbstm->arrz) + 1, sizeof(bitstream_block_t)))
		{
			--pbstm->nbil; /* Decrease bit number. */
			return false;  /* Allocation failure. */
		}
		pbstm->nbil = 1;
	}
	
	for (i = strLevelArrayZ(&pbstm->arrz) - 1; i > 0; --i)
	{	/* Right shift 1. */
		BITSTREAM_BLOCK(pbstm)[i] >>= 1;
		
		/* Promote the least significant bit in the previous block. */
		if (0x1 & BITSTREAM_BLOCK(pbstm)[i - 1])
			BITSTREAM_BLOCK(pbstm)[i] |= ((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - 1));
	}
	
	BITSTREAM_BLOCK(pbstm)[0] >>= 1;
	
	if (value) /* Alter the most significant bit of the first block. */
		BITSTREAM_BLOCK(pbstm)[0] |= ((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - 1));
	
	return true;
}

/* Function name: strBitStreamPop
 * Description:   Pop a bit from the start of the stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  Popped bit, converted to bool. valued true or false.
 * Caution:       Use this function on a bit stream which is not empty.
 *                Address of pbstm Must Be Allocated first.
 * Tip:           Use function strBitStreamIsEmpty first to check whether the bit stream is empty.
 */
bool strBitStreamPop(P_BITSTREAM pbstm)
{
	REGISTER bool   r = BOOLIZE(((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - 1)) & BITSTREAM_BLOCK(pbstm)[0]);
	REGISTER size_t n = strLevelArrayZ(&pbstm->arrz);
	REGISTER size_t i, j = n >= 1 ? n - 1 : 0;
	
	for (i = 0; i < j; ++i)
	{	/* Left shift 1. */
		BITSTREAM_BLOCK(pbstm)[i] <<= 1;
		
		/* Descend the most significant bit in the next block onto the current block. */
		if (((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - 1)) & BITSTREAM_BLOCK(pbstm)[i + 1])
			++BITSTREAM_BLOCK(pbstm)[i];
	}
	
	BITSTREAM_BLOCK(pbstm)[j] <<= 1;
	
	/* Decrease stream length. */
	if (0 == --pbstm->nbil)
	{
		if (n > 1)
		{
			strResizeArrayZ(&pbstm->arrz, n - 1, sizeof(bitstream_block_t));
			pbstm->nbil = BITSTREAM_BLOCK_BIT;
		}
	}
	
	return r;
}

/* Function name: strBitStreamAdd
 * Description:   Add a bit to the end of the stream.
 * Parameters:
 *      pbstm Pointer to the bit stream you want to operate on.
 *      value A bit value you are about to add.
 * Return value:  true  indicates that no error has been occurred.
 *                false indicates that error occurred while adding a bit to the stream.
 * Caution:       Address of pbstm Must Be Allocated first.
 */
bool strBitStreamAdd(P_BITSTREAM pbstm, bool value)
{
	REGISTER size_t j;
	REGISTER bitstream_block_t * pt;
	
	if (++pbstm->nbil > BITSTREAM_BLOCK_BIT)
	{	/* Need to reallocate. */
		if (NULL == strResizeArrayZ(&pbstm->arrz, strLevelArrayZ(&pbstm->arrz) + 1, sizeof(bitstream_block_t)))
		{
			--pbstm->nbil; /* Decrease bit number. */
			return false;  /* Allocation failure. */
		}
		pbstm->nbil = 1; /* Reset the number of bits in the last block. */
	}
	
	j = BITSTREAM_BLOCK_BIT - pbstm->nbil;
	pt = &(BITSTREAM_BLOCK(pbstm)[strLevelArrayZ(&pbstm->arrz) - 1]);
	
	*pt = (bitstream_block_t)
	(
		value ?
		(*pt | ((bitstream_block_t)  0x1  << j)) : /* Pad 1. */
		(*pt & ((bitstream_block_t)(BITSTREAM_BLOCK_MAX - (bitstream_block_t)1) << j)) /* Pad 0. */
	);
	
	return true;
}

/* Function name: strBitStreamExtract
 * Description:   Extract a bit from the end of the stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  Extracted bit, converted to bool, valued true or false.
 * Caution:       Use this function on a bit stream that is not empty.
 *                Address of pbstm Must Be Allocated first.
 * Tip:           Use function strBitStreamIsEmpty firstly to check whether the bit stream is empty.
 */
bool strBitStreamExtract(P_BITSTREAM pbstm)
{
	REGISTER size_t n = strLevelArrayZ(&pbstm->arrz);
	REGISTER bool   r = BOOLIZE
	(
		BITSTREAM_BLOCK(pbstm)[n - 1] &
		((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - pbstm->nbil))
	);
	
	if (--pbstm->nbil < 1)
	{	/* Need to reallocate. */
		if (n > 1)
		{
			if (NULL != strResizeArrayZ(&pbstm->arrz, n - 1, sizeof(bitstream_block_t)))
				pbstm->nbil = BITSTREAM_BLOCK_BIT;
		}
	}
	
	return r;
}

/* Function name: strBitStreamLocate
 * Description:   Locate a bit in the stream by given index.
 * Parameters:
 *      pbstm Pointer to the bit stream you want to operate on.
 *      index Index value to be evaluated. Index starts from 0.
 * Return value:  true or false reflects the exact bit by given index.
 * Caution:       Address of pbstm Must Be Allocated first.
 *                If index exceeded the range, function would always return false.
 */
bool strBitStreamLocate(P_BITSTREAM pbstm, size_t index)
{
	if (SV_ASSERT(index < (strLevelArrayZ(&pbstm->arrz) - 1) * BITSTREAM_BLOCK_BIT + pbstm->nbil))
	{
		stdiv_t st = stdiv(index, BITSTREAM_BLOCK_BIT);
		return BOOLIZE(BITSTREAM_BLOCK(pbstm)[st.quot] & ((bitstream_block_t) 0x1 << (BITSTREAM_BLOCK_BIT - st.rem - 1)));
	}
	return false;
}

/* Function name: strBitStreamReverse
 * Description:   Reverse bits in a bit stream.
 * Parameter:
 *     pbstm Pointer to the bit stream you want to operate on.
 * Return value:  N/A.
 * Caution:       Used only if the bit stream is not empty.
 *                Address of pbstm Must Be Allocated first.
 * Tip:           Use function strBitStreamIsEmpty first to check whether the bit stream is empty.
 *                Use this function to calculate bitwise not to pbstm.
 */
void strBitStreamReverse(P_BITSTREAM pbstm)
{
	REGISTER size_t n = strLevelArrayZ(&pbstm->arrz);
	REGISTER size_t i, j = 0 == pbstm->nbil ? n - 1 : n;
	for (i = 0; i < j; ++i) BITSTREAM_BLOCK(pbstm)[i] = ~BITSTREAM_BLOCK(pbstm)[i];
}

/* Due to some reasons that this library could
 * be used in a variety number of environments,
 * we need to implement our own Quick Sort and Binary Search algorithm.
 * These following functions originated from two books:
 * The Standard C Library and Data Structures and Algorithm Analysis in C.
 * (With ISBNs of "ISBN 978-0-201-49840-0" and "ISBN 978-0-131-31509-9")
 * Authors of these two books are P.J. Plauger and Mark Allen Weiss.
 * And of course thanks for their ideas and codes! :)
 */

/* Function name: svCountingSortCharacterString
 * Description:   Counting sort algorithm for character string.
 * Parameters:
 *      pdest Pointer to a buffer which has the same length to pbase as num to store the sorting result.
 *      pbase Pointer to the first character of the string to be sorted.
 *        num Number of characters in both pdest and pbase pointed strings.
 * Return value:  N/A.
 * Caution:       Buffer of pdest and pbase pointed shall never overlap.
 *                Counting sort is stable.
 * Tip:           The time complexity of counting sort is O(n) which should outperform most other sorting algorithms.
 * Usage:         <test.c>
 *                #include <stdio.h>
 *                #include <string.h>
 *                #include "svstring.h"
 *                int main() {
 *                    char a[] = "skafgdhjsagfdjas";
 *                    char d[] = "                ";
 *                    svCountingSortCharacterString(d, a, sizeof(a) - sizeof(a[0]));
 *                    memcpy(a, d, sizeof(a) - sizeof(a[0]));
 *                    printf("%s\n", a);
 *                    return 0;
 *                }
 */
void svCountingSortCharacterString(char * pdest, char * pbase, size_t num)
{
	const size_t k = (size_t)UCHAR_MAX + 1;
	if (pdest + num <= pbase || pdest >= pbase + num)
	{
		REGISTER size_t i;
		UCHART cnt[k];
		
		memset(cnt, 0, sizeof(cnt));
		
		for (i = 0; i < num; ++i)
			++cnt[(UCHART)pbase[i]];
			
		for (i = 1; i < k; ++i)
			cnt[i] += cnt[i - 1];
		
		for (i = num; i > 0; --i)
			pdest[--cnt[(UCHART)pbase[i - 1]]] = pbase[i - 1];
	}
}

/* Function name: svShellSort
 * Description:   Shell sort algorithm.
 * Parameters:
 *      pbase Pointer to the first object of the array to be sorted.
 *      ptemp Pointer to a temporary buffer whose size equals to each size of the element in the array that pbase pointed.
 *            Users shall manage this buffer manually while coping with its caller.
 *        num Number of elements in the array.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 * Return value:  N/A.
 * Caution:       Shell sort is not stable.
 */
void svShellSort(void * pbase, void * ptemp, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER size_t g, gap;
	/* Use Marcin Ciura's gap sequence. */
	size_t gaps[] = { 701, 301, 132, 57, 23, 10, 4, 1 };
	for (g = 0; g < (const size_t) (sizeof(gaps) / sizeof(gaps[0])); ++g)
	{
		REGISTER size_t i, j, k;
		gap = gaps[g];
		for (i = gap; i < num; ++i)
		{
			memcpy(ptemp, (PUCHAR)pbase + i * size, size);
			for (j = i; (k = (j - gap) * size, j >= gap) && cbfcmp((PUCHAR)pbase + k, ptemp) > 0; j -= gap)
				memcpy((PUCHAR)pbase + j * size, (PUCHAR)pbase + k, size);
			memcpy((PUCHAR)pbase + j * size, ptemp, size);
		}
	}
}

#define _CUTOFF 6 /* This macro is used by function svQuickSort. */

/* Function name: svQuickSort
 * Description:   Quick sort algorithm.
 * Parameters:
 *      pbase Pointer to the first object of the array to be sorted.
 *        num Number of elements in the array.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 * Return value:  If sorting succeeded, this function would return the same pointer to pbase,
 *                otherwise, this function would return NULL.
 * Caution:       Quick sort is not stable.
 * Tip:           The complexity of quick sort flows between O(n^2) and O(n*log n),
 *                however median of three partitioning and Hoare's method reduces O(n^2) upmost complexity in a greater extent.
 */
void * svQuickSort(void * pbase, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	PUCHAR ptemp = NULL;
	UCHART tmpbuf[BUFSIZ];
	ptemp = size <= BUFSIZ ? tmpbuf : (PUCHAR) malloc(size);
	if (NULL != ptemp)
	{
		struct { size_t l; size_t r; } rawstk[CHAR_BIT * sizeof(size_t)], * pstk = rawstk + 1;
		REGISTER size_t l, r;
		REGISTER PUCHAR pa;
		REGISTER size_t i;
		/* Initialize parameter stack. */
		rawstk[0].l = 0;
		rawstk[0].r = num - 1;
	Lbl_Recurse:
		/* Pop parameters from stack. */
		--pstk;
		l = pstk->l;
		r = pstk->r;
		/* Assign new index value. */
		i = r - l + 1;
		pa = (PUCHAR) pbase + size * l;
		if (l + _CUTOFF > r)
			svShellSort(pa, ptemp, i, size, cbfcmp);
		else
		{
			REGISTER PUCHAR pb = (PUCHAR) pbase + size * ((l + r) >> 1);
			REGISTER PUCHAR pc = (PUCHAR) pbase + size * r;
			REGISTER PUCHAR pd = pc - size;
			if (cbfcmp(pa, pb) > 0)
				svSwap(pa, ptemp, pb, size);
			if (cbfcmp(pa, pc) > 0)
				svSwap(pa, ptemp, pc, size);
			if (cbfcmp(pb, pc) > 0)
				svSwap(pb, ptemp, pc, size);
			svSwap(pb, ptemp, pd, size);
			for (i = l, pb = pd;; )
			{
				while (cbfcmp((++i, pa += size), pd) < 0);
				while (cbfcmp(pb -= size, pd) > 0);
				if (pa < pb)
					svSwap(pa, ptemp, pb, size);
				else
					break;
			}
			svSwap(pa, ptemp, pd, size);
			/* Push parameters onto stack. */
			pstk->l = i + 1;
			pstk->r = r;
			++pstk;
			pstk->l = l;
			pstk->r = i - 1;
			++pstk;
		}
		if (rawstk != pstk)
			goto Lbl_Recurse;
		if (tmpbuf != ptemp)
			free(ptemp);
		return pbase;
	}
	return NULL; /* Allocation failure. */
}

#undef _CUTOFF

/* Function name: svMergeSort
 * Description:   Merge sort algorithm.
 * Parameters:
 *      pbase Pointer to the first object of the array to be sorted.
 *        num Number of elements in the array.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 * Return value:  If sorting succeeded, this function would return the same pointer as pbase pointed,
 *                otherwise, this function would return NULL.
 * Caution:       Merge sort is stable.
 * Tip:           Merge sort takes O(2*n) space complexity and O(n*log n) time complexity constantly.
 */
void * svMergeSort(void * pbase, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	REGISTER size_t i, j;
	REGISTER PUCHAR pl = (PUCHAR) pbase;
	REGISTER PUCHAR pr = (PUCHAR) malloc(num * size);

	if (NULL == pr)
		return NULL; /* Allocation failure. */

	for (i = 1; i < num; i <<= 1)
	{
		for (j = 0; j < num; j += (i << 1))
		{
			REGISTER size_t t, k, a, b, x, y;

			a = k = j;
			t = j + i;
			b = x = t < num ? t : num;
			t = j + (i << 1);
			y = t < num ? t : num;

			while (a < x && b < y)
				memcpy(pr + k++ * size, cbfcmp(pl + a * size, pl + b * size) < 0 ? pl + a++ * size : pl + b++ * size, size);

			while (a < x)
				memcpy(pr + k++ * size, pl + a++ * size, size);

			while (b < y)
				memcpy(pr + k++ * size, pl + b++ * size, size);
		}
		/* Swap pl and pr. */
		{
			REGISTER PUCHAR pt;
			pt = pl;
			pl = pr;
			pr = pt;
		}
	}
	
	if (pl != pbase)
	{
		memcpy(pbase, pl, num * size);
		pr = pl;
	}
	
	free(pr);
	
	return pbase;
}

/* Function name: svHeapSort
 * Description:   Heap sort algorithm.
 * Parameters:
 *      pbase Pointer to the first object of the array to be sorted.
 *        num Number of elements in the array.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 * Return value:  If sorting succeeded, this function would return the same pointer as pbase,
 *                otherwise, this function would return NULL.
 * Caution:       Heap sort is not stable.
 * Tip:           Heap sort gives us a constant complexity of O(1) space and O(n*log n) time.
 *                However heap sort runs slower than quick sort in practice for a possible same buffer.
 */
void * svHeapSort(void * pbase, size_t num, size_t size, CBF_COMPARE cbfcmp)
{	
	REGISTER size_t i, k, n = num, m = n >> 1;
	REGISTER PUCHAR px = (PUCHAR)pbase, py, p;
	REGISTER size_t l, r;

	REGISTER PUCHAR ptemp = NULL;
	UCHART tmpbuf[BUFSIZ];
	ptemp = size <= BUFSIZ ? tmpbuf : (PUCHAR) malloc(size);

	if (NULL == ptemp)
		return NULL; /* Allocation failure. */

	/* Heapify. */
	for (i = m; i > 0; --i)
	{
		k = i - 1;
		while (k < m)
		{
			l = (k << 1) + 1;
			r = l + 1;

			p = px + size * l;
			if (r < n && cbfcmp(px + size * r, p) > 0)
			{
				l = r;
				p = px + size * l;
			}

			py = px + size * k;
			if (cbfcmp(py, p) >= 0)
				break;

			svSwap(py, ptemp, p, size);
			k = l;
		}
	}

	for (i = n - 1; i > 0; --i)
	{
		svSwap(px, ptemp, px + size * i, size);
		m = i >> 1;
		k = 0;
		while (k < m)
		{
			l = (k << 1) + 1;
			r = l + 1;

			p = px + size * l;
			if (r < i && cbfcmp(px + size * r, p) > 0)
			{
				l = r;
				p = px + size * l;
			}

			py = px + size * k;
			if (cbfcmp(py, p) >= 0)
				break;

			svSwap(py, ptemp, p, size);
			k = l;
		}
	}

	if (tmpbuf != ptemp)
		free(ptemp);
	
	return pbase;
}

/* Function name: svBinarySearch
 * Description:   Generic binary search algorithm.
 * Parameters:
 *       pkey Pointer to the object that serves as a key for searching.
 *      pbase Pointer to the first object of the array to search.
 *        num Number of elements in an array that pointed by base.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            The left pointer of function cbfcmp always points to the key.
 *            The right pointer of function cbfcmp may point to any position in the array.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 * Return value:  A pointer to an entry in the array that matches the searching key.
 *                If this function cannot find key, it will return NULL.
 * Caution:       Binary search must be performed on an ordered array that is sorted increasingly.
 */
void * svBinarySearch(const void * pkey, const void * pbase, size_t num, size_t size, CBF_COMPARE cbfcmp)
{
	if (SV_ASSERT(NULL != pkey && 0 != size && NULL != pbase))
	{	/* Worth searching. */
		REGISTER PUCHAR p = (PUCHAR) pbase;
		REGISTER size_t n = num;
		while (n > 0)
		{
			REGISTER size_t pivot = n >> 1;
			REGISTER PUCHAR q = p + size * pivot;
			REGISTER int r = cbfcmp(pkey, q);
			if (r < 0)
				n = pivot; /* Search below pivot. */
			else if (0 == r)
				return (void *)q; /* Found. */
			else /* Search above pivot. */
			{
				p = q + size;
				n -= pivot + 1;
			}
		}
	}
	return NULL; /* No match. */
}

/* Function name: svBinarySearchDispatch
 * Description:   Binary search a block of consecutive memory by given condition.
 * Parameters:
 *       pkey Pointer to the object that serves as a key for searching.
 *      pbase Pointer to the first object of the array to start search.
 *        num Number of elements in an array that pointed by base.
 *       size Size in bytes of each element in the array.
 *     cbfcmp Pointer to a function that compares two elements.
 *            The left pointer of function cbfcmp always points to the key.
 *            The right pointer of function cbfcmp may point to any position in the array.
 *            Please refer to the type definition CBF_COMPARE in svdef.h.
 *     method An enumeration indicates the method of searching. Refer to enumeration BSearch at svstring.h so that you can find some amenities.
 *            Assume we have an array: [1,2,3,5,5,5,8,9], and pkey points to a key valued 5.
 *            EBS_1ST_GE [1,2,3,5,5,5,8,9]->index:3 // The first value in the array that is great than or equal to key.
 *                        | | | ^ | | | |
 *            EBS_LST_LT [1,2,3,5,5,5,8,9]->index:2 // The last value in the array that is less than key.
 *                        | | ^ | | | | |
 *            EBS_1ST_GT [1,2,3,5,5,5,8,9]->index:6 // The first value in the array that is great than key.
 *                        | | | | | | ^ |
 *            EBS_LST_LE [1,2,3,5,5,5,8,9]->index:5 // The last value in the array that is less than or equal to key.
 *                        | | | | | ^ | |
 *                index:  0 1 2 3 4 5 6 7
 * Return value:  A pointer to an entry in the array that matches the searching key.
 *                If the value of parameter method does not belong to BSearch
 *                or function cannot find the key, function will return NULL.
 * Caution:       Binary search must be performed on an ordered array that is sorted increasingly.
 * Usage:         <test.c>
 *                #include <stdio.h>
 *                #include "svstring.h"
 *                void ValidateNPrint(void * a, void * p, int k) {
 *                    if (NULL != p) printf("%zd\n", svIndexOf(a, p, sizeof k));
 *                    else printf("Can not find %d.\n", k);
 *                }
 *                int main() {
 *                    void * p; int k = 5; int a[] = {1,2,3,5,5,5,8,9};
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_1ST_GE);
 *                    ValidateNPrint(a, p, k); // Prints 3.
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_LST_LT);
 *                    ValidateNPrint(a, p, k); // Prints 2.
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_1ST_GT);
 *                    ValidateNPrint(a, p, k); // Prints 6.
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_LST_LE);
 *                    ValidateNPrint(a, p, k); // Prints 5.
 *                    k = 7;
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_LST_LE);
 *                    ValidateNPrint(a, p, k); // Prints 5.
 *                    k = 10;
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_LST_LE);
 *                    ValidateNPrint(a, p, k); // Prints 7.
 *                    k = 10;
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_1ST_GT);
 *                    ValidateNPrint(a, p, k); // Can not find 10.
 *                    k = 10;
 *                    p = svBinarySearchDispatch(&k, a, sizeof a / sizeof k, sizeof k,
 *                        svCBFCompareSignedInteger, EBS_LST_LE);
 *                    ValidateNPrint(a, p, k); // Prints 7.
 *                    return 0;
 *                }
 */
void * svBinarySearchDispatch(const void * pkey, const void * pbase, size_t num, size_t size, CBF_COMPARE cbfcmp, BSearch method)
{
	REGISTER ptrdiff_t l = -1, m, r = (ptrdiff_t)num, s = (ptrdiff_t)size;
	REGISTER PUCHAR p = (PUCHAR) pbase;

	switch (method)
	{
	case EBS_1ST_GE:
		while (l + 1 < r)
		{
			m = (l + r) >> 1;

			if (cbfcmp(pkey, p + m * s) > 0)
				l = m;
			else
				r = m;
		}
		if ((ptrdiff_t)num == r)
			return NULL; /* Out of range. Cannot find. */
		return p + r * s;
	case EBS_LST_LT:
		while (l + 1 < r)
		{
			m = (l + r) >> 1;

			if (cbfcmp(pkey, p + m * s) > 0)
				l = m;
			else
				r = m;
		}
		if (-1 == l)
			return NULL; /* Out of range. Cannot find. */
		return p + l * s;
	case EBS_1ST_GT:
		while (l + 1 < r)
		{
			m = (l + r) >> 1;

			if (cbfcmp(pkey, p + m * s) >= 0)
				l = m;
			else
				r = m;
		}
		if ((ptrdiff_t)num == r)
			return NULL; /* Out of range. Cannot find. */
		return p + r * s;
	case EBS_LST_LE:
		while (l + 1 < r)
		{
			m = (l + r) >> 1;

			if (cbfcmp(pkey, p + m * s) >= 0)
				l = m;
			else
				r = m;
		}
		if (-1 == l)
			return NULL; /* Out of range. Cannot find. */
		return p + l * s;
	default:
		break;
	}
	return NULL; /* Argument error. */
}

/* Function name: svIndexOf_O
 * Description:   Return the index of an object starting from pbase in a consecutive memory space.
 * Parameters:
 *      pbase Pointer to the starting address.
 *      pitem Pointer to the address of the object to be calculated.
 *       size Size in bytes of each element in the array memory.
 * Return value:  The offset of the item in an array started from 0.
 * Tip:           A macro version of this function named svIndexOf_M is available.
 */
ptrdiff_t svIndexOf_O(const void * pbase, const void * pitem, size_t size)
{
	return (ptrdiff_t) ((ptrdiff_t)pitem - (ptrdiff_t)pbase) / (ptrdiff_t)size;
}

/* Function name: svB5SSearchCharacterString
 * Description:   Find needles in a haystack by Boyer-Moore-Horspool with Bad Needle Fast String (BMHBNFS) matching.
 * Parameters:
 *   haystack Pointer to the text string you want to search.
 *       hlen Length of haystack by chars.
 *     needle Pointer to the pattern you want to find in text.
 *       nlen Length of needle also by chars.
 *      bovlp Input true to search string in an overlapping manner.
 *            For example, to search "aa" in "aaa", function calls its callback 2 times.
 *            Input false to search string in a non-overlapping manner.
 *            For instance, to search "aa" in "aaa", function calls its callback for only 1 time.
 *     cbftvs Pointer to a callback function. Every time cbftvs is called, pitem points to the occurrence of pattern in text.
 *      param Parameter that is used to transfer into callback function.
 * Return value:  The same value as callback function cbftvs returned.
 * Caution:       This function would return CBF_TERMINATE if it encountered allocation failures and errors.
 * Tip:           This function is a partially specialized version for character string matching comparing to strKMPSearchArrayZ and strZSearchArrayZ.
 *                The latter two are generalized versions for string matching who give you a probably worse performance to character strings.
 *                This function provides users a more efficient way to match character strings.
 * Usage:         <test.c>
 *                #include <stdio.h>
 *                #include "svstring.h"
 *                int cbftvs(void * pitem, size_t param) {
 *                    printf("%zu\n", (size_t)pitem - param);
 *                    return CBF_CONTINUE;
 *                }
 *                int main() {
 *                    const char * str = "mississippi";
 *                    svB5SSearchCharacterString(str, 11, "i", 1, false, cbftvs, (size_t)str); // Returns 1 4 7 10.
 *                    return 0;
 *                }
 */
int svB5SSearchCharacterString(const char * haystack, size_t hlen, const char * needle, size_t nlen, bool bovlp, CBF_TRAVERSE cbftvs, size_t param)
{
#define _ALPHABET_SIZE     ((size_t) ((size_t)UCHAR_MAX + 1))
#define _HALF_BUFFER_SIZE  (BUFSIZ >> 1)
#define _STACK_BUFFER_SIZE (_HALF_BUFFER_SIZE < _ALPHABET_SIZE ? _ALPHABET_SIZE : _HALF_BUFFER_SIZE) /* Choose an environmentally dependent size to buffers. */
	if (SV_ASSERT(0 != hlen && 0 != nlen && hlen >= nlen))
	{
		REGISTER size_t i, m = nlen - 1, n = nlen, pos, k;
		REGISTER ptrdiff_t j;
		ptrdiff_t * border;
		size_t      rawstk1[_STACK_BUFFER_SIZE];
		ptrdiff_t   rawstk2[_STACK_BUFFER_SIZE];
		size_t      badchar[_ALPHABET_SIZE];
		size_t *    suffix = n <= _HALF_BUFFER_SIZE ? rawstk1 : (size_t *)malloc(n * sizeof(size_t));
		
		if (NULL == suffix)
			return CBF_TERMINATE; /* Allocation failure. */
		
		if (n <= _STACK_BUFFER_SIZE)
			border = rawstk2;
		else if (NULL == (border = (ptrdiff_t *)malloc(n * sizeof(ptrdiff_t))))
		{
			free(suffix);
			return CBF_TERMINATE; /* Allocation failure. */
		}
		
		/* Build lookup tables. */
		for (i = 0; i < _ALPHABET_SIZE; ++i)
			badchar[i] = n;
		
		for (i = 0; i < m; ++i)
			badchar[(UCHART)needle[i]] = n - i - 1;
		
		border[0] = -1;
		j = -1;
		
		for (i = 1; i < n; ++i)
		{
			while (j >= 0 && needle[i - 1] != needle[j])
				j = border[j];
			border[i] = ++j;
		}
		
		j = border[m];
		suffix[m] = 0;
		
		for (i = n; i > 0; --i)
		{
			k = i - 1;
			
			if (j < 0)
				suffix[k] = n - i;
			else if (needle[j] != needle[k])
				suffix[k] = k - j;
			
			if (j >= 0)
				j = border[j];
		}
		
		if (rawstk2 != border)
			free(border);
		
		pos = 0;
		k = hlen - n;
		
		while (pos <= k) /* Loop through all occurrences */
		{
			j = m;
			while (j >= 0 && needle[j] == haystack[pos + j]) /* Scan from right to left. */
				--j;
			
			if (j < 0) /* Pattern found. */
			{
				if (CBF_CONTINUE != cbftvs((char *)haystack + pos, param))
				{
					if (rawstk1 != suffix)
						free(suffix);
					return CBF_TERMINATE;
				}
				/* Move the past current match to find the next occurrence. */
				pos += (const bool)bovlp ? 1 : n;  /* Set to 1 for overlapping matches, nlen for non overlapping. */
			}
			else
			{
				REGISTER size_t x = badchar[(UCHART)haystack[pos + j]];
				REGISTER size_t y = suffix[j];
				pos += x >= y ? x : y - 1; /* Use the maximum shift which is the most efficient way. */
			}
		}
		if (rawstk1 != suffix)
			free(suffix);
		return CBF_CONTINUE;
	}
	return CBF_TERMINATE;
#undef _STACK_BUFFER_SIZE
#undef _HALF_BUFFER_SIZE
#undef _ALPHABET_SIZE
}


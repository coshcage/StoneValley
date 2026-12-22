/*
 * Name:        svmatrix.c
 * Description: Matrices.
 * Author:      cosh.cage#hotmail.com
 * File ID:     0213191430N1110262255L01844
 * License:     LGPLv3
 * Copyright (C) 2019-2026 John Cage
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
#include <string.h> /* Use function memcpy, memset, memmove. */
#include "svstring.h"

/* Function name: strInitMatrix
 * Description:   Initialize a matrix.
 * Parameters:
 *       pbmx Pointer to a matrix you want to initialize.
 *         ln Number of lines in the matrix.
 *        col Number of columns in the matrix.
 *       size Size of each element in the matrix.
 * Return value:  Pointer to the memory buffer of a matrix.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void * strInitMatrix(P_MATRIX pmtx, size_t ln, size_t col, size_t size)
{
	if (NULL == strInitArrayZ(&pmtx->arrz, ln * col, size))
	{
		pmtx->ln = pmtx->col = 0;
		return NULL; /* Allocation failure. */
	}
	pmtx->ln  = ln;
	pmtx->col = col;
	return pmtx->arrz.pdata;
}

/* Function name: strFreeMatrix_O
 * Description:   Retract a matrix in main memory that is allocated by function strInitMatrix.
 * Parameter:
 *      pmtx Pointer to a matrix you want to release.
 * Return value:  N/A.
 * Caution:       Address of pmtx Must Be Allocated first.
 * Tip:           A macro version of this function named strFreeMatrix_M is available.
 */
void strFreeMatrix_O(P_MATRIX pmtx)
{
	strFreeArrayZ(&pmtx->arrz);
	pmtx->ln = pmtx->col = 0;
}

/* Function name: strCreateMatrix
 * Description:   Create a matrix.
 * Parameters:
 *         ln Number of lines in a matrix.
 *        col Number of columns in a matrix.
 *       size Size of each element in the matrix.
 * Return value:  Pointer to a new created matrix.
 */
P_MATRIX strCreateMatrix(size_t ln, size_t col, size_t size)
{
	REGISTER P_MATRIX pmtx = (P_MATRIX) malloc(sizeof(MATRIX));
	if (NULL != pmtx)
	{
		if (NULL == strInitMatrix(pmtx, ln, col, size))
		{
			free(pmtx);
			pmtx = NULL; /* Allocation failure. */
		}
	}
	return pmtx;
}

/* Function name: strDeleteMatrix_O
 * Description:   Delete a matrix which is allocated by function strCreateMatrix.
 * Parameter:
 *      pmtx Pointer to a matrix you want to defuse.
 * Return value:  N/A.
 * Caution:       Address of pmtx Must Be Allocated first.
 * Tip:           A macro version of this function named strDeleteMatrix_M is available.
 */
void strDeleteMatrix_O(P_MATRIX pmtx)
{
	strFreeMatrix(pmtx);
	free(pmtx);
}

/* Function name: strCopyMatrix
 * Description:   Copy a matrix from source to destination.
 * Parameters:
 *      pdest Pointer to the destination matrix whose content is to be copied.
 *       psrc Pointer to the source of the matrix to copy from.
 *       size Size of each element in both two matrices.
 * Return value:  pdest->arrz.pdata
 *                If function returned NULL, it indicated a duplicating failure.
 * Caution:       After calling, the size of pdest->arrz equaled to the size of psrc->arrz.
 *                Address of pdest and psrc Must Be Allocated first.
 *                (*) The buffer of destination and source shall not overlap.
 */
void * strCopyMatrix(P_MATRIX pdest, P_MATRIX psrc, size_t size)
{
	if (strLevelArrayZ(&pdest->arrz) == strLevelArrayZ(&psrc->arrz)) /* Two matrices have length equivalent buffers respectively. */
	{
		pdest->ln  = psrc->ln;
		pdest->col = psrc->col;
		
		if (pdest->arrz.pdata != psrc->arrz.pdata)
			return strCopyArrayZ(&pdest->arrz, &psrc->arrz, size); /* In case buffers overlapped together. */
		else
			return (void *)pdest->arrz.pdata; /* Two matrices share a same buffer. */
	}
	else
	{
		if (pdest->arrz.pdata != psrc->arrz.pdata)
		{
			if
			(
				NULL !=
				(	/* Destination has not been initialized yet. */
					0 == strLevelArrayZ(&pdest->arrz) && NULL == pdest->arrz.pdata ?
					strInitArrayZ  (&pdest->arrz, strLevelArrayZ(&psrc->arrz), size) :
					strResizeArrayZ(&pdest->arrz, strLevelArrayZ(&psrc->arrz), size)
				)
			)
			{
				pdest->ln  = psrc->ln;
				pdest->col = psrc->col;
				
				return strCopyArrayZ(&pdest->arrz, &psrc->arrz, size); /* In case buffers overlapped together. */
			} /* Failed to resize. The original buffer of pdest will be kept. */
		}
		else /* Two matrices share a same buffer with different sizes of element. */
			return (void *)pdest->arrz.pdata; /* Leave this circumstance alone. */
	}
	return NULL;
}

/* Function name: strCreateCopyMatrix
 * Description:   Make a copy of matrix from a template source.
 * Parameters:
 *       psrc Pointer to the template source matrix to copy from.
 *       size Size of each element in the matrix.
 * Return value:  A pointer to the new copied matrix.
 *                If function returned NULL, it indicated a duplicating failure.
 * Caution:       Address of psrc Must Be Allocated first.
 */
P_MATRIX strCreateCopyMatrix(P_MATRIX psrc, size_t size)
{
	REGISTER P_MATRIX prtn = strCreateMatrix(psrc->ln, psrc->col, size);
	if (NULL != prtn)
		strCopyArrayZ(&prtn->arrz, &psrc->arrz, size);
	return prtn;
}

/* Function name: strResizeMatrix
 * Description:   Resize a matrix.
 * Parameters:
 *       pbmx Pointer to a matrix you want to resize.
 *         ln New number of rows of the matrix.
 *        col New number of columns of the matrix.
 *       size Size of each element in the matrix.
 * Return value:  pmtx->arrz.pdata cast to (void *).
 * Caution:       (*) Function altered row and column number after calling.
 *                If the new column were shorter than the elder one, lines in the matrix would be truncated.
 *                If the new column were larger than the elder one, lines in the matrix would be appended to new position,
 *                (*) and the rest of the data in the matrix would be invalid random values, thus(of which '#' represents random value):
 *                A(2*3)= | 1 2 3 | => B(3*4)= | 1 2 3 # |
 *                |       | 4 5 6 |            | 4 5 6 # |
 *                +====> C(2*2)=| 1 2 |        | # # # # |
 *                              | 4 5 | => D(1,1)= | 1 |
 *                Address of pmtx Must Be Allocated first.
 */
void * strResizeMatrix(P_MATRIX pmtx, size_t ln, size_t col, size_t size)
{
	REGISTER size_t i, j;
	const size_t ol = pmtx->ln;
	const size_t oc = pmtx->col;
	const size_t k  = size * col;
	if (ln * col > ol * oc) /* Matrix becomes bigger. */
	{
		if (NULL != strResizeArrayZ(&pmtx->arrz, ln * col, size))
		{
			for (i = ol; i > 1; --i)
			{
				j = (i - 1) * size;
				memmove(&pmtx->arrz.pdata[j * col], &pmtx->arrz.pdata[j * oc], k);
			}
			pmtx->ln  = ln;
			pmtx->col = col;
			return pmtx->arrz.pdata;
		}
		pmtx->ln = pmtx->col = 0;
		return NULL;
	}
	else if (ln * col < ol * oc) /* Matrix becomes smaller. */
	{
		for (i = 2; i <= ol; ++i)
		{
			j = (i - 1) * size;
			memmove(&pmtx->arrz.pdata[j * col], &pmtx->arrz.pdata[j * oc], k);
		}
		if (NULL != strResizeArrayZ(&pmtx->arrz, ln * col, size))
		{
			pmtx->ln  = ln;
			pmtx->col = col;
			return pmtx->arrz.pdata;
		}
		pmtx->ln = pmtx->col = 0;
		return NULL;
	}
	pmtx->ln  = ln;
	pmtx->col = col;
	return pmtx->arrz.pdata;
}

/* Function name: strSetMatrix
 * Description:   Fill up a matrix with a specific value.
 * Parameters:
 *       pmtx Pointer to a matrix you want to fill.
 *       pval Pointer to the value you want to set into a matrix.
 *       size Size of each element.
 * Return value:  N/A.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void strSetMatrix(P_MATRIX pmtx, const void * pval, size_t size)
{
	if (SV_ASSERT(pmtx->ln > 0 && NULL != pval))
	{
		REGISTER size_t i, j, k;
		ARRAY_Z a;
		
		/* Make a dummy header. */
		a.pdata = pmtx->arrz.pdata;
		a.num   = pmtx->col;
		
		/* Fill one row first. */
		strSetArrayZ(&a, pval, size);
		
		/* Repeat to fill the rest of matrix. */
		for (j = a.num * size, k = pmtx->ln, i = 1; i < k; ++i)
			memcpy(&pmtx->arrz.pdata[i * j], &pmtx->arrz.pdata[(i - 1) * j], j);
	}
}

/* Function name: strFetchValuePointerMatrix_O
 * Description:   Return a pointer to the value in matrix by specified line and column number.
 * Parameters:
 *       pmtx Pointer to a matrix you want to operate with.
 *         ln Number of line in the matrix. Line number starts from 0.
 *        col Number of column in the matrix. Column number starts from 0.
 *       size Size of each element in the matrix.
 * Return value:  Pointer to the value on the specific position in matrix.
 *                If function returned NULL, it would indicate that parameter ln or col might be out of range.
 * Caution:       Address of pmtx Must Be Allocated first.
 * Tip:           A macro version of this function named strFetchValuePointerMatrix_M is available.
 */
void * strFetchValuePointerMatrix_O(P_MATRIX pmtx, size_t ln, size_t col, size_t size)
{
	if (SV_ASSERT(ln < pmtx->ln && col < pmtx->col && 0 != size))
		return &pmtx->arrz.pdata[(ln * pmtx->col + col) * size];
	return NULL;
}

/* Function name: strGetValueMatrix
 * Description:   Return the value and its pointer from the specific position in a matrix.
 * Parameters:
 *       pval Pointer to a buffer to store the value you have got.
 *            If pval equaled NULL, this function would not put value into buffer rather than return its pointer.
 *       pmtx Pointer to a matrix you want to operate with.
 *         ln Number of line in the matrix. Line number starts from 0.
 *        col Number of column in the matrix. Column number starts from 0.
 *       size Size of each element in the matrix.
 * Return value:  Pointer to the value on the specific position in matrix.
 *                If function returned NULL, it would indicate that parameter ln or col might be out of range.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void * strGetValueMatrix(void * pval, P_MATRIX pmtx, size_t ln, size_t col, size_t size)
{
	if (SV_ASSERT(ln < pmtx->ln && col < pmtx->col && 0 != size))
	{
		REGISTER void * ptr = strFetchValuePointerMatrix(pmtx, ln, col, size);
		if (NULL != pval)
			memcpy(pval, ptr, size);
		return ptr;
	}
	return NULL;
}

/* Function name: strSetValueMatrix_O
 * Description:   Set value for a matrix onto a specific position.
 * Parameters:
 *       pmtx Pointer to a matrix you want to operate.
 *         ln Number of line in the matrix. Line number starts from 0.
 *        col Number of column in the matrix. Column number starts from 0.
 *       pval Pointer to the new value you want to set into the matrix.
 *       size Size of each element in the matrix.
 * Return value:  Pointer to the value in the matrix you have set.
 * Caution:       Address of pmtx Must Be Allocated first.
 * Tip:           A macro version of this function named strSetValueMatrix_M is available.
 */
void * strSetValueMatrix_O(P_MATRIX pmtx, size_t ln, size_t col, const void * pval, size_t size)
{
	if (SV_ASSERT(ln < pmtx->ln && col < pmtx->col && NULL != pval && 0 != size))
		return memcpy(&pmtx->arrz.pdata[(ln * pmtx->col + col) * size], pval, size);
	return NULL;
}

/* Function name: strTransposeMatrix
 * Description:   Transpose a matrix that is to swap line and column index for each element in a matrix.
 * Parameters:
 *       pmtx Pointer to a matrix to be transposed.
 *       ptmp Pointer to a temporary buffer matrix.
 *            If this value was set to NULL, function would create a new buffer.
 *            If pmtx overlapped ptmp, function would create a new buffer too.
 *            (*) ptmp should have a same element size value and a same buffer length to pmtx's.
 *       size Size of each element in matrix pmtx and ptmp.
 * Return value:  Function would return [true] if it succeeded.
 *                Otherwise function would return [false].
 * Caution:       Address of pmtx Must Be Allocated first.
 */
bool strTransposeMatrix(P_MATRIX pmtx, P_MATRIX ptmp, size_t size)
{
	MATRIX mtxt;
	
	memset(&mtxt, 0, sizeof(MATRIX));
	
	if (NULL == ptmp)
		ptmp = &mtxt;
	else if (ptmp->arrz.pdata == pmtx->arrz.pdata) /* Data of pmtx and ptmp shall not overlap. */
		ptmp = &mtxt;
	
	if (NULL != strCopyMatrix(ptmp, pmtx, size))
	{
		REGISTER PUCHAR psrc = ptmp->arrz.pdata;
		REGISTER size_t i, j, ln = ptmp->col, col = ptmp->ln;
		
		for (i = 0; i < ln; ++i)
		{
			for (j = 0; j < col; ++j)
			{
				memcpy(&pmtx->arrz.pdata[(j * col + i) * size], psrc, size);
				psrc += size;
			}
		}
		
		pmtx->ln  = ln;
		pmtx->col = col;
		
		if (&mtxt == ptmp)
			strFreeMatrix(ptmp);
		
		return true;
	}
	return false;
}

/* Function name: strProjectMatrix
 * Description:   Project a source matrix into the specific position on the destination matrix.
 * Parameters:
 *      pdest Pointer to the destination matrix that contains the projection.
 *        dln Number of line for the item on the left up corner of the destination matrix.
 *       dcol Number of column for the item on the left up corner of the destination matrix.
 *       psrc Pointer to the source matrix that you want to project a part of it onto the destination.
 *        sln Number of line for the item on the left up corner of the source matrix.
 *       scol Number of column for the item on the left up corner of the source matrix.
 *       size Size of each element in both two matrices.
 * Return value:  true  Projection succeeded.
 *                false Projection failed.
 * Caution:       Address of pdest and psrc Must Be Allocated first.
 *                All line number dln, sln and column number dcol, scol start from 0.
 * Tip:           Assume that we have two matrices A and B, then a projection can be the following situation.
 *                strProjectMatrix(&A, 1, 1, &B, 1, 1, size);
 *                Before projection:        : After projection:
 *                A=| a b c d | B=| q r s | : A=| a b c d | B=| q r s |
 *                  | e f g h |   | t u v | :   | e u.v.h |   | t u v |
 *                  | i j k l |   | w x y | :   | i x.y.l |   | w x y |
 *                  | m n o p |             :   | m n o p |
 */
bool strProjectMatrix(P_MATRIX pdest, size_t dln, size_t dcol, P_MATRIX psrc, size_t sln, size_t scol, size_t size)
{
	if (SV_ASSERT(dln < pdest->ln && dcol < pdest->col && sln < psrc->ln && scol < psrc->col))
	{
		const size_t dc = pdest->col, sc = psrc->col;
		REGISTER size_t i, j, m, n, dl, sl;
		
		i = psrc->ln  - sln;
		j = pdest->ln - dln;
		m = i < j ? i : j;
		
		i = psrc->col  - scol;
		j = pdest->col - dcol;
		n = i < j ? i : j;
		
		dl = dln;
		sl = sln;
		
		for (i = 0; i < m; ++i)
		{
			for (j = 0; j < n; ++j)
			{
				memmove
				(
					&pdest->arrz.pdata[(dl * dc + dcol + j) * size],
					&psrc->arrz.pdata [(sl * sc + scol + j) * size],
					size
				);
			}
			++dl;
			++sl;
		}
		return true;
	}
	return false;
}

/* Function name: strMathMatrix
 * Description:   Do calculation on each element in a matrix with the scalar value that pval pointed.
 * Parameters:
 *       pmtx Pointer to a matrix.
 *       pval Pointer to the value that you want to operate onto the matrix.
 *       size Size of each element in the matrix.
 *     cbfagb Pointer to a callback function that is used to handle calculations on elements.
 *            The left pointer of cbfagb points to any element in the matrix,
 *            and the right pointer of cbfagb always holds the same value as pval.
 *            Please refer to the definition of type CBF_ALGEBRA.
 * Return value:  Either CBF_CONTINUE or CBF_TERMINATE will be returned depended on function cbfagb.
 * Caution:       Address of pmtx Must Be Allocated first.
 * Tip:           Users could use this function to multiply a number with a matrix like this way:
 *                int cbfmul(const void * pa, const void * pb) { *(float *)pa *= *(float *)pb; return CBF_CONTINUE; }
 *                float f = 2.0f; strMathMatrix(pmtx, &f, sizeof(float), cbfmul);
 */
int strMathMatrix(P_MATRIX pmtx, const void * pval, size_t size, CBF_ALGEBRA cbfagb)
{
	REGISTER size_t i, j;
	for (i = 0, j = pmtx->ln * pmtx->col * size; i < j; i += size)
		if (CBF_CONTINUE != cbfagb(&pmtx->arrz.pdata[i], pval))
			return CBF_TERMINATE;
	return CBF_CONTINUE;
}

/* Function name: strMatrixMatrix
 * Description:   Do calculation between two matrices and store the result into the matrix that pmtxa pointed.
 * Parameters:
 *      pmtxa Pointer to a matrix.
 *      pmtxb Pointer to another matrix.
 *       size Size of each element in the matrix.
 *     cbfagb Pointer to a callback function that uses to handle calculations on elements.
 *            The left pointer of cbfagb points to any element in pmtxa,
 *            and the right pointer of cbfagb points to the corresponding value in pmtxb.
 *            Please refer to the definition of type CBF_ALGEBRA.
 * Return value:  Either CBF_CONTINUE or CBF_TERMINATE will be returned depended on function cbfagb.
 * Caution:       Address of pmtxa and pmtxb Have to Be Allocated first.
 *                Matrix A must has a same dimension to matrix B.
 * Tip:           Users could use this function to add a matrix with another like this way:
 *                int plus(const void * pa, const void * pb) { *(float *)pa += *(float *)pb; return CBF_CONTINUE; }
 *                strMatrixMatrix(pmtxa, pmtxb, sizeof(float), plus);
 */
int strMatrixMatrix(P_MATRIX pmtxa, P_MATRIX pmtxb, size_t size, CBF_ALGEBRA cbfagb)
{
	if (SV_ASSERT(pmtxa->ln == pmtxb->ln && pmtxa->col == pmtxb->col))
	{
		REGISTER size_t i, j;
		for (i = 0, j = pmtxa->ln * pmtxa->col * size; i < j; i += size)
			if (CBF_CONTINUE != cbfagb(&pmtxa->arrz.pdata[i], &pmtxb->arrz.pdata[i]))
				return CBF_TERMINATE;
		return CBF_CONTINUE;
	}
	return CBF_TERMINATE;
}

/* An enumeration describes indices of matrices during multiplication. */
typedef enum _en_MatrixMultiplication { _EMM_C, _EMM_A, _EMM_B } _MatrixMultiplication;

/* These macros are used to fetch row number, column number and data pointers of matrices. */
#define MAT_LN(index)   ((const size_t)ppmtx[index]->ln)
#define MAT_COL(index)  ((const size_t)ppmtx[index]->col)
#define MAT_DATA(index) (ppmtx[index]->arrz.pdata)

/* Function name: strMultiplyMatrix
 * Description:   Do multiplication between two matrices A and B, and store the result into matrix C.
 *                Thus, C := A * B. Note that A * B != B * A.
 * Parameters:
 *   ppmtx[3] ppmtx[0] stores a pointer to matrix C.
 *            (*) Lines of matrix C shall equal to lines of matrix A,
 *                and columns of matrix C shall equal to columns of matrix B, thus:
 *                ppmtx[0] = strCreateMatrix(ppmtx[1]->ln, ppmtx[2]->col, size);
 *            ppmtx[1] stores a pointer to matrix A.
 *            ppmtx[2] stores a pointer to matrix B.
 *      ptemp Pointer to a buffer that can hold an element.
 *            Size of the buffer that ptemp pointed shall equal to parameter size.
 *       size Size of each element in the matrix.
 * pcbfagb[2] pcbfagb[EMA_ADD] stores the pointer to a function that can perform addition.
 *            pcbfagb[EMA_MUL] stores the pointer to a function that can perform multiplication.
 *            Please refer to the definition of type CBF_ALGEBRA and enumeration MatrixAlgebra.
 * Return value:  true indicates calculation succeeded. false indicates calculation failed.
 * Caution:       Address of ppmtx[0], ppmtx[1] and ppmtx[2] Must Be Allocated first.
 * Tip:           Users could use this function to multiply a matrix with another like this way:
 *                <test.c>
 *                #include <stdio.h>
 *                #include <string.h>
 *                #include "svstring.h"
 *                void PrintMatrix(P_MATRIX p) {
 *                    size_t i, j;
 *                    for (i = 0; i < p->ln; ++i) {
 *                        for (j = 0; j < p->col; ++j)
 *                            printf("%g ", *(float *)strGetValueMatrix(NULL, p, i, j, sizeof(float)));
 *                        printf("\n");
 *                    }
 *                    printf("\n");
 *                }
 *                int cbfadd(const void * pa, const void * pb) { *(float *)pa += *(float *)pb; return CBF_CONTINUE; }
 *                int cbfmul(const void * pa, const void * pb) { *(float *)pa *= *(float *)pb; return CBF_CONTINUE; }
 *                int main() {
 *                    float a[] = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f }, t = 0.0f;
 *                    float b[] = { 3.0f, 2.0f, 1.0f, 6.0f, 5.0f, 4.0f };
 *                    CBF_ALGEBRA alg[2] = { cbfadd, cbfmul }; P_MATRIX pm[3];
 *                    pm[1] = strCreateMatrix(2, 3, sizeof(float));
 *                    pm[2] = strCreateMatrix(3, 2, sizeof(float));
 *                    pm[0] = strCreateMatrix(pm[1]->ln, pm[2]->col, sizeof(float));
 *                    strSetMatrix(pm[0], &t, sizeof(float));
 *                    memcpy(pm[1]->arrz.pdata, a, sizeof a);
 *                    memcpy(pm[2]->arrz.pdata, b, sizeof b);
 *                    PrintMatrix(pm[1]); PrintMatrix(pm[2]);
 *                    strMultiplyMatrix(pm, &t, sizeof(float), alg); PrintMatrix(pm[0]);
 *                    strDeleteMatrix(pm[0]); strDeleteMatrix(pm[1]); strDeleteMatrix(pm[2]);
 *                    return 0;
 *                }
 *                Result and explanation:
 *                | 1 2 3 |   | 3 2 |   | 20 26 |
 *                | 4 5 6 | * | 1 6 | = | 47 62 |
 *                            | 5 4 |
 *                      _n_.
 *                      \  '
 *                C   =  }  A  * B
 *                 ij   /__. ik   kj
 *                      k=1
 */
bool strMultiplyMatrix(P_MATRIX ppmtx[3], void * ptemp, size_t size, CBF_ALGEBRA pcbfagb[2])
{
	if (SV_ASSERT(MAT_COL(_EMM_A) == MAT_LN(_EMM_B)))
	{
		REGISTER size_t i, j, k, m;
		REGISTER PUCHAR ptrmc = MAT_DATA(_EMM_C);
		for (i = 0; i < MAT_LN(_EMM_A); ++i)
		{
			m = i * MAT_COL(_EMM_A);
			for (j = 0; j < MAT_COL(_EMM_B); ++j)
			{
				for (k = 0; k < MAT_COL(_EMM_A); ++k)
				{
					memcpy(ptemp, &MAT_DATA(_EMM_A)[(m + k) * size], size);
					pcbfagb[EMA_MUL](ptemp, &MAT_DATA(_EMM_B)[(k * MAT_COL(_EMM_B) + j) * size]);
					if (0 == k)
						memcpy(ptrmc, ptemp, size);
					else
						pcbfagb[EMA_ADD](ptrmc, ptemp);
				}
				ptrmc += size;
			}
		}
		return true;
	}
	return false;
}

#undef MAT_LN
#undef MAT_COL
#undef MAT_DATA /* Undefine used macros. */

/* Function name: strInvertMatrix
 * Description:   Invert a matrix.
 * Parameters:
 *       pmtx Pointer to a matrix.
 *       pnil Pointer to a zero element.
 *       pidt Pointer to an identity or unit element.
 *            (*) Parameter pnil, pidt and each data in pmtx pointed matrix shall be in a same type typically float and double.
 *       size Size of each element you used.
 * pcbfagb[4] pcbfagb[0] is omitted. Usually set to NULL.
 *            pcbfagb[EMA_MUL] stores the pointer to a function that can perform multiplication.
 *            pcbfagb[EMA_SUB] stores the pointer to a function that can perform subtraction.
 *            pcbfagb[EMA_DIV] stores the pointer to a function that can perform division.
 *            pcbfagb[EMA_MCH] stores the pointer to a function that can match elements.
 *            Please refer to the definition of type CBF_ALGEBRA and enumeration MatrixAlgebra.
 * Return value:  true indicates calculation succeeded. false indicates calculation failed.
 * Caution:       Address of ppmtx Must Be Allocated first.
 *                If function returned false, data of pmtx could be contaminated.
 *                That is, pmtx is not the original matrix before you invoke this function.
 * Tip:           A comprehensive guide:
 *                <test.c>
 *                #include <stdio.h>
 *                #include <stdlib.h>
 *                #include <string.h>
 *                #include "svstring.h"
 *                typedef float MYTYPE;
 *                void PrintMatrix(P_MATRIX pm) {
 *                    size_t i, j;
 *                    for (i = 0; i < pm->ln; ++i) {
 *                        for (j = 0; j < pm->col; ++j)
 *                            printf("%g ", *(MYTYPE *)strFetchValuePointerMatrix(pm, i, j, sizeof(MYTYPE)));
 *                        printf("\n");
 *                    }
 *                }
 *                int cbfmul(const void * px, const void * py) {
 *                    *(MYTYPE *)px *= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfsub(const void * px, const void * py) {
 *                    *(MYTYPE *)px -= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfdiv(const void * px, const void * py) {
 *                    *(MYTYPE *)px /= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfmch(const void * px, const void * py) {
 *                    if (*(MYTYPE *)px == *(MYTYPE *)py) return CBF_CMP_EQUAL;
 *                    return ! CBF_CMP_EQUAL;
 *                }
 *                int main() {
 *                    CBF_ALGEBRA pcbfagb[5] = {NULL, cbfmul, cbfsub, cbfdiv, cbfmch};
 *                    MYTYPE data[] = { 1.0f, 1.0f, 3.0f, 3.0f, 6.0f, 4.0f, 2.0f, 4.0f, 3.0f };
 *                    MYTYPE zero = 0.0f, unit = 1.0f;
 *                    MATRIX mm, mc, ma, mb;
 *                    P_MATRIX pp[] = { &mc, &mb, &ma };
 *                    strInitMatrix(&mm, 3, 3, sizeof(MYTYPE));
 *                    strInitMatrix(&ma, 3, 3, sizeof(MYTYPE));
 *                    strInitMatrix(&mb, 3, 3, sizeof(MYTYPE));
 *                    strInitMatrix(&mc, 3, 3, sizeof(MYTYPE));
 *                    memcpy(mm.arrz.pdata, data, sizeof(data));
 *                    strCopyMatrix(&ma, &mm, sizeof(MYTYPE));
 *                    strInvertMatrix(&mm, &zero, &unit, sizeof(MYTYPE), pcbfagb);
 *                    strCopyMatrix(&mb, &mm, sizeof(MYTYPE));
 *                    strMultiplyMatrix(pp, &unit, sizeof(MYTYPE), pcbfagb);
 *                    PrintMatrix(&mc); // Print identity matrix.
 *                    strFreeMatrix(&mm);
 *                    return 0;
 *                }
 *                Result and explanation:
 *                If A^(-1) = B then A * B = B * A = E. (A^(-1) is A's inversion, E is an identity matrix.)
 *                A = | 1 1 3 | B = |  2   9 -14 | E = | 1 0 0 |
 *                    | 3 6 4 |     | -1  -3   5 |     | 0 1 0 |
 *                    | 2 4 3 |     |  0  -2   3 |     | 0 0 1 |
 */
bool strInvertMatrix(P_MATRIX pmtx, const void * pnil, const void * pidt, size_t size, CBF_ALGEBRA pcbfagb[5])
{
	if (SV_ASSERT(pmtx->ln == pmtx->col && 0 != size))
	{
		MATRIX maug; /* Augmented matrix. */
		bool rtn = true;
		REGISTER void * ptmp;
		REGISTER PUCHAR pvec1, pvec2; /* Two vectors. */
		const size_t aln = pmtx->ln, acol = aln << 1;
		REGISTER size_t i, j, m = size * acol, n, x, y;
		
		if (NULL == strInitMatrix(&maug, aln + 2, acol, size))
			return false; /* Allocation failure. */
		else
		{	/* This scope is for diagonal matrix testing and identity matrix loading. */
			REGISTER bool bdiag = true;
			/* Load identity matrix. */
			for (i = 0; i < aln; ++i)
			{
				for (j = aln; j < acol; ++j)
				{
					if (i + aln == j)
						strSetValueMatrix(&maug, i, j, pidt, size);
					else
					{
						strSetValueMatrix(&maug, i, j, pnil, size);
						/* Test whether pmtx is a diagonal matrix. */
						if (bdiag && CBF_CMP_EQUAL != pcbfagb[EMA_CMP](strFetchValuePointerMatrix(pmtx, i, j - aln, size), pnil))
							bdiag = false;
					}
				}
			}
			
			if (bdiag) /* pmtx is a diagonal matrix. */
			{
				for (i = 0; i < aln; ++i)
				{
					for (j = 0; j < aln; ++j)
					{
						if (i == j)
						{
							memcpy(maug.arrz.pdata, strFetchValuePointerMatrix(pmtx, i, j, size), size);
							strSetValueMatrix(pmtx, i, j, pidt, size);
							pcbfagb[EMA_DIV](strFetchValuePointerMatrix(pmtx, i, j, size), maug.arrz.pdata);
						}
					}
				}
				goto Lbl_End_Inversion; /* Successfully end. Exit with true. */
			}
		}
		
		/* Load augmented matrix. */
		for (i = 0, j = aln * size; i < aln; ++i)
			memcpy(&maug.arrz.pdata[i * m], &pmtx->arrz.pdata[i * j], j);
		
		/* Pointers to vectors in the augmented matrix. */
		pvec1 = (PUCHAR) strFetchValuePointerMatrix(&maug, aln, 0, size);
		pvec2 = pvec1 + m;
		
		/* Transform the lower triangular matrix. */
		for (i = 0; i < aln; ++i)
		{
			for (j = i; j < aln; ++j)
			{
				if (i == j)
				{
					if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](strFetchValuePointerMatrix(&maug, i, j, size), pnil))
					{	/* Find non zero element. */
						for (n = j + 1; n < aln; ++n)
						{
							if (CBF_CMP_EQUAL != pcbfagb[EMA_CMP](strFetchValuePointerMatrix(&maug, n, j, size), pnil))
								break;
						}
						
						if (aln == n)
						{
							rtn = false;
							goto Lbl_End_Inversion; /* Matrix is singular. */
						}
						
						/* Line swap. */
						svSwap(strFetchValuePointerMatrix(&maug, n, 0, size), pvec1, strFetchValuePointerMatrix(&maug, i, 0, size), m);
					}
					
					/* Put the first non zero leading line in a vector. */
					memcpy(pvec1, strFetchValuePointerMatrix(&maug, i, j, size), size);
					
					if (CBF_CMP_EQUAL != pcbfagb[EMA_CMP](pvec1, pidt))
						for (n = j; n < acol; ++n)
							pcbfagb[EMA_DIV](strFetchValuePointerMatrix(&maug, i, n, size), pvec1);
					
					if (i < aln - 1)
						memcpy(pvec1, strFetchValuePointerMatrix(&maug, i, 0, size), m);
				}
				else
				{
					memcpy(pvec2, pvec1, m);
					
					ptmp = strFetchValuePointerMatrix(&maug, j, i, size);
					if (CBF_CMP_EQUAL != pcbfagb[EMA_CMP](ptmp, pidt))
						for (n = i; n < acol; ++n)
							pcbfagb[EMA_MUL](pvec2 + size * n, ptmp);
					
					for (n = i; n < acol; ++n)
						pcbfagb[EMA_SUB](strFetchValuePointerMatrix(&maug, j, n, size), pvec2 + size * n);
				}
			}
		}
		
		/* Transform the upper triangular matrix. */
		for (i = 0; i < aln; ++i)
		{
			for (j = i; j < aln; ++j)
			{
				x = aln - i - 1;
				y = aln - j - 1;
				if (0 != x)
				{
					if (x == y && i < aln - 1)
						memcpy(pvec1, strFetchValuePointerMatrix(&maug, x, 0, size), m);
					else
					{
						memcpy(pvec2, pvec1, m);

						ptmp = strFetchValuePointerMatrix(&maug, y, x, size);
						if (CBF_CMP_EQUAL != pcbfagb[EMA_CMP](ptmp, pidt))
							for (n = x - i; n < acol; ++n)
								pcbfagb[EMA_MUL](pvec2 + size * n, ptmp);

						for (n = y; n < acol; ++n)
							pcbfagb[EMA_SUB](strFetchValuePointerMatrix(&maug, y, n, size), pvec2 + size * n);
					}
				}
			}
		}
		/* Output result. */
		for (i = 0, j = aln * size; i < aln; ++i)
			memcpy(&pmtx->arrz.pdata[i * j], &maug.arrz.pdata[i * m + j], j);
	Lbl_End_Inversion:
		strFreeMatrix(&maug);
		return rtn;
	}
	return false;
}

/* Function name: strStandardMaxSimplexMatrix
 * Description:   This function is used to solve linear programming problem by using simplex method.
 *                Note that this function only accepts standard maximum constraint simplex and big M method.
 *                Floats shall be as the type of each data that this function involved during calculation.
 *                Integers are not suitable in use because simplex method is not used to solve integral linear programming.
 * Parameters:
 *       pmtx Pointer to a data matrix.
 *       pnil Pointer to a zero element.
 *       pidt Pointer to an identity or unit element.
 *       pnbm Pointer to a very small negative number whose abstract value is very big called Negative Big M.
 *            (*) Parameter pnil, pidt, pnbm and each data in pmtx pointed matrix shall be in a same type typically float and double.
 *       size Size of each element you used.
 * pcbfagb[5] pcbfagb[EMA_ADD] stores the pointer to a function that can perform addition.
 *            pcbfagb[EMA_MUL] stores the pointer to a function that can perform multiplication.
 *            pcbfagb[EMA_SUB] stores the pointer to a function that can perform subtraction.
 *            pcbfagb[EMA_DIV] stores the pointer to a function that can perform division.
 *            pcbfagb[EMA_CMP] stores the pointer to a function that can perform comparison.
 *            Please refer to the definition of type CBF_ALGEBRA and enumeration MatrixAlgebra.
 *       prpt Pointer to an integer to report the calculation result. Set this parameter to NULL to omit it.
 *            The value of prpt pointed integer can be as follows after invoking:
 *            0: Could not solve.
 *            1: No solution could be produced by this function.
 *            2: The corresponding data matrix had no bounded solution.
 *            3: The corresponding data matrix had one optimal solution.
 *            4: The corresponding data matrix had multiple optimal solutions and this function returned only one.
 * Return value:  This function would create and return a pointer to a matrix which represents a solution.
 *                If function returned NULL, it would indicate an error.
 * Caution:       Address of pmtx and pcbfagb Must Be Allocated and set first.
 *                This function would not contaminate pmtx if it failed to run.
 * Tip:           A comprehensive guide:
 *                (i) Let us make a linear programming example.
 *                Suppose we have a linear equality group and a constraint on variables like these:
 *                9 * x1 +  4 * x2 <= 360;
 *                4 * x1 +  5 * x2 <= 200;
 *                3 * x1 + 10 * x2 <= 300;
 *                x1, x2 >= 0;
 *                We are going to solve: max(7 * x1 + 12 * x2);
 *                First we have to convert the above question into standard maximum version by adding variables, so we get:
 *                9 * x1 +  4 * x2 + x3           = 360;
 *                4 * x1 +  5 * x2      + x4      = 200;
 *                3 * x1 + 10 * x2           + x5 = 300;
 *                x1, x2, x3, x4, x5 >= 0;
 *                Solve: max(7 * x1 + 12 * x2);
 *                During calculation, we have a simplex table as following:
 *                x1  x2  x3  x4  x5
 *                9   4   1   0   0 360
 *                4   5   0   1   0 200
 *                3  10   0   0   1 300
 *                7  12   0   0   0   0
 *                We directly convert it into a matrix and put it in the function as the first parameter.
 *                After calling, we will get a solution like this:
 *                x1  x2  x3  x4  x5
 *                20  24  84   0   0
 *                 7  12   0   0   0
 *                In the above matrix, the first row represents each production of each variable.
 *                The second row represents each coefficient of each variable.
 *                We may get a maximum value by this way:
 *                Matrix/vector A = (20,24,84,0,0);
 *                Matrix/vector B = Transpose(7,12,0,0,0);
 *                Max z = A * B = 428;
 *
 *                (ii) Let us make a further example to illustrate the big M method.
 *                The big M method is to solve a linear programming problem if a standard max simplex method does not have an identity base matrix.
 *                Suppose we have a standard max simplex problem:
 *                5 * x1 +      x2 +     x3 + 8 * x4 = 10;
 *                2 * x1 +  4 * x2 + 3 * x3 + 2 * x4 = 10;
 *                x1, x2, x3, x4 >= 0;
 *                Solve: max(5 * x1 + 3 * x2 + 2 * x3 + 4 * x4);
 *                Then we apply the big M method:
 *                5 * x1 +      x2 +     x3 + 8 * x4 + x5      = 10;
 *                2 * x1 +  4 * x2 + 3 * x3 + 2 * x4      + x6 = 10;
 *                x1, x2, x3, x4, x5, x6 >= 0;
 *                Solve: max(5 * x1 + 3 * x2 + 2 * x3 + 4 * x4 - M * x5 - M * x6);
 *                And we get the simplex data matrix:
 *                x1  x2  x3  x4  x5  x6
 *                5   1   1   8   1   0  10
 *                2   4   3   2   0   1  10
 *                5   3   2   4  -M  -M   0
 *                Where M = 999999, -M = -999999;
 *                When we put this data matrix as the first parameter of this function, it will produce:
 *                x1   x2     x3  x4
 *                1.67 1.67   0   0
 *                   5    3   0   0
 *
 *                (iii) Let us convert the above maximum problem into the corresponded minimum problem.
 *                Suppose we have this standard min simplex problem:
 *                5 * x1 +      x2 +     x3 + 8 * x4 = 10;
 *                2 * x1 +  4 * x2 + 3 * x3 + 2 * x4 = 10;
 *                x1, x2, x3, x4 >= 0;
 *                Solve: min(-5 * x1 - 3 * x2 - 2 * x3 - 4 * x4);
 *                Then we apply the big M method. Notice that big M is positive for minimum simplex method.
 *                5 * x1 +      x2 +     x3 + 8 * x4 + x5      = 10;
 *                2 * x1 +  4 * x2 + 3 * x3 + 2 * x4      + x6 = 10;
 *                x1, x2, x3, x4, x5, x6 >= 0;
 *                Solve: min(-5 * x1 - 3 * x2 - 2 * x3 - 4 * x4 + M * x5 + M * x6);
 *                Here goes our simplex data matrix:
 *                x1  x2  x3  x4  x5  x6
 *                5   1   1   8   1   0  10
 *                2   4   3   2   0   1  10
 *                5   3   2   4   M   M   0
 *                Where M = 999999;
 *                Note that we cannot use this function to solve the above minimum problem.
 *                Because this function is only suitable to solve standard maximum problem.
 *                Part (iii) is intended to give you a possible way to convert a minimum to a maximum to calculate later on.
 *
 *                (iv) Code reference listed below.
 *                <test.c>
 *                #include <stdio.h>
 *                #include <string.h>
 *                #include "svstring.h"
 *                typedef float MYTYPE;
 *                void PrintMatrix(P_MATRIX p) {
 *                    size_t i, j;
 *                    for (i = 0; i < p->ln; ++i) {
 *                        for (j = 0; j < p->col; ++j)
 *                            printf("%3.3g ", *(MYTYPE *)strFetchValuePointerMatrix(p, i, j, sizeof(MYTYPE)));
 *                        printf("\n");
 *                    }
 *                    printf("\n");
 *                }
 *                int cbfadd(const void * px, const void * py) {
 *                    *(MYTYPE *)px += *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfmul(const void * px, const void * py) {
 *                    *(MYTYPE *)px *= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfsub(const void * px, const void * py) {
 *                    *(MYTYPE *)px -= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfdiv(const void * px, const void * py) {
 *                    *(MYTYPE *)px /= *(MYTYPE *)py;
 *                    return CBF_CONTINUE;
 *                }
 *                int cbfcmp(const void * px, const void * py) {
 *                    if (*(MYTYPE *)px > *(MYTYPE *)py) return CBF_CMP_GT;
 *                    else if (*(MYTYPE *)px < *(MYTYPE *)py) return CBF_CMP_LT;
 *                    return CBF_CMP_EQUAL;
 *                }
 *                int main() {
 *                    int r = 0;
 *                    MYTYPE nbm = -999999, nil = 0, idt = 1;
 *                    // MYTYPE d[] = {9,4,1,0,0,360,4,5,0,1,0,200,3,10,0,0,1,300,7,12,0,0,0,0};
 *                    MYTYPE d[] = {5,1,1,8,1,0,10,2,4,3,2,0,1,10,5,3,2,4,nbm,nbm,0};
 *                    CBF_ALGEBRA pcbfagb[5] = {cbfadd, cbfmul, cbfsub, cbfdiv, cbfcmp};
 *                    // P_MATRIX p = strCreateMatrix(4, 6, sizeof(MYTYPE));
 *                    P_MATRIX p = strCreateMatrix(3, 7, sizeof(MYTYPE)), pr;
 *                    memcpy(p->arrz.pdata, d, sizeof(d));
 *                    PrintMatrix(p);
 *                    pr = strStandardMaxSimplexMatrix(p, &nil, &idt, &nbm, sizeof(MYTYPE), pcbfagb, &r);
 *                    printf("r=%d\n", r);
 *                    if (NULL != pr) {
 *                        PrintMatrix(pr);
 *                        strDeleteMatrix(pr);
 *                    }
 *                    strDeleteMatrix(p);
 *                    return 0;
 *                }
 *                The result of the above code is explained in the aforementioned text.
 *
 *                (v) Technical information.
 *                This section illustrates technical details of this function.
 *                Suppose we have the following linear equality group and a constraint on variables like these:
 *                     x1 - 2 * x2 + 2 * x3 + x4                = 8
 *                -2 * x1     + x2     + x3      - x5 + x6      = 4
 *                    -x1              + x3                + x7 = 2
 *                Solve: max(-4 * x1 - 3 * x2 - 2 * x3 - M * x6 - M * x7);
 *                We will have a simplex data matrix during calculation like this:
 *                   x1   x2   x3   x4   x5   x6   x7        theta costb xbs
 *                    1   -2    2    1    0    0    0    8    4     0     4
 *                   -2    1    1    0   -1    1    0    4    4    -M     6
 *                   -1    0   [1]   0    0    0    1    2    2    -M     7
 *                    4   -3   -2    0    0   -M   -M
 *                -4+3M  3-M 2-2M    0    M    0    0  <-sigma     After 1st iteration.
 *                    3   -2    0    1    0    0   -2    4          0     4
 *                   -1   [1]   0    0   -1    1   -1    2    2    -M     6
 *                   -1    0    1    0    0    0    1    2          2     3
 *                    4   -3   -2    0    0   -M   -M
 *                 -2+M  3-M    0    0    M    0 2M-2  <-sigma     After 2nd iteration.
 *                    1    0    0    1   -2    0   -4    8          0     4
 *                   -1    1    0    0   -1    1   -1    2          3     2
 *                   -1    0    1    0    0    0    1    2          2     3
 *                    4   -3   -2    0    0   -M   -M
 *                    1    0    0    0    3  M-3  M+1  <-sigma     After 3rd iteration.
 *                Result: r = _ESR_ONE_OPTIMAL = 3;
 *                x1 x2 x3 x4 x5
 *                 0  2  2  8  0
 *                 0 -3 -2  0  0
 */
P_MATRIX strStandardMaxSimplexMatrix(P_MATRIX pmtx, const void * pnil, const void * pidt, const void * pnbm, size_t size, CBF_ALGEBRA pcbfagb[5], int * prpt)
{
	enum _en_SIMPLEX_REPORT {
		_ESR_CANNOT_SOLVE = 0,
		_ESR_NONE         = 1,
		_ESR_NO_BOUNDED   = 2,
		_ESR_ONE_OPTIMAL  = 3,
		_ESR_MULTIPAL     = 4
	};
	
	if (NULL != prpt)
		*prpt = _ESR_CANNOT_SOLVE; /* Preset and designate a bad solution. */
	
	if (pcbfagb[EMA_CMP](pnbm, pnil) >= CBF_CMP_EQUAL)
		return NULL; /* The value of pnbm is not negative. */
	
	if (SV_ASSERT(pmtx->ln >= 2 && pmtx->col >= 2 && pmtx->ln <= pmtx->col))
	{
		int irpt = _ESR_CANNOT_SOLVE;
		REGISTER size_t i, j, k, l;
		REGISTER PUCHAR p;
		REGISTER bool b;
		
		/* Count the number of big M. */
		for (j = 0, i = pmtx->col - 2; i > 0; --i)
			if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](strFetchValuePointerMatrix(pmtx, pmtx->ln - 1, i, size), pnbm))
				++j;
		
		i = pmtx->ln - 1;
		
		if (j < pmtx->col - 1) /* If only big M variables exist, then pmtx is invalid. */
		{
			enum _en_MAT_AUG_ROW_IDX {
				_EMARI_THETA,
				_EMARI_COSTB,
				_EMARI_MAX
			};
			PUCHAR ptmpbf = (PUCHAR) malloc(size * 3); /* Temporary buffer. */
			P_MATRIX paug = strCreateMatrix(_EMARI_MAX, i, size); /* Auxiliary matrix. */
			P_MATRIX pxbs = strCreateMatrix(2, i, sizeof(size_t)); /* Base variables indices. */
			P_MATRIX pdat = strCreateMatrix(pmtx->ln + 2, pmtx->col, size); /* Main simplex table. */
			P_MATRIX prtn = strCreateMatrix(2, pmtx->col - j - 1, size); /* Solution matrix. */
			
			if (NULL != ptmpbf && NULL != paug && NULL != pxbs && NULL != pdat && NULL != prtn)
			{
				P_MATRIX pmi = strCreateMatrix(i, i + 1, sizeof(size_t)); /* Base variable identity matrix. */
				PUCHAR ptmp[3]; /* Pointers to temporary buffers. */

				ptmp[0] = ptmpbf;
				ptmp[1] = ptmpbf + size;
				ptmp[2] = ptmpbf + (size << 1);
				
				p = (PUCHAR) strFetchValuePointerMatrix(pdat, pdat->ln - 2, 0, size);
				
				/* Construct simplex data table. */
				for (memcpy(p, pnil, size), i = 1; i < pdat->col; ++i)
					memcpy(p + i * size, p + (i - 1) * size, size); /* Clean the appendix of pdat. */
				l = pdat->col * size;
				memcpy(p + l, p, l); /* Born for speed. */
				for (j = pmtx->col * size, i = 0; i < pmtx->ln; ++i) /* Copy pmtx to pdat. */
					memcpy(strFetchValuePointerMatrix(pdat, i, 0, size), strFetchValuePointerMatrix(pmtx, i, 0, size), j);
				strSetMatrix(paug, pnil, size); /* Clean paug. */
				
				/* Choose base variables. */
				if (NULL != pmi)
				{	/* Construct base variable identity matrix reference to choose respective base variables. */
					for (k = 0, i = pdat->col - 1; i > 0; --i)
					{
						b = true;
						for (j = 0; j < pmi->ln; ++j)
						{
							p = (PUCHAR) strFetchValuePointerMatrix(pdat, j, i - 1, size);
							if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](p, pnil))
								*(size_t *)strFetchValuePointerMatrix(pmi, k, j, sizeof(size_t)) = (size_t)false;
							else if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](p, pidt))
								*(size_t *)strFetchValuePointerMatrix(pmi, k, j, sizeof(size_t)) = (size_t)true;
							else if (b)
								b = false;
						}
						if (b)
							*(size_t *)strFetchValuePointerMatrix(pmi, k, j, sizeof(size_t)) = i; /* i starts from 1. */
						if (k < pmi->ln - 1) /* Keep k in the range of [0, pmi->ln). */
							++k;
					}
					
					/* Make pmi to an identity matrix by sorting rows increasingly. */
					svQuickSort(pmi->arrz.pdata, pmtx->ln - 1, pmtx->ln * sizeof(size_t), svCBFCompareSizeTInteger);
					
					/* Choose base variables to fill pxbs. */
					for (i = 0; i < pxbs->col; ++i)
					{
						k = /* Draw base variable indices from pmi to pxbs and eventually into k. */
						*(size_t *)strFetchValuePointerMatrix(pxbs, 0, i, sizeof(size_t)) =
						*(size_t *)strFetchValuePointerMatrix(pmi, pmi->ln - i - 1, pmi->ln, sizeof(size_t));
						
						if (k > 0) /* Fill cost b according to pxbs. */
							memcpy(strFetchValuePointerMatrix(paug, _EMARI_COSTB, i, size), strFetchValuePointerMatrix(pdat, pdat->ln - 3, k - 1, size), size);
						else /* Base variable is not valid. */
						{
							b = false;
							goto Lbl_No_Base;
						}
					}
					
					/* Test whether pmi is an identity matrix. */
					for (b = true, i = 0; i < pmi->ln; ++i)
					{
						for (j = pmi->ln; j > 0; --j)
						{
							if (pmi->ln - j == i && ! *(size_t *)strFetchValuePointerMatrix(pmi, i, j - 1, sizeof(size_t)))
							{
								b = false;
								break;
							}
						}
					}
					
				Lbl_No_Base:
					strDeleteMatrix(pmi); /* Delete pmi after test. */
					
					if (! b) /* Can not find base matrix. */
						goto Lbl_Simplex_Done;
				}
				else
					goto Lbl_Simplex_Done; /* Allocation failure. */
				
			Lbl_Tally_Sigma:
				/* Make a base variable list duplication and sort it for further binary search. */
				memcpy(strFetchValuePointerMatrix(pxbs, 1, 0, sizeof(size_t)), strFetchValuePointerMatrix(pxbs, 0, 0, sizeof(size_t)), sizeof(size_t) * pxbs->col);
				svQuickSort(strFetchValuePointerMatrix(pxbs, 1, 0, sizeof(size_t)), pxbs->col, sizeof(size_t), svCBFCompareSizeTInteger);
				
				/* Calculate sigma by using cost coefficients and non base variable corresponded columns of coefficients. */
				for (i = 0; i < pdat->col - 1; ++i)
				{
					size_t d = i + 1;
					
					if (NULL != svBinarySearch(&d, strFetchValuePointerMatrix(pxbs, 1, 0, sizeof(size_t)), pxbs->col, sizeof(size_t), svCBFCompareSizeTInteger))
						memcpy(strFetchValuePointerMatrix(pdat, pdat->ln - 2, i, size), pnil, size); /* dat[dat.ln - 2][i] = 0; */
					else /* Only calculate non base variables and left base behind because base corresponded sigma is always zero. */
					{
						/* t[0] = 0; */
						memcpy(ptmp[0], pnil, size);
						/* t[2] = dat[dat.ln - 3][i]; */
						memcpy(ptmp[2], strFetchValuePointerMatrix(pdat, pdat->ln - 3, i, size), size);
						
						for (j = 0; j < paug->col; ++j)
						{
							/* t[1] = cb[j]; */
							memcpy(ptmp[1], strFetchValuePointerMatrix(paug, _EMARI_COSTB, j, size), size);
							/* t[1] *= dat[j][i]; */
							pcbfagb[EMA_MUL](ptmp[1], strFetchValuePointerMatrix(pdat, j, i, size));
							/* t[0] += t[1]; */
							pcbfagb[EMA_ADD](ptmp[0], ptmp[1]);
						}
						
						/* t[2] -= t[0]; */
						pcbfagb[EMA_SUB](ptmp[2], ptmp[0]);
						/* dat[dat.ln - 2][i] = t[2]; */
						memcpy(strFetchValuePointerMatrix(pdat, pdat->ln - 2, i, size), ptmp[2], size);
					}
				}
				
				/* Test sigma to find a maximum in all positive values to pin down column number to k. */
				memcpy(ptmp[0], strFetchValuePointerMatrix(pdat, pdat->ln - 2, 0, size), size); /* t[0] = dat[dat.ln - 2][0]; */
				for (k = 0, b = true, i = 0; i < pdat->col - 1; ++i)
				{
					p = (PUCHAR) strFetchValuePointerMatrix(pdat, pdat->ln - 2, i, size);
					
					if (pcbfagb[EMA_CMP](p, pnil) > CBF_CMP_EQUAL) /* The current sigma is greater than zero. */
					{
						if (b)
							b = false; /* Positive number exists. */
						
						for (l = 0, j = 0; j < pdat->ln - 3; ++j)
							if (pcbfagb[EMA_CMP](strFetchValuePointerMatrix(pdat, j, i, size), pnil) <= CBF_CMP_EQUAL)
								++l;
						
						if (l == pdat->ln - 3)
						{
							irpt = _ESR_NO_BOUNDED; /* No bounded solution. */
							goto Lbl_Simplex_Done;
						}
					}
					
					if (pcbfagb[EMA_CMP](p, ptmp[0]) > CBF_CMP_EQUAL) /* dat[dat.ln - 2][i] > t[0]; */
					{
						memcpy(ptmp[0], strFetchValuePointerMatrix(pdat, pdat->ln - 2, i, size), size); /* Set t[0] to the maximum value. */
						k = i; /* Set k to the index of the maximum value. */
					}
				}
				
				if (b) /* Find optimal result when all sigma values were less than or equal to zero. */
					goto Lbl_Output_Result;
				
				/* Calculate theta also known as testing ratio which is used to determine which base should be chosen. */
				for (b = true, l = paug->col, i = 0; i < paug->col; ++i)
				{
					p = (PUCHAR) strFetchValuePointerMatrix(paug, _EMARI_THETA, i, size);
					memcpy(p, strFetchValuePointerMatrix(pdat, i, pdat->col - 1, size), size); /* theta = dat[i][dat.col - 1]; */
					
					pcbfagb[EMA_DIV](p, strFetchValuePointerMatrix(pdat, i, k, size)); /* theta /= dat[i][k]; */
					
					if (pcbfagb[EMA_CMP](p, pnil) > CBF_CMP_EQUAL) /* Theta is positive. */
					{
						if (b) /* Find the minimal value. Only record positive numbers. */
						{
							memcpy(ptmp[0], p, size);
							b = false;
							l = i; /* Get row index according to the first positive theta to l. */
						}
						else if (pcbfagb[EMA_CMP](p, ptmp[0]) < CBF_CMP_EQUAL) 
						{
							memcpy(ptmp[0], p, size);
							l = i; /* Get row index according to the minimal positive theta to l. */
						}
					}
				}
				
				if (l == paug->col) /* No valid theta can be calculated. */
					goto Lbl_Simplex_Done;
				
				/* Choose a variable to get out of base corresponding to theta and change the cost coefficient of base. */
				*(size_t *)strFetchValuePointerMatrix(pxbs, 0, l, sizeof(size_t)) = k + 1;
				memcpy(strFetchValuePointerMatrix(paug, _EMARI_COSTB, l, size), strFetchValuePointerMatrix(pdat, pdat->ln - 3, k, size), size);
				
				/* Do elementary row transformation on pdat to get the next table based on the central value dat[l][k]. */
				memcpy(ptmp[0], strFetchValuePointerMatrix(pdat, l, k, size), size);
				for (i = 0; i < pdat->col; ++i)
					pcbfagb[EMA_DIV](strFetchValuePointerMatrix(pdat, l, i, size), ptmp[0]);
				
				for (i = 0; i < pdat->ln - 3; ++i)
				{
					if (i != l)
					{
						memcpy(ptmp[0], strFetchValuePointerMatrix(pdat, i, k, size), size);
						memcpy(strFetchValuePointerMatrix(pdat, pdat->ln - 1, 0, size), strFetchValuePointerMatrix(pdat, l, 0, size), size * pdat->col);
						for (j = 0; j < pdat->col; ++j)
							pcbfagb[EMA_MUL](strFetchValuePointerMatrix(pdat, pdat->ln - 1, j, size), ptmp[0]);
						for (j = 0; j < pdat->col; ++j)
							pcbfagb[EMA_SUB](strFetchValuePointerMatrix(pdat, i, j, size), strFetchValuePointerMatrix(pdat, pdat->ln - 1, j, size));
					}
				}
				
				goto Lbl_Tally_Sigma;
			}
			else
				goto Lbl_Simplex_Done; /* Allocation failure. */
			
		Lbl_Output_Result:
			irpt = _ESR_ONE_OPTIMAL; /* One optimal solution. */
			for (i = 0; i < pdat->col - 1; ++i)
			{
				size_t d = i + 1;
				if (NULL == svBinarySearch(&d, strFetchValuePointerMatrix(pxbs, 1, 0, sizeof(size_t)), pxbs->col, sizeof(size_t), svCBFCompareSizeTInteger))
				{	/* dat[dat->ln - 2][i] is a non base sigma value. */
					if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](strFetchValuePointerMatrix(pdat, pdat->ln - 2, i, size), pnil)) /* dat[dat->ln - 2][i] is zero. */
					{
						irpt = _ESR_MULTIPAL; /* Multiple optimal solution. */
						break;
					}
				}
			}
			
			/* Clean output matrix. */
			for (p = prtn->arrz.pdata, memcpy(p, pnil, size), i = 1; i < prtn->col; ++i)
				memcpy(p + i * size, p + (i - 1) * size, size);
			l = prtn->col * size;
			memcpy(p + l, p, l); /* Fill the second row. */
			
			for (i = 0; i < pxbs->col; ++i)
			{
				j = *(size_t *)strFetchValuePointerMatrix(pxbs, 0, i, sizeof(size_t)) - 1;
				
				if (CBF_CMP_EQUAL == pcbfagb[EMA_CMP](strFetchValuePointerMatrix(pdat, pdat->ln - 3, j, size), pnbm))
				{
					irpt = _ESR_NONE; /* No solution. */
					goto Lbl_Simplex_Done;
				}
				
				memcpy(strFetchValuePointerMatrix(prtn, 0, j, size), strFetchValuePointerMatrix(pdat, i, pdat->col - 1, size), size);
				memcpy(strFetchValuePointerMatrix(prtn, 1, j, size), strFetchValuePointerMatrix(paug, _EMARI_COSTB,  i, size), size);
			}
					
		Lbl_Simplex_Done:
			if (irpt < _ESR_ONE_OPTIMAL)
			{
				strDeleteMatrix(prtn);
				prtn = NULL;
			}
			
			if (NULL != prpt) /* Assign prpt if possible. */
				*prpt = irpt;
			
			if (NULL != ptmpbf)
				free(ptmpbf);
			
			if (NULL != paug)
				strDeleteMatrix(paug);
			
			if (NULL != pxbs)
				strDeleteMatrix(pxbs);
			
			if (NULL != pdat)
				strDeleteMatrix(pdat);
			
			return prtn;
		}
	}
	return NULL;
}

/* Assume that we have a bit map that contains 4 lines and 5 columns.
 *         0 1 2 3 4
 * bm(0,x) 0 0 0 0 0
 * bm(1,x) 0 0 0.0 0
 * bm(2,x) 0 0 1 0 0
 * bm(3,x) 0.0 0 0 0
 *         0 0 0 0..
 * Bytes arranged in sequence, therefore this bit map has 3 consecutive bytes totally.
 * Practically, a bmap_block_t block is a size_t block which equals 2 bytes in a 16-bit system
 *  or 4 bytes in a 32-bit system or 8 bytes in a 64-bit system.
 * Endianness must be put in consideration either to calculate bits in a specific position, for instance,
 *  for a 32-bit little endian machine, the above mentioned map has a datum of value 0x0008_0000,
 *  as for a 64-bit little endian machine, the value is 0x0008_0000_0000_0000.
 */

/* Bit map block type. */
typedef size_t bmap_block_t;

/* Number of bits in a bit map block. */
#define BMAP_BLOCK_BIT (sizeof(bmap_block_t) * CHAR_BIT)

/* Pointer to a bit map block to index.
 * Usage: BMAP_BLOCK(pbm)[index] = (bmap_block_t)false;
 */
#define BMAP_BLOCK(pbmap_M) ((bmap_block_t *)(pbmap_M)->arrz.pdata)

/* Function name: strInitBMap
 * Description:   Initialize a bit matrix.
 * Parameters:
 *        pbm Pointer to a bit matrix you want to initialize.
 *         ln Number of lines in the bit matrix.
 *        col Number of columns in the bit matrix.
 *       bini true  to call memset to initialize the bit matrix as value bval.
 *            This parameter enables bval.
 *            false not to initialize the bit matrix to save execution time.
 *       bval Initialize all bits as true or false.
 * Return value:  Pointer to the buffer.
 * Caution:       Address of pbm Must Be Allocated first.
 */
void * strInitBMap(P_BITMAT pbm, size_t ln, size_t col, bool bini, bool bval)
{
	stdiv_t dr = stdiv(ln * col, BMAP_BLOCK_BIT); /* line number * column number / BMAP_BLOCK_BIT. */
	
	if (NULL == strInitArrayZ(&pbm->arrz, dr.rem ? dr.quot + 1 : dr.quot, BMAP_BLOCK_BIT))
	{
		pbm->ln = pbm->col = 0;
		return NULL;
	}
	
	if (bini)
		memset(pbm->arrz.pdata, bval ? ~(unsigned int)0 : (int)false, BMAP_BLOCK_BIT * pbm->arrz.num);
	
	pbm->ln  = ln;
	pbm->col = col;
	return pbm->arrz.pdata;
}

/* Function name: strFreeBMap_O
 * Description:   Retract a bit matrix.
 * Parameter:
 *       pbm Pointer to a bit matrix you want to fall it into disuse.
 * Return value:  N/A.
 * Caution:       Address of pbm Must Be Allocated first.
 * Tip:           This function can be macro inline to use strFreeBMap.
 */
void strFreeBMap_O(P_BITMAT pbm)
{
	strFreeMatrix(pbm);
}

/* Function name: strCreateBMap
 * Description:   Create a bit matrix.
 * Parameters:
 *         ln Number of lines in a bit matrix.
 *        col Number of columns in a bit matrix.
 *       bini true  to initialize the bit matrix as value bval.
 *            This parameter enables bval.
 *            false not to initialize the bit matrix to save execution time.
 *       bval Initialize all bits as value true or false.
 * Return value:  Pointer to a new created bit matrix.
 */
P_BITMAT strCreateBMap(size_t ln, size_t col, bool bini, bool bval)
{
	REGISTER P_BITMAT pbm = (P_BITMAT) malloc(sizeof(BITMAT));
	if (NULL != pbm)
	{
		if (NULL == strInitBMap(pbm, ln, col, bini, bval))
		{	/* Allocation failure. */
			free(pbm);
			pbm = NULL;
		}
	}
	return pbm;
}

/* Function name: strDeleteBMap_O
 * Description:   Delete a bit matrix.
 * Parameter:
 *       pbm Pointer to a bit matrix you want to release.
 * Return value:  N/A.
 * Caution:       Address of pbm Must Be Allocated first.
 * Tip:           This function can be macro inline to use strDeleteBMap.
 */
void strDeleteBMap_O(P_BITMAT pbm)
{
	strDeleteMatrix(pbm);
}

/* Function name: strCopyBMap_O
 * Description:   Copy a bit matrix from source to destination.
 * Parameters:
 *      pdest Pointer to the destination bit map whose content is a copy of source.
 *       psrc Pointer to the source of bit map to be copied.
 * Return value:  pdest->arrz.pdata
 *                If function returned NULL, it indicated a duplicating failure.
 * Caution:       After calling, the size of pdest->arrz equaled to the size of psrc->arrz.
 *                Address of pdest and psrc Must Be Allocated first.
 *                Destination and source shall not overlap.
 * Tip:           A macro version of this function named strCopyBMap_M is available.
 */
void * strCopyBMap_O(P_BITMAT pdest, P_BITMAT psrc)
{
	return strCopyMatrix(pdest, psrc, BMAP_BLOCK_BIT);
}

/* Function name: strCreateCopyBMap
 * Description:   Create a duplicate of a bit matrix/map from source.
 * Parameter:
 *      psrc Pointer to the source matrix to be copied.
 * Return value:  A new pointer points to duplicate map.
 *                If function returned NULL, it would indicate a duplicating failure.
 * Caution:       Address of psrc Must Be Allocated first.
 */
P_BITMAT strCreateCopyBMap(P_BITMAT psrc)
{
	REGISTER P_BITMAT prtn = strCreateBMap(psrc->ln, psrc->col, false, false);
	if (NULL != prtn)
		strCopyMatrix(prtn, psrc, BMAP_BLOCK_BIT);
	return prtn;
}

/* Function name: strGetBitBMap
 * Description:   Return the value from the specific position in a bit matrix.
 * Parameters:
 *        pbm Pointer to a bit matrix you want to operate with.
 *         ln Number of line in the bit matrix. Line number starts from 0.
 *        col Number of column in the bit matrix. Column number starts from 0.
 * Return value:  Either true or false at the specific line and column.
 *                If function returned value -1, it would indicate parameter ln or col is out of range.
 * Caution:       Address of pbm Must Be Allocated first.
 */
bool strGetBitBMap(P_BITMAT pbm, size_t ln, size_t col)
{
	if (SV_ASSERT(ln < pbm->ln && col < pbm->col))
	{	/* Right shift a bmap_block_t block to compare its least significant bit with 1. */
		stdiv_t dr = stdiv(ln * pbm->col + col + 1, BMAP_BLOCK_BIT);
		return BOOLIZE(0x1 & (BMAP_BLOCK(pbm)[dr.rem ? dr.quot : dr.quot - 1] >> (dr.rem ? BMAP_BLOCK_BIT - dr.rem : 0)));
	}
	return false; /* Over size. */
}

/* Function name: strSetBitBMap
 * Description:   Set value for a bit matrix onto the specific position.
 * Parameters:
 *        pbm Pointer to a bit matrix you want to operate.
 *         ln Number of line in the bit matrix. Line number starts from 0.
 *        col Number of column in the bit matrix. Column number starts from 0.
 * Return value:  true indicates operation succeeded.
 *                If function returned false, it would indicate parameter ln or col is out of range.
 * Caution:       Address of pbm Must Be Allocated first.
 */
bool strSetBitBMap(P_BITMAT pbm, size_t ln, size_t col, bool bval)
{
	if (SV_ASSERT(ln < pbm->ln && col < pbm->col))
	{
		REGISTER bmap_block_t t = 0x1;
		REGISTER size_t i;
		stdiv_t dr = stdiv(ln * pbm->col + col + 1, BMAP_BLOCK_BIT);
		
		/* Left shift t and pile it onto the specific bmap_block_t block. */
		t <<= (dr.rem ? BMAP_BLOCK_BIT - dr.rem : 0);
		i = dr.rem ? dr.quot : dr.quot - 1;
		
		BMAP_BLOCK(pbm)[i] = (bmap_block_t)
		(
			bval ?
			BMAP_BLOCK(pbm)[i] | t :
			BMAP_BLOCK(pbm)[i] & ~t
		);
		return true;
	}
	return false; /* Over size. */
}

/* Functions for sparse matrices are implemented bellow. */

/* Sectional function declarations. */
void   _strBITAdd (size_t idx, ptrdiff_t val,  P_ARRAY_Z parrz);
size_t _strBITSum (size_t idx, P_ARRAY_Z parrz);

/* This macro is used to get lowest bit plus one of an integer for Fenwick trees. */
#define _LOWBIT(x) (~(x) & ((x) + 1))

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _strBITAdd
 * Description:   Update array item and add new value.
 * Parameters:
 *        idx Index of the binary indexed tree array.
 *        val Incremental value which shall be added onto array item.
 *      parrz Pointer to Fenwick tree which is an array of size_t integers.
 * Return value:  N/A.
 */
void _strBITAdd(size_t idx, ptrdiff_t val, P_ARRAY_Z parrz)
{
	while (idx < strLevelArrayZ(parrz))
	{
		idx[(ptrdiff_t *)parrz->pdata] += val;
		idx += _LOWBIT(idx);
	}
}

/* Attention:     This Is An Internal Function. No Interface for Library Users.
 * Function name: _strBITSum
 * Description:   Locate an item in a Fenwick tree and return the count of the summary of [0, idx].
 * Parameters:
 *        idx Index of the binary indexed tree array.
 *      parrz Pointer to a Fenwick tree which is an array of size_t integers.
 * Return value:  Summary value.
 */
size_t _strBITSum(size_t idx, P_ARRAY_Z parrz)
{
	REGISTER size_t r = 0;
	while (~idx)
	{
		r += idx[(size_t *)parrz->pdata];
		idx -= _LOWBIT(idx);
	}
	return r;
}

/* Function name: strInitSparseMatrix
 * Description:   Initialize a sparse matrix.
 * Parameters:
 *       pbmx Pointer to a sparse matrix you want to initialize.
 *         ln Number of lines in the sparse matrix.
 *        col Number of columns in the sparse matrix.
 * Return value:  true  Initialization succeeded.
 *                false Initialization failed.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
bool strInitSparseMatrix(P_SPAMAT pmtx, size_t ln, size_t col)
{
	if (NULL != strInitArrayZ(&pmtx->bita, ln > 1 ? ln - 1 : ln, sizeof(size_t)))
		memset(pmtx->bita.pdata, 0, sizeof(size_t) * strLevelArrayZ(&pmtx->bita));
	strInitLinkedListSC(&pmtx->datlst);
	return NULL != strInitBMap(&pmtx->bmask, ln, col, true, false);
}

/* Function name: strFreeSparseMatrix
 * Description:   Retract a sparse matrix that is allocated by function strInitSparseMatrix.
 * Parameter:
 *      pmtx Pointer to a sparse matrix you want to release.
 * Return value:  N/A.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void strFreeSparseMatrix(P_SPAMAT pmtx)
{
	strFreeArrayZ(&pmtx->bita);
	strFreeBMap(&pmtx->bmask);
	strFreeLinkedListSC(&pmtx->datlst);
	pmtx->datlst = NULL;
}

/* Function name: strCreateSparseMatrix
 * Description:   Create a sparse matrix.
 * Parameters:
 *         ln Number of lines in a sparse matrix.
 *        col Number of columns in a sparse matrix.
 * Return value:  Pointer to the new created sparse matrix.
 */
P_SPAMAT strCreateSparseMatrix(size_t ln, size_t col)
{
	REGISTER P_SPAMAT pmtx = (P_SPAMAT) malloc(sizeof(SPAMAT));
	if (NULL != pmtx)
		strInitSparseMatrix(pmtx, ln, col);
	return pmtx;
}

/* Function name: strDeleteSparseMatrix
 * Description:   Delete a sparse matrix which is allocated by function strCreateSparseMatrix.
 * Parameter:
 *      pmtx Pointer to a sparse matrix you want to delete.
 * Return value:  N/A.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void strDeleteSparseMatrix(P_SPAMAT pmtx)
{
	strFreeSparseMatrix(pmtx);
	free(pmtx);
}

/* Function name: strCopySparseMatrix
 * Description:   Copy a sparse matrix from source to destination.
 * Parameters:
 *      pdest Pointer to the destination sparse matrix whose content is a copy of source.
 *       psrc Pointer to the source of the sparse matrix as a template to be copied from.
 *       size Size of each element in the source sparse matrix.
 * Return value:  If duplication succeeded, function would return the same pointer as pdest.
 *                If function returned NULL, it indicated a duplicating failure.
 * Caution:       Address of pdest and psrc Must Be Allocated first.
 *                Destination and source shall not overlap.
 */
P_SPAMAT strCopySparseMatrix(P_SPAMAT pdest, P_SPAMAT psrc, size_t size)
{
	if (pdest != psrc)
	{
		if (strLevelArrayZ(&pdest->bita) != strLevelArrayZ(&psrc->bita))
			if (NULL == strResizeArrayZ(&pdest->bita, strLevelArrayZ(&psrc->bita), sizeof(size_t)))
				return NULL; /* Can not resize Fenwick tree. */
		
		/* Copy embedded Fenwick tree in the first step. */
		if (0 != strLevelArrayZ(&psrc->bita) && 0 != strLevelArrayZ(&pdest->bita))
		{
			if (NULL == strCopyArrayZ(&pdest->bita, &psrc->bita, sizeof(size_t)))
				return NULL;
		}
		else
			return NULL; /* A corrupted Fenwick tree makes further procedure impossible. */
		
		/* Then copy embedded bit map in case if the Fenwick tree is valid. */
		if (NULL != strCopyBMap(&pdest->bmask, &psrc->bmask))
		{	/* Finally copy data in list. */
			if (pdest->datlst != psrc->datlst)
			{	/* In case data lists are not overlapped. */
				if (NULL != pdest->datlst)
				{
					strFreeLinkedListSC(&pdest->datlst); /* Free old data chain first. */
					pdest->datlst = NULL; /* No data in source to be copied from. It is an invalid but sensible sparse matrix. */
				}
				if (NULL != psrc->datlst)
					pdest->datlst = strCopyLinkedListSC(psrc->datlst, size);
			}
			return pdest;
		}
		return NULL;
	}
	return pdest;
}

/* Function name: strCreateCopySparseMatrix
 * Description:   Create a copy of a sparse matrix from source.
 * Parameters:
 *       psrc Pointer to the source of the sparse matrix to copy from.
 *       size Size of each element in the source sparse matrix.
 * Return value:  A new pointer points to a new allocated sparse matrix as a copy from psrc.
 *                If function returned NULL, it indicates a duplicating failure.
 * Caution:       Address of psrc Must Be Allocated first.
 */
P_SPAMAT strCreateCopySparseMatrix(P_SPAMAT psrc, size_t size)
{
	REGISTER P_SPAMAT prtn = strCreateSparseMatrix(psrc->bmask.ln, psrc->bmask.col);
	if (NULL != prtn)
	{
		if (NULL == strCopySparseMatrix(prtn, psrc, size))
			strDeleteSparseMatrix(prtn); /* Failed to resize the Fenwick tree of return, return NULL. */
		else
			return prtn;
	}
	return NULL;
}

/* Function name: strGetValueSparseMatrix
 * Description:   Return the value and its pointer from the specific position in a sparse matrix.
 * Parameters:
 *       pval Pointer to the buffer to store the value you want to get from the matrix.
 *            If pval equaled NULL, this function would not put value into buffer rather than return its pointer.
 *            (*) Especially, if a location in a sparse matrix were not assigned yet, function would return NULL,
 *            and function would NOT assign any data to the memory block that pval pointed.
 *       pmtx Pointer to a sparse matrix you want to operate with.
 *         ln Number of line in the sparse matrix. Line number starts from 0.
 *        col Number of column in the sparse matrix. Column number starts from 0.
 *       size Size of each element in the sparse matrix.
 * Return value:  Pointer to the value on the specific position in sparse matrix.
 *                If function returned NULL, it would indicate that parameter ln or col might be out of range or value is not assigned yet.
 * Caution:       Address of pmtx Must Be Allocated first.
 */
void * strGetValueSparseMatrix(void * pval, P_SPAMAT pmtx, size_t ln, size_t col, size_t size)
{
	if (SV_ASSERT(ln < pmtx->bmask.ln && col < pmtx->bmask.col))
	{
		stdiv_t dr = stdiv(ln * pmtx->bmask.col + col + 1, BMAP_BLOCK_BIT);
		REGISTER size_t a = BMAP_BLOCK_BIT - dr.rem;
		
		if (BOOLIZE(0x1 & (BMAP_BLOCK(&pmtx->bmask)[dr.rem ? dr.quot : dr.quot - 1] >> (dr.rem ? a : 0))))
		{	/* Item exists. */
			REGISTER size_t i, j, k = dr.quot, s = 0;
			REGISTER P_NODE_S pnode;
			
			if (dr.quot > 0 && ln > 0) /* More than 1 block needs to be counted. */
			{
				s = _strBITSum(ln - 1, &pmtx->bita); /* Count leading items. */
				if (dr.rem)
					k = dr.quot + 1;
			}
			
			/* Count the rest of items. */
			for (i = 1, j = dr.rem ? dr.rem : BMAP_BLOCK_BIT; i < j; ++i)
				if(BOOLIZE(0x1 & (BMAP_BLOCK(&pmtx->bmask)[k] >> (a + i))))
					++s;
			
			/* Fetch item's data. */
			if (NULL != (pnode = strLocateItemSC(pmtx->datlst, s)))
			{
				if (NULL != pval) /* Output value if necessary. */
					memcpy(pval, pnode->pdata, size);
				return pnode->pdata;
			}
		}
	}
	return NULL;
}

/* Function name: strSetValueSparseMatrix
 * Description:   Set value for a sparse matrix onto the specific position.
 * Parameters:
 *       pmtx Pointer to a sparse matrix you want to operate.
 *         ln Number of line in the sparse matrix. Line number starts from 0.
 *        col Number of column in the sparse matrix. Column number starts from 0.
 *       pval Pointer to the new value you want to set into the sparse matrix.
 *       size Size of each element in the sparse matrix.
 * Return value:  Pointer to the value in the sparse matrix you have set.
 * Caution:       Address of pmtx Must Be Allocated first.
 *                (*) If pval equals value NULL or size equals value 0,
 *                function would try to remove the existed item in a sparse matrix.
 */
void * strSetValueSparseMatrix(P_SPAMAT pmtx, size_t ln, size_t col, const void * pval, size_t size)
{
	if (SV_ASSERT(ln < pmtx->bmask.ln && col < pmtx->bmask.col))
	{
		stdiv_t dr = stdiv(ln * pmtx->bmask.col + col + 1, BMAP_BLOCK_BIT);
		REGISTER size_t i, j, k = dr.quot, s = 0, a = BMAP_BLOCK_BIT - dr.rem;
		REGISTER P_NODE_S pnode = NULL;
		
		if (dr.quot > 0 && ln > 0) /* More than 1 block needs to be counted. */
		{
			s = _strBITSum(ln - 1, &pmtx->bita); /* Count leading items. */
			if (dr.rem)
				k = dr.quot + 1;
		}
		
		/* Count the rest of items. */
		for (i = 1, j = dr.rem ? dr.rem : BMAP_BLOCK_BIT; i < j; ++i)
			if(BOOLIZE(0x1 & (BMAP_BLOCK(&pmtx->bmask)[k] >> (a + i))))
				++s;
		
		if (BOOLIZE(0x1 & (BMAP_BLOCK(&pmtx->bmask)[dr.rem ? dr.quot : dr.quot - 1] >> (dr.rem ? a : 0))))
		{	/* Item exists. */
			if (NULL != (pnode = strLocateItemSC(pmtx->datlst, s)))
			{
				if (NULL != pval && 0 != size)
					return memcpy(pnode->pdata, pval, size); /* Fetch item's data and alter it. */
				else
				{
					strDeleteNodeS(strRemoveItemLinkedListSC(&pmtx->datlst, pnode));
					/* Update the Fenwick tree. */
					_strBITAdd(ln, -1, &pmtx->bita);
					/* Clear bit mask. */
					strSetBitBMap(&pmtx->bmask, ln, col, false);
				}
			}
		}
		else if (NULL != pval && 0 != size) /* Insert new item. */
		{
			REGISTER P_NODE_S pnew = strCreateNodeS(pval, size);
			if (NULL != pnew)
			{
				if (NULL == pmtx->datlst) /* Assign new header. */
				{
					pnew->pnode  = NULL;
					pmtx->datlst = pnew;
				}
				else if (s > 0)
				{	/* Locate the previous item. */
					pnode = strLocateItemSC(pmtx->datlst, s - 1);
					pnew->pnode = pnode->pnode;
					pnode->pnode = pnew;
				}
				/* Sign a bit on bit mask. */
				if (strSetBitBMap(&pmtx->bmask, ln, col, true))
				{
					_strBITAdd(ln, +1, &pmtx->bita); /* Update the Fenwick tree. */
					return pnew->pdata;
				}
				else /* Can not set bit mask properly. */
				{
					if (pmtx->datlst == pnew)
						pmtx->datlst = NULL;
					else if (NULL != pnode)
						pnode->pnode = pnew->pnode;
					strDeleteNodeS(pnew);
				}
			}
		}
	}
	return NULL;
}

/* Function name: strFillSparseMatrix
 * Description:   Fill a sparse matrix into a common matrix.
 * Parameters:
 *      pdest Pointer to a common matrix you want to fill.
 *       psrc Pointer to a sparse matrix you want to fill into the common matrix.
 *       size Size of each element in the sparse matrix and the common matrix.
 * Return value:  true  Filling succeeded.
 *                false Filling failed.
 * Caution:       Address of pdest and psrc Must Be Allocated first.
 *                Users may need to set matrix pdest into an empty one by their own before invoking this function.
 *                Nevertheless, this function remains matrix elements untouched if they do not appear in the sparse one.
 *                (*) Line and column number of the common destination matrix shall
 *                greater than or equal to each value of the source sparse matrix.
 */
bool strFillSparseMatrix(P_MATRIX pdest, P_SPAMAT psrc, size_t size)
{
	if (SV_ASSERT(pdest->ln >= psrc->bmask.ln && pdest->col >= psrc->bmask.col))
	{
		REGISTER P_NODE_S pnode = psrc->datlst;
		REGISTER size_t i, j;
		
		/* Clean destination. */
		memset(pdest->arrz.pdata, 0, strLevelArrayZ(&pdest->arrz) * size);
		
		/* Fill destination. */
		for (i = 0; i < psrc->bmask.ln; ++i)
			for (j = 0; j < psrc->bmask.col; ++j)
				if (strGetBitBMap(&psrc->bmask, i, j))
					strSetValueMatrix(pdest, i, j, pnode->pdata, size), pnode = pnode->pnode;
		
		return true;
	}
	return false;
}


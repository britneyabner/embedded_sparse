#include "es_gaxpy.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void test_gaxpy_csc(void)
{
    es_csc_t A =
    {
        .nrows = 4,
        .ncols = 4,
        .data = (es_float_t *)malloc(4*4*sizeof(es_float_t)),
        .cptr = (es_index_t *)malloc(5*sizeof(es_float_t)),
        .max = 4*4,
        .ridx = (es_index_t *)malloc(4*4*sizeof(es_index_t))
    };
    es_csc_t C =
    {
        .nrows = 4,
        .ncols = 4,
        .data = (es_float_t *)malloc(4*4*sizeof(es_float_t)),
        .cptr = (es_index_t *)malloc(5*sizeof(es_float_t)),
        .max = 4*4,
        .ridx = (es_index_t *)malloc(4*4*sizeof(es_index_t))
    };

    es_float_t *x = (es_float_t *)malloc(4*sizeof(es_float_t));
    for(es_index_t i = 0; i < A.nrows; i++)
    {
        x[i] = 1.0 * (i+1);
    }
    es_float_t *y = (es_float_t *)malloc(4*sizeof(es_float_t));

    A.data[0] = 1.0;
    A.data[1] = 1.0;
    A.data[2] = 1.0;
    A.data[3] = 1.0;
    
    A.ridx[0] = 0;
    A.ridx[1] = 1;
    A.ridx[2] = 2;
    A.ridx[3] = 3;

    A.cptr[0] = 0;
    A.cptr[1] = 1;
    A.cptr[2] = 2;
    A.cptr[3] = 3;
    A.cptr[4] = 4;

    es_gaxpy_csc(&A, x, y);

    for(es_index_t i = 0; i < A.nrows; i++)
    {
        printf("%.2f\r\n", y[i]);
    }
}

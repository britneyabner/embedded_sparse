#include "es_add.h"
#include "es_types.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

static inline void test_add_csc(void)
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
    es_csc_t B =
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

    B.data[0] = 1.0;
    B.data[1] = 1.0;
    B.data[2] = 1.0;
    B.data[3] = 1.0;

    B.ridx[0] = 0;
    B.ridx[1] = 3;
    B.ridx[2] = 3;
    B.ridx[3] = 1;

    B.cptr[0] = 0;
    B.cptr[1] = 0;
    B.cptr[2] = 2;
    B.cptr[3] = 3;
    B.cptr[4] = 4;

    es_add_csc_ws_t ws =
    {
        .data = (es_float_t *)malloc(4*sizeof(es_float_t)),
        .marks = (es_int_t *)malloc(4 * sizeof(es_int_t)),
        .max = 4
    };

    int status = es_add_csc(&ws, &C, &A, &B, 3, 2);
    assert(status == ES_STATUS_OK);

    for(es_index_t i = 0; i < 7; i++)
    {
        printf("%.2f %d %d\r\n", C.data[i], C.ridx[i], C.cptr[i]);
    }
}

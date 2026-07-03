#include "es_scatter.h"
#include "es_types.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>

static inline void test_scatter_csc(void)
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

    es_scatter_csc_ctx_t ctx =
    {
        .C = &C,
        .data = (es_float_t *)malloc(4*sizeof(es_float_t)),
        .marks = (es_int_t *)calloc(4, sizeof(es_int_t )),
        .nz = 0
    };

    A.data[0] = 1.0;
    A.data[1] = 1.0;
    A.data[2] = 1.0;
    A.data[3] = 1.0;
    
    A.ridx[0] = 0;
    A.ridx[1] = 1;
    A.ridx[2] = 3;
    A.ridx[3] = 3;

    A.cptr[0] = 0;
    A.cptr[1] = 0;
    A.cptr[2] = 2;
    A.cptr[3] = 3;
    A.cptr[4] = 4;
    
    es_status_t status = ES_STATUS_OK;
    for(es_index_t j = 0; j < 4; j++)
    {
        C.cptr[j] = ctx.nz;
        status = es_scatter_csc(&ctx, &A, j, 2.0, j+1);
        assert(status == ES_STATUS_OK);
        for(es_index_t p = C.cptr[j]; p < ctx.nz; p++)
        {
            C.data[p] = ctx.data[C.ridx[p]];
        }
    }

    for(es_index_t i = 0; i < 4; i++)
    {
        printf("%.2f %d %d\r\n", C.data[i], C.ridx[i], C.cptr[i]);
    }
}

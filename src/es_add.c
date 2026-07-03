#include "es_add.h"

#include "es_scatter.h"
#include "es_types.h"
#include "es_utils.h"

es_status_t es_add_csc(
    es_add_csc_ws_t *ws,
    es_csc_t *C,
    const es_csc_t *A,
    const es_csc_t *B,
    es_float_t alpha,
    es_float_t beta)
{
    if(!es_dim_eq_csc(A, B))
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }
    if(!es_dim_eq_csc(A, C))
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }

    if(ws->max < A->nrows)
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }

    for(es_size_t i = 0; i < ws->max; i++)
    {
        ws->data[i] = 0.0;
        ws->marks[i] = 0;
    }
    es_scatter_csc_ctx_t ctx =
    {
        .data = ws->data,
        .marks = ws->marks,
        .C = C,
        .nz = 0,
    };

    for(es_index_t j = 0; j < A->ncols; j++)
    {
        C->cptr[j] = ctx.nz;
        (void)es_scatter_csc(&ctx, A, j, alpha, j+1);
        (void)es_scatter_csc(&ctx, B, j, beta, j+1);
        for(es_index_t p = C->cptr[j]; p < ctx.nz; p++)
        {
            C->data[p] = ctx.data[C->ridx[p]];
        }
    }
    C->cptr[A->ncols] = ctx.nz;

    return ES_STATUS_OK;
}

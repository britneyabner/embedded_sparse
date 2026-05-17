#include "es_scatter.h"
#include "es_types.h"
#include "es_utils.h"
#include <stddef.h>

es_status_t es_scatter_csr(
    es_scatter_csr_ctx_t *ctx,
    const es_csr_t *A,
    es_index_t row,
    es_float_t beta)
{
    es_csr_t *C = ctx->C;

    if(!es_dim_eq_csr(A, C))
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }

    es_index_t *Ap = A->rptr;
    es_index_t *Aj = A->cidx;
    es_float_t *Ax = A->data;
    es_index_t *Cj = C->cidx;

    for(es_index_t p = Ap[row]; p < Ap[row+1]; p++)
    {
        es_index_t j = Aj[p];
        if(ctx->marks[j] < ctx->mark)
        {
            ctx->marks[j] = ctx->mark;
            Cj[ctx->nz++] = j;
            ctx->data[j] = beta * Ax[j];
        }
        else
        {
            ctx->data[j] += beta * Ax[j];
        }
    }

    return ES_STATUS_OK;
}

es_status_t es_scatter_csc(
    es_scatter_csc_ctx_t *ctx,
    const es_csc_t *A,
    es_index_t col,
    es_float_t beta)
{
    es_csc_t *C = ctx->C;

    if(!es_dim_eq_csc(A, C))
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }

    es_index_t *Ap = A->cptr;
    es_index_t *Ai = A->ridx;
    es_float_t *Ax = A->data;
    es_index_t *Ci = C->ridx;

    for(es_index_t p = Ap[col]; p < Ap[col+1]; p++)
    {
        es_index_t i = Ai[p];
        if(ctx->marks[i] < ctx->mark)
        {
            ctx->marks[i] = ctx->mark;
            Ci[ctx->nz++] = i;
            ctx->data[i] = beta * Ax[p];
        }
        else
        {
            ctx->data[i] += beta * Ax[p];
        }
    }

    return ES_STATUS_OK;
}

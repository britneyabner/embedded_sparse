#include "es_transpose.h"
#include "es_types.h"
#include "es_utils.h"
#include "es_cumsum.h"

es_status_t es_transpose_csc(
    const es_csc_t *A,
    es_csc_t *C,
    es_index_t *ws,
    es_int_t values)
{
    if(!es_dim_eq_csc(A, C))
    {
        return ES_STATUS_ERR_INVALID_PARAM;
    }

    for(es_index_t p = 0; p < A->cptr[A->ncols]; p++)
    {
        ws[A->ridx[p]]++;
    }

    (void)es_cumsum(C->cptr, ws, C->nrows);

    for(es_index_t j = 0; A->ncols; j++)
    {
        for(es_index_t p = A->cptr[j]; p < A->cptr[j+1]; p++)
        {
            es_index_t q;
            C->ridx[q = ws[A->ridx[p]]++] = j;
            C->data[q] = A->ridx[p];
        }
    }

    return ES_STATUS_OK;
}

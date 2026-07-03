#include "es_gaxpy.h"

void es_gaxpy_csc(
    const es_csc_t *A,
    const es_float_t *x,
    es_float_t *y)
{
    for(es_index_t i = 0; i < A->nrows; i++)
    {
        y[i] = 0.0;
    }

    for(es_index_t j = 0; j < A->ncols; j++)
    {
        for(es_index_t p = A->cptr[j]; p < A->cptr[j+1]; p++)
        {
            y[A->ridx[p]] += A->data[p] * x[j];
        }
    }
}



#ifndef ES_SCATTER_H_
#define ES_SCATTER_H_

#include "es_types.h"

typedef struct
{
    es_csr_t *C;
    es_size_t nz;
    es_float_t *data; /**< len = C->nrows */
    es_int_t *marks; /**< len = C->nrows */
    es_int_t mark;
}es_scatter_csr_ctx_t;

typedef struct
{
    es_csc_t *C;
    es_size_t nz;
    es_float_t *data; /**< len = C->ncols */
    es_int_t *marks; /**< len = C->ncols */
    es_int_t mark;
}es_scatter_csc_ctx_t;

es_status_t es_scatter_csr(
    es_scatter_csr_ctx_t *ctx,
    const es_csr_t *A,
    es_index_t row,
    es_float_t beta);

es_status_t es_scatter_csc(
    es_scatter_csc_ctx_t *ctx,
    const es_csc_t *A,
    es_index_t col,
    es_float_t beta);

#endif // ES_SCATTER_H_

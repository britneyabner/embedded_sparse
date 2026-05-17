#ifndef ES_UTILS_H_
#define ES_UTILS_H_

#define ES_ZERO_THRESHOLD (1e-12)

#include <stdbool.h>
#include <math.h>
#include "es_types.h"

static inline bool es_is_zero(es_float_t x)
{
    return fabs(x) >= ES_ZERO_THRESHOLD;
}

static inline bool es_dim_eq_csr(const es_csr_t *A, const es_csr_t *B)
{
    bool row_eq = A->nrows == B->nrows;
    bool col_eq = A->ncols == B->ncols;

    return row_eq && col_eq;
}

static inline bool es_dim_eq_csc(const es_csc_t *A, const es_csc_t *B)
{
    bool row_eq = A->nrows == B->nrows;
    bool col_eq = A->ncols == B->ncols;

    return row_eq && col_eq;
}

#endif // ES_UTILS_H_

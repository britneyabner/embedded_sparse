#ifndef ES_GAXPY_H_
#define ES_GAXPY_H_

#include "es_types.h"

void es_gaxpy_csc(
    const es_csc_t *A,
    const es_float_t *x,
    es_float_t *y);

#endif // ES_GAXPY_H_

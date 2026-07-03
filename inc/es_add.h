#ifndef ES_ADD_H_
#define ES_ADD_H_

#include "es_types.h"

typedef struct es_add_csc_ws
{
    es_float_t *data;
    es_int_t *marks;
    es_size_t max;
}es_add_csc_ws_t;

es_status_t es_add_csc(
    es_add_csc_ws_t *ws,
    es_csc_t *C,
    const es_csc_t *A,
    const es_csc_t *B,
    es_float_t alpha,
    es_float_t beta);

#endif // ES_ADD_H_

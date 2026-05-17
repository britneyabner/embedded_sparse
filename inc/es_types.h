#ifndef ES_TYPES_H_
#define ES_TYPES_H_

#include <stdint.h>

typedef float es_float_t;
typedef uint16_t es_index_t;
typedef uint32_t es_size_t;
typedef int16_t es_int_t;

typedef enum
{
    ES_STATUS_OK = 0,
    ES_STATUS_ERR_OVERFLOW = 1,
    ES_STATUS_ERR_INVALID_PARAM = 2,
}es_status_t;

/** Dense matrix stucture */
typedef struct
{
    es_size_t nrows;
    es_size_t ncols;
    es_float_t *data; // len = nrows*ncols
}es_dense_t;

/** Compressed sprase row matrix structure */
typedef struct
{
    es_size_t nrows;
    es_size_t ncols;
    es_size_t max;
    es_index_t *cidx; /**< len = max */
    es_index_t *rptr; /**<  len = nrows + 1 */
    es_float_t *data; /**< len = max */
}es_csr_t;

/** Compressed sparse column matrix structure */
typedef struct
{
    es_size_t nrows;
    es_size_t ncols;
    es_size_t max;
    es_index_t *ridx; /**< len = max */
    es_index_t *cptr; /**< len = ncols + 1 */
    es_float_t *data; /**< len = max */
}es_csc_t;

#endif // ES_TYPES_H_

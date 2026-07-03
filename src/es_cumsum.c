#include "es_cumsum.h"

es_float_t es_cumsum(es_index_t *p, es_index_t *c, es_size_t n)
{
    es_index_t nz = 0;
    es_float_t nz2 = 0.0;

    for(es_int_t i = 0; i < n; i++)
    {
        p[i] = nz;
        nz += c[i];
        nz2 += c[i];
        c[i] = p[i];
    }

    p[n] = nz;

    return nz2;
}

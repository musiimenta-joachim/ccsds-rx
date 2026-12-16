#ifndef CCSDS_RX_TEST_H
#define CCSDS_RX_TEST_H

#include <stdio.h>
#include <stdlib.h>

#define TEST_ASSERT(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "ASSERT FAILED: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

#define TEST_ASSERT_EQ_U32(got, want) do { \
    unsigned long long _got = (unsigned long long)(got); \
    unsigned long long _want = (unsigned long long)(want); \
    if (_got != _want) { \
        fprintf(stderr, "ASSERT FAILED: %s == %s (got=%llu want=%llu) (%s:%d)\n", \
                #got, #want, _got, _want, __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

#define TEST_ASSERT_EQ_MEM(got, want, n) do { \
    const unsigned char *_g = (const unsigned char *)(got); \
    const unsigned char *_w = (const unsigned char *)(want); \
    for (size_t _i = 0; _i < (size_t)(n); _i++) { \
        if (_g[_i] != _w[_i]) { \
            fprintf(stderr, "ASSERT FAILED: memory mismatch at %u (got=0x%02X want=0x%02X) (%s:%d)\n", \
                    (unsigned)_i, (unsigned)_g[_i], (unsigned)_w[_i], __FILE__, __LINE__); \
            return 1; \
        } \
    } \
} while (0)

#endif /* CCSDS_RX_TEST_H */

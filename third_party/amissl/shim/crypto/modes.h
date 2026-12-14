/* Shim for the Benchwork build of gcm128.c: the GCM part of OpenSSL's
   internal crypto/modes.h, without the byte-swap asm that no m68k build
   selects.  From OpenSSL 4.1.1, Apache License 2.0 (../../LICENSE). */
#include <stdint.h>

#include <openssl/modes.h>

#define U64(C) C##ULL

#define STRICT_ALIGNMENT 1

#define GETU32(p) ((uint32_t)(p)[0] << 24 | (uint32_t)(p)[1] << 16 | (uint32_t)(p)[2] << 8 | (uint32_t)(p)[3])
#define PUTU32(p, v) ((p)[0] = (uint8_t)((v) >> 24), (p)[1] = (uint8_t)((v) >> 16), (p)[2] = (uint8_t)((v) >> 8), (p)[3] = (uint8_t)(v))

/*- GCM definitions */ typedef struct {
    uint64_t hi, lo;
} u128;

typedef void (*gcm_init_fn)(u128 Htable[16], const uint64_t H[2]);
typedef void (*gcm_ghash_fn)(uint64_t Xi[2], const u128 Htable[16], const uint8_t *inp, size_t len);
typedef void (*gcm_gmult_fn)(uint64_t Xi[2], const u128 Htable[16]);
struct gcm_funcs_st {
    gcm_init_fn ginit;
    gcm_ghash_fn ghash;
    gcm_gmult_fn gmult;
};

struct gcm128_context {
    /* Following 6 names follow names in GCM specification */
    union {
        uint64_t u[2];
        uint32_t d[4];
        uint8_t c[16];
        size_t t[16 / sizeof(size_t)];
    } Yi, EKi, EK0, len, Xi, H;
    /*
     * Relative position of Yi, EKi, EK0, len, Xi, H and pre-computed Htable is
     * used in some assembler modules, i.e. don't change the order!
     */
    u128 Htable[16];
    struct gcm_funcs_st funcs;
    unsigned int mres, ares;
    block128_f block;
    void *key;
#if !defined(OPENSSL_SMALL_FOOTPRINT)
    unsigned char Xn[48];
#endif
};

void ossl_gcm_init_4bit(u128 Htable[16], const uint64_t H[2]);
void ossl_gcm_ghash_4bit(uint64_t Xi[2], const u128 Htable[16],
    const uint8_t *inp, size_t len);
void ossl_gcm_gmult_4bit(uint64_t Xi[2], const u128 Htable[16]);

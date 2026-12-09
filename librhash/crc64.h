/* crc64.h - interface for CRC-64/ECMA-182, CRC-64/NVME, CRC-64/WE, CRC-64/XZ */
#ifndef LIBRHASH_CRC64_H
#define LIBRHASH_CRC64_H
#include "ustd.h"

#ifdef __cplusplus
extern "C" {
#endif

#define crc64_block_size 8
#define crc64_hash_size  8

typedef uint64_t crc64_ctx;

/* initialize, update and finalize functions */
void rhash_crc64_init(crc64_ctx* ctx);
void rhash_crc64_ecma182_update(crc64_ctx* ctx, const unsigned char* msg, size_t size);
void rhash_crc64_nvme_update(crc64_ctx* ctx, const unsigned char* msg, size_t size);
void rhash_crc64_we_update(crc64_ctx* ctx, const unsigned char* msg, size_t size);
void rhash_crc64_xz_update(crc64_ctx* ctx, const unsigned char* msg, size_t size);
void rhash_crc64_final(crc64_ctx* ctx, unsigned char* result);

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* LIBRHASH_CRC64_H */

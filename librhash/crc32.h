/* SPDX-License-Identifier: 0BSD */

/*
 * \file       crc32.h
 * \brief      Interface for CRC32 and CRC32C.
*/
#ifndef LIBRHASH_CRC32_H
#define LIBRHASH_CRC32_H
#if !defined(DISABLE_CRC32) && !defined(DISABLE_CRC32C)

#include "ustd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* hash functions */

# define crc32_block_size 8
# define crc32_hash_size  8

typedef uint32_t crc32_ctx;
void rhash_crc32_init(crc32_ctx* ctx);
void rhash_crc32_final(crc32_ctx* ctx, unsigned char* result);
#define rhash_crc32c_init  rhash_crc32_init
#define rhash_crc32c_final rhash_crc32_final

#ifndef DISABLE_CRC32
void rhash_crc32_update(crc32_ctx* ctx, const unsigned char* msg, size_t size);
uint32_t rhash_crc32(const unsigned char* msg, size_t size, uint32_t crc_init);
#endif

#ifndef DISABLE_CRC32C
void rhash_crc32c_update(crc32_ctx* ctx, const unsigned char* msg, size_t size);
uint32_t rhash_crc32c(const unsigned char* msg, size_t size, uint32_t crc_init);
#endif

#ifdef __cplusplus
} /* extern "C" */
#endif /* __cplusplus */

#endif /* !defined(DISABLE_CRC32) && !defined(DISABLE_CRC32C) */
#endif /* LIBRHASH_CRC32_H */

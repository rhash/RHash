/* crc64.h - implementation of CRC-64/ECMA-182, CRC-64/WE and CRC-64/NVME.
 *
 * Copyright (c) 2026, Aleksey Kravchenko <rhash.admin@gmail.com>
 *
 * Permission to use, copy, modify, and/or distribute this software for any
 * purpose with or without fee is hereby granted.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
 * REGARD TO THIS SOFTWARE  INCLUDING ALL IMPLIED WARRANTIES OF  MERCHANTABILITY
 * AND FITNESS.  IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
 * INDIRECT,  OR CONSEQUENTIAL DAMAGES  OR ANY DAMAGES WHATSOEVER RESULTING FROM
 * LOSS OF USE,  DATA OR PROFITS,  WHETHER IN AN ACTION OF CONTRACT,  NEGLIGENCE
 * OR OTHER TORTIOUS ACTION,  ARISING OUT OF  OR IN CONNECTION  WITH THE USE  OR
 * PERFORMANCE OF THIS SOFTWARE.
 *
 * CRC-64/ECMA-182 is a widely-used 64-bit Cyclic Redundancy Check algorithm
 * defined by the ECMA-182 standard.
 *
 * CRC-64/WE is a 64-bit Cyclic Redundancy Check algorithm named after
 * its author Wolfgang Ehrhardt. It uses the same polynomial as
 * CRC-64/ECMA-182 (0x42F0E1EBA9EA3693) but with
 * initial value 0xFFFFFFFFFFFFFFFF and final XOR 0xFFFFFFFFFFFFFFFF.
 * No bit reflection is applied.
 *
 * CRC-64/NVME is a 64-bit Cyclic Redundancy Check algorithm defined by the
 * NVM Express NVM Command Set Specification (Revision 1.0d, December 2023).
 * It is implemented by Linux Kernel and is used as default checksum algorithm
 * by AWS S3.
 */

#include "crc64.h"
#include "byte_order.h"

/**
 * Initialize context before calculating hash.
 *
 * @param ctx context to initialize
 */
void rhash_crc64_init(crc64_ctx* ctx)
{
	*ctx = 0;
}

/**
 * Store calculated hash into the given array.
 *
 * @param ctx the algorithm context containing current hashing state
 * @param result calculated hash in binary form
 */
void rhash_crc64_final(crc64_ctx* ctx, unsigned char* result)
{
	if (result) {
	uint64_t crc = *ctx;
#if defined(CPU_IA32) || defined(CPU_X64)
		/* intel CPUs support assigment with non aligned pointers */
		*(uint64_t*)result = be2me_64(crc);
#else
		/* architecture independent storing of CRC-64 as big-endian result  */
		result[0] = (unsigned char)(crc >> 56);
		result[1] = (unsigned char)(crc >> 48);
		result[2] = (unsigned char)(crc >> 40);
		result[3] = (unsigned char)(crc >> 32);
		result[4] = (unsigned char)(crc >> 24);
		result[5] = (unsigned char)(crc >> 16);
		result[6] = (unsigned char)(crc >> 8);
		result[7] = (unsigned char)(crc);
#endif
	}
}

static const uint64_t crc64_ecma182_table[256] =
{
	I64(0x0000000000000000), I64(0x42f0e1eba9ea3693), I64(0x85e1c3d753d46d26), I64(0xc711223cfa3e5bb5),
	I64(0x493366450e42ecdf), I64(0x0bc387aea7a8da4c), I64(0xccd2a5925d9681f9), I64(0x8e224479f47cb76a),
	I64(0x9266cc8a1c85d9be), I64(0xd0962d61b56fef2d), I64(0x17870f5d4f51b498), I64(0x5577eeb6e6bb820b),
	I64(0xdb55aacf12c73561), I64(0x99a54b24bb2d03f2), I64(0x5eb4691841135847), I64(0x1c4488f3e8f96ed4),
	I64(0x663d78ff90e185ef), I64(0x24cd9914390bb37c), I64(0xe3dcbb28c335e8c9), I64(0xa12c5ac36adfde5a),
	I64(0x2f0e1eba9ea36930), I64(0x6dfeff5137495fa3), I64(0xaaefdd6dcd770416), I64(0xe81f3c86649d3285),
	I64(0xf45bb4758c645c51), I64(0xb6ab559e258e6ac2), I64(0x71ba77a2dfb03177), I64(0x334a9649765a07e4),
	I64(0xbd68d2308226b08e), I64(0xff9833db2bcc861d), I64(0x388911e7d1f2dda8), I64(0x7a79f00c7818eb3b),
	I64(0xcc7af1ff21c30bde), I64(0x8e8a101488293d4d), I64(0x499b3228721766f8), I64(0x0b6bd3c3dbfd506b),
	I64(0x854997ba2f81e701), I64(0xc7b97651866bd192), I64(0x00a8546d7c558a27), I64(0x4258b586d5bfbcb4),
	I64(0x5e1c3d753d46d260), I64(0x1cecdc9e94ace4f3), I64(0xdbfdfea26e92bf46), I64(0x990d1f49c77889d5),
	I64(0x172f5b3033043ebf), I64(0x55dfbadb9aee082c), I64(0x92ce98e760d05399), I64(0xd03e790cc93a650a),
	I64(0xaa478900b1228e31), I64(0xe8b768eb18c8b8a2), I64(0x2fa64ad7e2f6e317), I64(0x6d56ab3c4b1cd584),
	I64(0xe374ef45bf6062ee), I64(0xa1840eae168a547d), I64(0x66952c92ecb40fc8), I64(0x2465cd79455e395b),
	I64(0x3821458aada7578f), I64(0x7ad1a461044d611c), I64(0xbdc0865dfe733aa9), I64(0xff3067b657990c3a),
	I64(0x711223cfa3e5bb50), I64(0x33e2c2240a0f8dc3), I64(0xf4f3e018f031d676), I64(0xb60301f359dbe0e5),
	I64(0xda050215ea6c212f), I64(0x98f5e3fe438617bc), I64(0x5fe4c1c2b9b84c09), I64(0x1d14202910527a9a),
	I64(0x93366450e42ecdf0), I64(0xd1c685bb4dc4fb63), I64(0x16d7a787b7faa0d6), I64(0x5427466c1e109645),
	I64(0x4863ce9ff6e9f891), I64(0x0a932f745f03ce02), I64(0xcd820d48a53d95b7), I64(0x8f72eca30cd7a324),
	I64(0x0150a8daf8ab144e), I64(0x43a04931514122dd), I64(0x84b16b0dab7f7968), I64(0xc6418ae602954ffb),
	I64(0xbc387aea7a8da4c0), I64(0xfec89b01d3679253), I64(0x39d9b93d2959c9e6), I64(0x7b2958d680b3ff75),
	I64(0xf50b1caf74cf481f), I64(0xb7fbfd44dd257e8c), I64(0x70eadf78271b2539), I64(0x321a3e938ef113aa),
	I64(0x2e5eb66066087d7e), I64(0x6cae578bcfe24bed), I64(0xabbf75b735dc1058), I64(0xe94f945c9c3626cb),
	I64(0x676dd025684a91a1), I64(0x259d31cec1a0a732), I64(0xe28c13f23b9efc87), I64(0xa07cf2199274ca14),
	I64(0x167ff3eacbaf2af1), I64(0x548f120162451c62), I64(0x939e303d987b47d7), I64(0xd16ed1d631917144),
	I64(0x5f4c95afc5edc62e), I64(0x1dbc74446c07f0bd), I64(0xdaad56789639ab08), I64(0x985db7933fd39d9b),
	I64(0x84193f60d72af34f), I64(0xc6e9de8b7ec0c5dc), I64(0x01f8fcb784fe9e69), I64(0x43081d5c2d14a8fa),
	I64(0xcd2a5925d9681f90), I64(0x8fdab8ce70822903), I64(0x48cb9af28abc72b6), I64(0x0a3b7b1923564425),
	I64(0x70428b155b4eaf1e), I64(0x32b26afef2a4998d), I64(0xf5a348c2089ac238), I64(0xb753a929a170f4ab),
	I64(0x3971ed50550c43c1), I64(0x7b810cbbfce67552), I64(0xbc902e8706d82ee7), I64(0xfe60cf6caf321874),
	I64(0xe224479f47cb76a0), I64(0xa0d4a674ee214033), I64(0x67c58448141f1b86), I64(0x253565a3bdf52d15),
	I64(0xab1721da49899a7f), I64(0xe9e7c031e063acec), I64(0x2ef6e20d1a5df759), I64(0x6c0603e6b3b7c1ca),
	I64(0xf6fae5c07d3274cd), I64(0xb40a042bd4d8425e), I64(0x731b26172ee619eb), I64(0x31ebc7fc870c2f78),
	I64(0xbfc9838573709812), I64(0xfd39626eda9aae81), I64(0x3a28405220a4f534), I64(0x78d8a1b9894ec3a7),
	I64(0x649c294a61b7ad73), I64(0x266cc8a1c85d9be0), I64(0xe17dea9d3263c055), I64(0xa38d0b769b89f6c6),
	I64(0x2daf4f0f6ff541ac), I64(0x6f5faee4c61f773f), I64(0xa84e8cd83c212c8a), I64(0xeabe6d3395cb1a19),
	I64(0x90c79d3fedd3f122), I64(0xd2377cd44439c7b1), I64(0x15265ee8be079c04), I64(0x57d6bf0317edaa97),
	I64(0xd9f4fb7ae3911dfd), I64(0x9b041a914a7b2b6e), I64(0x5c1538adb04570db), I64(0x1ee5d94619af4648),
	I64(0x02a151b5f156289c), I64(0x4051b05e58bc1e0f), I64(0x87409262a28245ba), I64(0xc5b073890b687329),
	I64(0x4b9237f0ff14c443), I64(0x0962d61b56fef2d0), I64(0xce73f427acc0a965), I64(0x8c8315cc052a9ff6),
	I64(0x3a80143f5cf17f13), I64(0x7870f5d4f51b4980), I64(0xbf61d7e80f251235), I64(0xfd913603a6cf24a6),
	I64(0x73b3727a52b393cc), I64(0x31439391fb59a55f), I64(0xf652b1ad0167feea), I64(0xb4a25046a88dc879),
	I64(0xa8e6d8b54074a6ad), I64(0xea16395ee99e903e), I64(0x2d071b6213a0cb8b), I64(0x6ff7fa89ba4afd18),
	I64(0xe1d5bef04e364a72), I64(0xa3255f1be7dc7ce1), I64(0x64347d271de22754), I64(0x26c49cccb40811c7),
	I64(0x5cbd6cc0cc10fafc), I64(0x1e4d8d2b65facc6f), I64(0xd95caf179fc497da), I64(0x9bac4efc362ea149),
	I64(0x158e0a85c2521623), I64(0x577eeb6e6bb820b0), I64(0x906fc95291867b05), I64(0xd29f28b9386c4d96),
	I64(0xcedba04ad0952342), I64(0x8c2b41a1797f15d1), I64(0x4b3a639d83414e64), I64(0x09ca82762aab78f7),
	I64(0x87e8c60fded7cf9d), I64(0xc51827e4773df90e), I64(0x020905d88d03a2bb), I64(0x40f9e43324e99428),
	I64(0x2cffe7d5975e55e2), I64(0x6e0f063e3eb46371), I64(0xa91e2402c48a38c4), I64(0xebeec5e96d600e57),
	I64(0x65cc8190991cb93d), I64(0x273c607b30f68fae), I64(0xe02d4247cac8d41b), I64(0xa2dda3ac6322e288),
	I64(0xbe992b5f8bdb8c5c), I64(0xfc69cab42231bacf), I64(0x3b78e888d80fe17a), I64(0x7988096371e5d7e9),
	I64(0xf7aa4d1a85996083), I64(0xb55aacf12c735610), I64(0x724b8ecdd64d0da5), I64(0x30bb6f267fa73b36),
	I64(0x4ac29f2a07bfd00d), I64(0x08327ec1ae55e69e), I64(0xcf235cfd546bbd2b), I64(0x8dd3bd16fd818bb8),
	I64(0x03f1f96f09fd3cd2), I64(0x41011884a0170a41), I64(0x86103ab85a2951f4), I64(0xc4e0db53f3c36767),
	I64(0xd8a453a01b3a09b3), I64(0x9a54b24bb2d03f20), I64(0x5d45907748ee6495), I64(0x1fb5719ce1045206),
	I64(0x919735e51578e56c), I64(0xd367d40ebc92d3ff), I64(0x1476f63246ac884a), I64(0x568617d9ef46bed9),
	I64(0xe085162ab69d5e3c), I64(0xa275f7c11f7768af), I64(0x6564d5fde549331a), I64(0x279434164ca30589),
	I64(0xa9b6706fb8dfb2e3), I64(0xeb46918411358470), I64(0x2c57b3b8eb0bdfc5), I64(0x6ea7525342e1e956),
	I64(0x72e3daa0aa188782), I64(0x30133b4b03f2b111), I64(0xf7021977f9cceaa4), I64(0xb5f2f89c5026dc37),
	I64(0x3bd0bce5a45a6b5d), I64(0x79205d0e0db05dce), I64(0xbe317f32f78e067b), I64(0xfcc19ed95e6430e8),
	I64(0x86b86ed5267cdbd3), I64(0xc4488f3e8f96ed40), I64(0x0359ad0275a8b6f5), I64(0x41a94ce9dc428066),
	I64(0xcf8b0890283e370c), I64(0x8d7be97b81d4019f), I64(0x4a6acb477bea5a2a), I64(0x089a2aacd2006cb9),
	I64(0x14dea25f3af9026d), I64(0x562e43b4931334fe), I64(0x913f6188692d6f4b), I64(0xd3cf8063c0c759d8),
	I64(0x5dedc41a34bbeeb2), I64(0x1f1d25f19d51d821), I64(0xd80c07cd676f8394), I64(0x9afce626ce85b507)
};

/**
 * @brief Updates the CRC-64/ECMA-182 hash with a message chunk.
 *
 * Can be called repeatedly with chunks of the message to be hashed.
 *
 * @param[in,out] ctx Pointer to the algorithm context structure,
 *                    which must be initialized by rhash_crc64_init()
 *                    before the first call.
 * @param[in] msg Pointer to the message chunk data (binary bytes).
 * @param[in] size Length of the message chunk in bytes.
 *                 If size is 0, the function does nothing.
 *
 * @pre ctx must not be NULL and point to a valid, initialized context.
 * @pre If size > 0, msg must not be NULL.
 */
void rhash_crc64_ecma182_update(crc64_ctx* ctx, const unsigned char* msg, size_t size)
{
	uint64_t crc = *ctx;
	size_t i;
	for (i = 0; i < size; i++)
		crc = crc64_ecma182_table[((crc >> 56) ^ msg[i]) & 0xff] ^ (crc << 8);
	*ctx = crc;
}

/**
 * @brief Updates the CRC-64/WE hash with a message chunk.
 *
 * Can be called repeatedly with chunks of the message to be hashed.
 *
 * @param[in,out] ctx Pointer to the algorithm context structure,
 *                    which must be initialized by rhash_crc64_init()
 *                    before the first call.
 * @param[in] msg Pointer to the message chunk data (binary bytes).
 * @param[in] size Length of the message chunk in bytes.
 *                 If size is 0, the function does nothing.
 *
 * @pre ctx must not be NULL and point to a valid, initialized context.
 * @pre If size > 0, msg must not be NULL.
 */
void rhash_crc64_we_update(crc64_ctx* ctx, const unsigned char* msg, size_t size)
{
	*ctx ^= I64(0xffffffffffffffff);
	rhash_crc64_ecma182_update(ctx, msg, size);
	*ctx ^= I64(0xffffffffffffffff);
}

static uint64_t const crc64_nvme_table[256] = {
	I64(0xd5da5047efec8728), I64(0xaab4a08fdfd90e51), I64(0x2b07b1d78f8795da), I64(0x5469411fbfb21ca3),
	I64(0x1cb8b53477ad31a7), I64(0x63d645fc4798b8de), I64(0xe26554a417c62355), I64(0x9d0ba46c27f3aa2c),
	I64(0x73c6bcf387f8795d), I64(0x0ca84c3bb7cdf024), I64(0x8d1b5d63e7936baf), I64(0xf275adabd7a6e2d6),
	I64(0xbaa459801fb9cfd2), I64(0xc5caa9482f8c46ab), I64(0x4479b8107fd2dd20), I64(0x3b1748d84fe75459),
	I64(0xad3aaf7c6752e8a9), I64(0xd2545fb4576761d0), I64(0x53e74eec0739fa5b), I64(0x2c89be24370c7322),
	I64(0x64584a0fff135e26), I64(0x1b36bac7cf26d75f), I64(0x9a85ab9f9f784cd4), I64(0xe5eb5b57af4dc5ad),
	I64(0x0b2643c80f4616dc), I64(0x7448b3003f739fa5), I64(0xf5fba2586f2d042e), I64(0x8a9552905f188d57),
	I64(0xc244a6bb9707a053), I64(0xbd2a5673a732292a), I64(0x3c99472bf76cb2a1), I64(0x43f7b7e3c7593bd8),
	I64(0x241bae30fe90582a), I64(0x5b755ef8cea5d153), I64(0xdac64fa09efb4ad8), I64(0xa5a8bf68aecec3a1),
	I64(0xed794b4366d1eea5), I64(0x9217bb8b56e467dc), I64(0x13a4aad306bafc57), I64(0x6cca5a1b368f752e),
	I64(0x820742849684a65f), I64(0xfd69b24ca6b12f26), I64(0x7cdaa314f6efb4ad), I64(0x03b453dcc6da3dd4),
	I64(0x4b65a7f70ec510d0), I64(0x340b573f3ef099a9), I64(0xb5b846676eae0222), I64(0xcad6b6af5e9b8b5b),
	I64(0x5cfb510b762e37ab), I64(0x2395a1c3461bbed2), I64(0xa226b09b16452559), I64(0xdd4840532670ac20),
	I64(0x9599b478ee6f8124), I64(0xeaf744b0de5a085d), I64(0x6b4455e88e0493d6), I64(0x142aa520be311aaf),
	I64(0xfae7bdbf1e3ac9de), I64(0x85894d772e0f40a7), I64(0x043a5c2f7e51db2c), I64(0x7b54ace74e645255),
	I64(0x338558cc867b7f51), I64(0x4ceba804b64ef628), I64(0xcd58b95ce6106da3), I64(0xb2364994d625e4da),
	I64(0x02808afa9582aa47), I64(0x7dee7a32a5b7233e), I64(0xfc5d6b6af5e9b8b5), I64(0x83339ba2c5dc31cc),
	I64(0xcbe26f890dc31cc8), I64(0xb48c9f413df695b1), I64(0x353f8e196da80e3a), I64(0x4a517ed15d9d8743),
	I64(0xa49c664efd965432), I64(0xdbf29686cda3dd4b), I64(0x5a4187de9dfd46c0), I64(0x252f7716adc8cfb9),
	I64(0x6dfe833d65d7e2bd), I64(0x129073f555e26bc4), I64(0x932362ad05bcf04f), I64(0xec4d926535897936),
	I64(0x7a6075c11d3cc5c6), I64(0x050e85092d094cbf), I64(0x84bd94517d57d734), I64(0xfbd364994d625e4d),
	I64(0xb30290b2857d7349), I64(0xcc6c607ab548fa30), I64(0x4ddf7122e51661bb), I64(0x32b181ead523e8c2),
	I64(0xdc7c997575283bb3), I64(0xa31269bd451db2ca), I64(0x22a178e515432941), I64(0x5dcf882d2576a038),
	I64(0x151e7c06ed698d3c), I64(0x6a708ccedd5c0445), I64(0xebc39d968d029fce), I64(0x94ad6d5ebd3716b7),
	I64(0xf341748d84fe7545), I64(0x8c2f8445b4cbfc3c), I64(0x0d9c951de49567b7), I64(0x72f265d5d4a0eece),
	I64(0x3a2391fe1cbfc3ca), I64(0x454d61362c8a4ab3), I64(0xc4fe706e7cd4d138), I64(0xbb9080a64ce15841),
	I64(0x555d9839ecea8b30), I64(0x2a3368f1dcdf0249), I64(0xab8079a98c8199c2), I64(0xd4ee8961bcb410bb),
	I64(0x9c3f7d4a74ab3dbf), I64(0xe3518d82449eb4c6), I64(0x62e29cda14c02f4d), I64(0x1d8c6c1224f5a634),
	I64(0x8ba18bb60c401ac4), I64(0xf4cf7b7e3c7593bd), I64(0x757c6a266c2b0836), I64(0x0a129aee5c1e814f),
	I64(0x42c36ec59401ac4b), I64(0x3dad9e0da4342532), I64(0xbc1e8f55f46abeb9), I64(0xc3707f9dc45f37c0),
	I64(0x2dbd67026454e4b1), I64(0x52d397ca54616dc8), I64(0xd3608692043ff643), I64(0xac0e765a340a7f3a),
	I64(0xe4df8271fc15523e), I64(0x9bb172b9cc20db47), I64(0x1a0263e19c7e40cc), I64(0x656c9329ac4bc9b5),
	I64(0x4fb6c36e43a74e9d), I64(0x30d833a67392c7e4), I64(0xb16b22fe23cc5c6f), I64(0xce05d23613f9d516),
	I64(0x86d4261ddbe6f812), I64(0xf9bad6d5ebd3716b), I64(0x7809c78dbb8deae0), I64(0x076737458bb86399),
	I64(0xe9aa2fda2bb3b0e8), I64(0x96c4df121b863991), I64(0x1777ce4a4bd8a21a), I64(0x68193e827bed2b63),
	I64(0x20c8caa9b3f20667), I64(0x5fa63a6183c78f1e), I64(0xde152b39d3991495), I64(0xa17bdbf1e3ac9dec),
	I64(0x37563c55cb19211c), I64(0x4838cc9dfb2ca865), I64(0xc98bddc5ab7233ee), I64(0xb6e52d0d9b47ba97),
	I64(0xfe34d92653589793), I64(0x815a29ee636d1eea), I64(0x00e938b633338561), I64(0x7f87c87e03060c18),
	I64(0x914ad0e1a30ddf69), I64(0xee24202993385610), I64(0x6f973171c366cd9b), I64(0x10f9c1b9f35344e2),
	I64(0x582835923b4c69e6), I64(0x2746c55a0b79e09f), I64(0xa6f5d4025b277b14), I64(0xd99b24ca6b12f26d),
	I64(0xbe773d1952db919f), I64(0xc119cdd162ee18e6), I64(0x40aadc8932b0836d), I64(0x3fc42c4102850a14),
	I64(0x7715d86aca9a2710), I64(0x087b28a2faafae69), I64(0x89c839faaaf135e2), I64(0xf6a6c9329ac4bc9b),
	I64(0x186bd1ad3acf6fea), I64(0x670521650afae693), I64(0xe6b6303d5aa47d18), I64(0x99d8c0f56a91f461),
	I64(0xd10934dea28ed965), I64(0xae67c41692bb501c), I64(0x2fd4d54ec2e5cb97), I64(0x50ba2586f2d042ee),
	I64(0xc697c222da65fe1e), I64(0xb9f932eaea507767), I64(0x384a23b2ba0eecec), I64(0x4724d37a8a3b6595),
	I64(0x0ff5275142244891), I64(0x709bd7997211c1e8), I64(0xf128c6c1224f5a63), I64(0x8e463609127ad31a),
	I64(0x608b2e96b271006b), I64(0x1fe5de5e82448912), I64(0x9e56cf06d21a1299), I64(0xe1383fcee22f9be0),
	I64(0xa9e9cbe52a30b6e4), I64(0xd6873b2d1a053f9d), I64(0x57342a754a5ba416), I64(0x285adabd7a6e2d6f),
	I64(0x98ec19d339c963f2), I64(0xe782e91b09fcea8b), I64(0x6631f84359a27100), I64(0x195f088b6997f879),
	I64(0x518efca0a188d57d), I64(0x2ee00c6891bd5c04), I64(0xaf531d30c1e3c78f), I64(0xd03dedf8f1d64ef6),
	I64(0x3ef0f56751dd9d87), I64(0x419e05af61e814fe), I64(0xc02d14f731b68f75), I64(0xbf43e43f0183060c),
	I64(0xf7921014c99c2b08), I64(0x88fce0dcf9a9a271), I64(0x094ff184a9f739fa), I64(0x7621014c99c2b083),
	I64(0xe00ce6e8b1770c73), I64(0x9f6216208142850a), I64(0x1ed10778d11c1e81), I64(0x61bff7b0e12997f8),
	I64(0x296e039b2936bafc), I64(0x5600f35319033385), I64(0xd7b3e20b495da80e), I64(0xa8dd12c379682177),
	I64(0x46100a5cd963f206), I64(0x397efa94e9567b7f), I64(0xb8cdebccb908e0f4), I64(0xc7a31b04893d698d),
	I64(0x8f72ef2f41224489), I64(0xf01c1fe77117cdf0), I64(0x71af0ebf2149567b), I64(0x0ec1fe77117cdf02),
	I64(0x692de7a428b5bcf0), I64(0x1643176c18803589), I64(0x97f0063448deae02), I64(0xe89ef6fc78eb277b),
	I64(0xa04f02d7b0f40a7f), I64(0xdf21f21f80c18306), I64(0x5e92e347d09f188d), I64(0x21fc138fe0aa91f4),
	I64(0xcf310b1040a14285), I64(0xb05ffbd87094cbfc), I64(0x31ecea8020ca5077), I64(0x4e821a4810ffd90e),
	I64(0x0653ee63d8e0f40a), I64(0x793d1eabe8d57d73), I64(0xf88e0ff3b88be6f8), I64(0x87e0ff3b88be6f81),
	I64(0x11cd189fa00bd371), I64(0x6ea3e857903e5a08), I64(0xef10f90fc060c183), I64(0x907e09c7f05548fa),
	I64(0xd8affdec384a65fe), I64(0xa7c10d24087fec87), I64(0x26721c7c5821770c), I64(0x591cecb46814fe75),
	I64(0xb7d1f42bc81f2d04), I64(0xc8bf04e3f82aa47d), I64(0x490c15bba8743ff6), I64(0x3662e5739841b68f),
	I64(0x7eb31158505e9b8b), I64(0x01dde190606b12f2), I64(0x806ef0c830358979), I64(0xff00000000000000)
};

/**
 * @brief Updates the CRC-64/NVME hash with a message chunk.
 *
 * Can be called repeatedly with chunks of the message to be hashed.
 *
 * @param[in,out] ctx Pointer to the algorithm context structure,
 *                    which must be initialized by rhash_crc64_init()
 *                    before the first call.
 * @param[in] msg Pointer to the message chunk data (binary bytes).
 * @param[in] size Length of the message chunk in bytes.
 *                 If size is 0, the function does nothing.
 *
 * @pre ctx must not be NULL and point to a valid, initialized context.
 * @pre If size > 0, msg must not be NULL.
 */
void rhash_crc64_nvme_update(crc64_ctx* ctx, const unsigned char* msg, size_t size)
{
	uint64_t crc = *ctx;
	size_t i;
	for (i = 0; i < size; i++)
		crc = crc64_nvme_table[(crc ^ msg[i]) & 0xff] ^ (crc >> 8);
	*ctx = crc;
}

/* Table generated from reflected (LSB-first) polynomial 0xc96c5795d7870f42. */
static const uint64_t crc64_xz_table[256] =
{
	I64(0x0000000000000000), I64(0xb32e4cbe03a75f6f), I64(0xf4843657a840a05b), I64(0x47aa7ae9abe7ff34),
	I64(0x7bd0c384ff8f5e33), I64(0xc8fe8f3afc28015c), I64(0x8f54f5d357cffe68), I64(0x3c7ab96d5468a107),
	I64(0xf7a18709ff1ebc66), I64(0x448fcbb7fcb9e309), I64(0x0325b15e575e1c3d), I64(0xb00bfde054f94352),
	I64(0x8c71448d0091e255), I64(0x3f5f08330336bd3a), I64(0x78f572daa8d1420e), I64(0xcbdb3e64ab761d61),
	I64(0x7d9ba13851336649), I64(0xceb5ed8652943926), I64(0x891f976ff973c612), I64(0x3a31dbd1fad4997d),
	I64(0x064b62bcaebc387a), I64(0xb5652e02ad1b6715), I64(0xf2cf54eb06fc9821), I64(0x41e11855055bc74e),
	I64(0x8a3a2631ae2dda2f), I64(0x39146a8fad8a8540), I64(0x7ebe1066066d7a74), I64(0xcd905cd805ca251b),
	I64(0xf1eae5b551a2841c), I64(0x42c4a90b5205db73), I64(0x056ed3e2f9e22447), I64(0xb6409f5cfa457b28),
	I64(0xfb374270a266cc92), I64(0x48190ecea1c193fd), I64(0x0fb374270a266cc9), I64(0xbc9d3899098133a6),
	I64(0x80e781f45de992a1), I64(0x33c9cd4a5e4ecdce), I64(0x7463b7a3f5a932fa), I64(0xc74dfb1df60e6d95),
	I64(0x0c96c5795d7870f4), I64(0xbfb889c75edf2f9b), I64(0xf812f32ef538d0af), I64(0x4b3cbf90f69f8fc0),
	I64(0x774606fda2f72ec7), I64(0xc4684a43a15071a8), I64(0x83c230aa0ab78e9c), I64(0x30ec7c140910d1f3),
	I64(0x86ace348f355aadb), I64(0x3582aff6f0f2f5b4), I64(0x7228d51f5b150a80), I64(0xc10699a158b255ef),
	I64(0xfd7c20cc0cdaf4e8), I64(0x4e526c720f7dab87), I64(0x09f8169ba49a54b3), I64(0xbad65a25a73d0bdc),
	I64(0x710d64410c4b16bd), I64(0xc22328ff0fec49d2), I64(0x85895216a40bb6e6), I64(0x36a71ea8a7ace989),
	I64(0x0adda7c5f3c4488e), I64(0xb9f3eb7bf06317e1), I64(0xfe5991925b84e8d5), I64(0x4d77dd2c5823b7ba),
	I64(0x64b62bcaebc387a1), I64(0xd7986774e864d8ce), I64(0x90321d9d438327fa), I64(0x231c512340247895),
	I64(0x1f66e84e144cd992), I64(0xac48a4f017eb86fd), I64(0xebe2de19bc0c79c9), I64(0x58cc92a7bfab26a6),
	I64(0x9317acc314dd3bc7), I64(0x2039e07d177a64a8), I64(0x67939a94bc9d9b9c), I64(0xd4bdd62abf3ac4f3),
	I64(0xe8c76f47eb5265f4), I64(0x5be923f9e8f53a9b), I64(0x1c4359104312c5af), I64(0xaf6d15ae40b59ac0),
	I64(0x192d8af2baf0e1e8), I64(0xaa03c64cb957be87), I64(0xeda9bca512b041b3), I64(0x5e87f01b11171edc),
	I64(0x62fd4976457fbfdb), I64(0xd1d305c846d8e0b4), I64(0x96797f21ed3f1f80), I64(0x2557339fee9840ef),
	I64(0xee8c0dfb45ee5d8e), I64(0x5da24145464902e1), I64(0x1a083bacedaefdd5), I64(0xa9267712ee09a2ba),
	I64(0x955cce7fba6103bd), I64(0x267282c1b9c65cd2), I64(0x61d8f8281221a3e6), I64(0xd2f6b4961186fc89),
	I64(0x9f8169ba49a54b33), I64(0x2caf25044a02145c), I64(0x6b055fede1e5eb68), I64(0xd82b1353e242b407),
	I64(0xe451aa3eb62a1500), I64(0x577fe680b58d4a6f), I64(0x10d59c691e6ab55b), I64(0xa3fbd0d71dcdea34),
	I64(0x6820eeb3b6bbf755), I64(0xdb0ea20db51ca83a), I64(0x9ca4d8e41efb570e), I64(0x2f8a945a1d5c0861),
	I64(0x13f02d374934a966), I64(0xa0de61894a93f609), I64(0xe7741b60e174093d), I64(0x545a57dee2d35652),
	I64(0xe21ac88218962d7a), I64(0x5134843c1b317215), I64(0x169efed5b0d68d21), I64(0xa5b0b26bb371d24e),
	I64(0x99ca0b06e7197349), I64(0x2ae447b8e4be2c26), I64(0x6d4e3d514f59d312), I64(0xde6071ef4cfe8c7d),
	I64(0x15bb4f8be788911c), I64(0xa6950335e42fce73), I64(0xe13f79dc4fc83147), I64(0x521135624c6f6e28),
	I64(0x6e6b8c0f1807cf2f), I64(0xdd45c0b11ba09040), I64(0x9aefba58b0476f74), I64(0x29c1f6e6b3e0301b),
	I64(0xc96c5795d7870f42), I64(0x7a421b2bd420502d), I64(0x3de861c27fc7af19), I64(0x8ec62d7c7c60f076),
	I64(0xb2bc941128085171), I64(0x0192d8af2baf0e1e), I64(0x4638a2468048f12a), I64(0xf516eef883efae45),
	I64(0x3ecdd09c2899b324), I64(0x8de39c222b3eec4b), I64(0xca49e6cb80d9137f), I64(0x7967aa75837e4c10),
	I64(0x451d1318d716ed17), I64(0xf6335fa6d4b1b278), I64(0xb199254f7f564d4c), I64(0x02b769f17cf11223),
	I64(0xb4f7f6ad86b4690b), I64(0x07d9ba1385133664), I64(0x4073c0fa2ef4c950), I64(0xf35d8c442d53963f),
	I64(0xcf273529793b3738), I64(0x7c0979977a9c6857), I64(0x3ba3037ed17b9763), I64(0x888d4fc0d2dcc80c),
	I64(0x435671a479aad56d), I64(0xf0783d1a7a0d8a02), I64(0xb7d247f3d1ea7536), I64(0x04fc0b4dd24d2a59),
	I64(0x3886b22086258b5e), I64(0x8ba8fe9e8582d431), I64(0xcc0284772e652b05), I64(0x7f2cc8c92dc2746a),
	I64(0x325b15e575e1c3d0), I64(0x8175595b76469cbf), I64(0xc6df23b2dda1638b), I64(0x75f16f0cde063ce4),
	I64(0x498bd6618a6e9de3), I64(0xfaa59adf89c9c28c), I64(0xbd0fe036222e3db8), I64(0x0e21ac88218962d7),
	I64(0xc5fa92ec8aff7fb6), I64(0x76d4de52895820d9), I64(0x317ea4bb22bfdfed), I64(0x8250e80521188082),
	I64(0xbe2a516875702185), I64(0x0d041dd676d77eea), I64(0x4aae673fdd3081de), I64(0xf9802b81de97deb1),
	I64(0x4fc0b4dd24d2a599), I64(0xfceef8632775faf6), I64(0xbb44828a8c9205c2), I64(0x086ace348f355aad),
	I64(0x34107759db5dfbaa), I64(0x873e3be7d8faa4c5), I64(0xc094410e731d5bf1), I64(0x73ba0db070ba049e),
	I64(0xb86133d4dbcc19ff), I64(0x0b4f7f6ad86b4690), I64(0x4ce50583738cb9a4), I64(0xffcb493d702be6cb),
	I64(0xc3b1f050244347cc), I64(0x709fbcee27e418a3), I64(0x3735c6078c03e797), I64(0x841b8ab98fa4b8f8),
	I64(0xadda7c5f3c4488e3), I64(0x1ef430e13fe3d78c), I64(0x595e4a08940428b8), I64(0xea7006b697a377d7),
	I64(0xd60abfdbc3cbd6d0), I64(0x6524f365c06c89bf), I64(0x228e898c6b8b768b), I64(0x91a0c532682c29e4),
	I64(0x5a7bfb56c35a3485), I64(0xe955b7e8c0fd6bea), I64(0xaeffcd016b1a94de), I64(0x1dd181bf68bdcbb1),
	I64(0x21ab38d23cd56ab6), I64(0x9285746c3f7235d9), I64(0xd52f0e859495caed), I64(0x6601423b97329582),
	I64(0xd041dd676d77eeaa), I64(0x636f91d96ed0b1c5), I64(0x24c5eb30c5374ef1), I64(0x97eba78ec690119e),
	I64(0xab911ee392f8b099), I64(0x18bf525d915feff6), I64(0x5f1528b43ab810c2), I64(0xec3b640a391f4fad),
	I64(0x27e05a6e926952cc), I64(0x94ce16d091ce0da3), I64(0xd3646c393a29f297), I64(0x604a2087398eadf8),
	I64(0x5c3099ea6de60cff), I64(0xef1ed5546e415390), I64(0xa8b4afbdc5a6aca4), I64(0x1b9ae303c601f3cb),
	I64(0x56ed3e2f9e224471), I64(0xe5c372919d851b1e), I64(0xa26908783662e42a), I64(0x114744c635c5bb45),
	I64(0x2d3dfdab61ad1a42), I64(0x9e13b115620a452d), I64(0xd9b9cbfcc9edba19), I64(0x6a978742ca4ae576),
	I64(0xa14cb926613cf817), I64(0x1262f598629ba778), I64(0x55c88f71c97c584c), I64(0xe6e6c3cfcadb0723),
	I64(0xda9c7aa29eb3a624), I64(0x69b2361c9d14f94b), I64(0x2e184cf536f3067f), I64(0x9d36004b35545910),
	I64(0x2b769f17cf112238), I64(0x9858d3a9ccb67d57), I64(0xdff2a94067518263), I64(0x6cdce5fe64f6dd0c),
	I64(0x50a65c93309e7c0b), I64(0xe388102d33392364), I64(0xa4226ac498dedc50), I64(0x170c267a9b79833f),
	I64(0xdcd7181e300f9e5e), I64(0x6ff954a033a8c131), I64(0x28532e49984f3e05), I64(0x9b7d62f79be8616a),
	I64(0xa707db9acf80c06d), I64(0x14299724cc279f02), I64(0x5383edcd67c06036), I64(0xe0ada17364673f59)
};


/**
 * @brief Updates the CRC-64/XZ hash with a message chunk.
 *
 * Can be called repeatedly with chunks of the message to be hashed.
 *
 * @param[in,out] ctx Pointer to the algorithm context structure,
 *                    which must be initialized by rhash_crc64_init()
 *                    before the first call.
 * @param[in] msg Pointer to the message chunk data (binary bytes).
 * @param[in] size Length of the message chunk in bytes.
 *                 If size is 0, the function does nothing.
 *
 * @pre ctx must not be NULL and point to a valid, initialized context.
 * @pre If size > 0, msg must not be NULL.
 */
void rhash_crc64_xz_update(crc64_ctx* ctx, const unsigned char* msg, size_t size)
{
	uint64_t crc = *ctx ^ I64(0xffffffffffffffff);
	size_t i;
	for (i = 0; i < size; i++)
		crc = crc64_xz_table[(crc ^ msg[i]) & 0xff] ^ (crc >> 8);
	*ctx = crc ^ I64(0xffffffffffffffff);
}

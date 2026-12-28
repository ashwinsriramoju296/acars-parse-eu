/* ACARS Parse EU tests. Original: libacars (MIT). See LICENSE.md. */
#include <assert.h>
#include <stdio.h>
#include "euacars_crc.h"

int main(void) {
    const uint8_t msg[] = "ACARS EU TEST";
    uint16_t crc = euacars_crc16_arinc(msg, (uint32_t)(sizeof(msg) - 1), 0xFFFF);

    /* CRC-16/CCITT-FALSE reference vector: "123456789" -> 0x29B1 */
    const uint8_t vec[] = "123456789";
    assert(euacars_crc16_arinc(vec, 9, 0xFFFF) == 0x29B1);

    /* Empty block returns the init value. */
    assert(euacars_crc16_arinc(msg, 0, 0xFFFF) == 0xFFFF);

    /* Changing one bit changes the CRC. */
    uint8_t flipped[sizeof(msg)];
    for (unsigned i = 0; i < sizeof(msg); i++) {
        flipped[i] = msg[i];
    }
    flipped[0] ^= 0x01;
    assert(euacars_crc16_arinc(flipped, 13, 0xFFFF) != crc);

    /* Block check: append big-endian CRC and verify it passes. */
    uint8_t block[16];
    for (unsigned i = 0; i < 13; i++) {
        block[i] = msg[i];
    }
    block[13] = (uint8_t)(crc >> 8);
    block[14] = (uint8_t)(crc & 0xFF);
    assert(euacars_check_block(block, 15) == 1);

    /* Corrupt the payload and verify the block check fails. */
    block[0] ^= 0x01;
    assert(euacars_check_block(block, 15) == 0);

    /* Too short blocks are rejected. */
    assert(euacars_check_block(block, 2) == 0);

    printf("euacars_crc: 6 tests passed\n");
    return 0;
}

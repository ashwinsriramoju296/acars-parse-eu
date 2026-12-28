/* ACARS Parse EU helper. Original: libacars (MIT). See LICENSE.md. */
#include "euacars_crc.h"

uint16_t euacars_crc16_arinc(const uint8_t *data, uint32_t len, uint16_t crc_init) {
    uint16_t crc = crc_init;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x8000) {
                crc = (uint16_t)((crc << 1) ^ 0x1021);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

int euacars_check_block(const uint8_t *block, uint32_t total_len) {
    if (total_len < 3) {
        return 0;
    }
    uint32_t payload_len = total_len - 2;
    uint16_t expected = euacars_crc16_arinc(block, payload_len, 0xFFFF);
    uint16_t found = ((uint16_t)block[payload_len] << 8) | block[payload_len + 1];
    return expected == found ? 1 : 0;
}

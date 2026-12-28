/* ACARS Parse EU helper. Original: libacars (MIT). See LICENSE.md. */
#ifndef EUDEPLOY_EUACARS_CRC_H
#define EUDEPLOY_EUACARS_CRC_H

#include <stdint.h>

/* ARINC 622 CRC-16: poly 0x1021, no reflection, caller supplies the init value. */
uint16_t euacars_crc16_arinc(const uint8_t *data, uint32_t len, uint16_t crc_init);

/* Returns 1 when the data block matches the trailing 2-byte big-endian CRC. */
int euacars_check_block(const uint8_t *block, uint32_t total_len);

#endif

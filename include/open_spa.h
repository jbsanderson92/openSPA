/*
 * open_spa.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openSPA)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_SPA_H
#define OPEN_SPA_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SPA_DIAG_RX_ID        0x25Bu
#define SPA_DIAG_TX_ID        0x65Bu
#define SPA_UUDT_TX_ID        0x55Bu
#define SPA_DIAG_ADDR         0x61u
#define SPA_IBUS_CHIME_ID     0x183u
#define SPA_IBUS_DIST_ID      0x500u

#define SPA_LOADER_BASE_ADDR  0x000500u
#define SPA_LOADER_SIZE_BYTES 542u
#define SPA_APP_R0_BASE_ADDR  0x001000u
#define SPA_APP_R1_BASE_ADDR  0x00DEC0u
#define SPA_APP_R1_SIZE_BYTES 60u
#define SPA_SPS_CHUNK_BYTES   128u
#define SPA_SEC_ALGO_ID       0xFF00u

typedef struct {
    uint8_t status_flags;
    uint8_t zone_left_outer;
    uint8_t zone_center;
    uint8_t zone_right_outer;
    bool    active_reverse;
    bool    fault_active;
} spa_status_t;

static inline bool spa_decode_0x500(const uint8_t *d, uint8_t dlc, spa_status_t *out) {
    if (!d || !out || dlc < 4u) return false;
    out->status_flags     = d[0];
    out->active_reverse   = (d[0] & 0x01u) != 0u;
    out->fault_active     = (d[0] & 0x80u) != 0u;
    out->zone_left_outer  = d[1];
    out->zone_center      = d[2];
    out->zone_right_outer = d[3];
    return true;
}

static inline void spa_build_rd34_zero(uint8_t pdu[6]) {
    memset(pdu, 0, 6u);
    pdu[0] = 0x34u;
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_SPA_H */

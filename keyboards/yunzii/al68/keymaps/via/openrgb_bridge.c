// SPDX-License-Identifier: GPL-2.0-or-later
// Lets OpenRGB ("QMK VialRGB") share VIA's raw HID channel.
#include "quantum.h"
#include "raw_hid.h"
#include "via.h"
#include "vialrgb.h"

bool via_command_kb(uint8_t *data, uint8_t length) {
    if (data[0] == 0xFE && data[1] == 0x00) { // Vial "get keyboard ID"
        const uint8_t uid[8] = {0x41, 0x4C, 0x36, 0x38, 0x9C, 0x2E, 0x71, 0x05};
        memset(data, 0, length);
        data[0] = 6;  // Vial protocol version
        data[12] = 1; // VialRGB supported
        memcpy(&data[4], uid, sizeof(uid));
    } else if (data[0] == id_custom_get_value && data[1] >= 0x40 && data[1] <= 0x44) {
        vialrgb_get_value(data, length);
    } else if (data[0] == id_custom_set_value && (data[1] == 0x41 || data[1] == 0x42)) {
        vialrgb_set_value(data, length);
    } else {
        return false; // everything else is normal VIA
    }
    raw_hid_send(data, length);
    return true;
}

// Function: je_ui_0044b5e0
// Address:  0x0044b5e0 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:06:26.187Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044b5e0
/*
 * Notes:
 * UI menu flag mutator (UI_GUI_Menus.cpp, sub_0044b5e0): takes a menu/command index 0..19 and applies one of six bit-masks to the flags dword at this+0 (this+1 byte for two cases), defaulting to no-op for 20.. and out-of-range. Clears: bit4 of dword (case0), bits 0/4 of the low byte of the second byte (cases14/3), bit0 of dword (case17); masks flags down to 0x111111 (case15) or 0x11001111 (case19). Called from je_game_00448bd0. Useful for modding menu state bits; treat flags as a packed bitfield, do not assume named enum values. Jump table is embedded in .text; do not relocate without updating both byte map and dword table.
 */

#include "je_common.h"

class C {
public:
    union {
        uint32_t m_flags;
        struct { uint8_t b0, b1, b2, b3; };
    };
    void je_ui_0044b5e0(int arg0);
};

void C::je_ui_0044b5e0(int arg0) {
    switch (arg0) {
        case 17:
            m_flags &= 0xfffffffe;
            break;
        case 0:
            m_flags &= 0xffffffef;
            break;
        case 14:
            b1 &= 0xfe;
            break;
        case 3:
            b1 &= 0xef;
            break;
        case 19:
            m_flags &= 0x11001111;
            break;
        case 15:
            m_flags &= 0x111111;
            break;
        default:
            break;
    }
}

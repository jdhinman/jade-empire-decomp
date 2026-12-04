// Function: je_game_00691890
// Address:  0x00691890 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:14:58.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00691890
/*
 * Notes:
 * Resets the game-logic state block through ECX (thiscall, no stack arguments and no return value). The three dwords at object offsets +0x00, +0x04 and +0x08 are cleared. Starting at +0x0c there are 400 records with stride 0x64 (40,000 bytes total). In every record: byte +0x00 becomes 1; dwords +0x04 and +0x08 become 0; bytes +0x0c and +0x12 become 0; ten dwords at +0x24 through +0x4b become -1; and six dwords at +0x4c through +0x63 become 0. Padding and all other object state are untouched. The loop is rotated by VC7.1: eax advances by 0x64, ecx counts down from 400, and the inner ten-dword fill is strength-reduced through edi. The /G7 pass is significant because it emits sub ecx,1 where the default pass emits dec ecx.
 */

#include "je_common.h"

class CGameLogic {
public:
    struct Entry {
        uint8_t m_0;
        uint8_t pad_1[3];
        int32_t m_4;
        int32_t m_8;
        uint8_t m_c;
        uint8_t pad_d[5];
        uint8_t m_12;
        uint8_t pad_13[0x11];
        int32_t m_24[10];
        int32_t m_4c[6];
    };

    int32_t m_0;
    int32_t m_4;
    int32_t m_8;
    Entry m_entries[400];

    void je_game_00691890();
};

void CGameLogic::je_game_00691890() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0;

    for (int i = 0; i < 400; ++i) {
        m_entries[i].m_0 = 1;
        m_entries[i].m_8 = 0;
        m_entries[i].m_4 = 0;
        m_entries[i].m_4c[0] = 0;
        m_entries[i].m_4c[1] = 0;
        m_entries[i].m_4c[2] = 0;
        m_entries[i].m_4c[3] = 0;
        m_entries[i].m_4c[4] = 0;
        m_entries[i].m_4c[5] = 0;
        m_entries[i].m_c = 0;
        m_entries[i].m_12 = 0;
        for (int j = 0; j < 10; ++j) {
            m_entries[i].m_24[j] = -1;
        }
    }
}

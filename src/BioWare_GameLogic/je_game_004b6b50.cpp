// Function: je_game_004b6b50
// Address:  0x004b6b50 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:15:49.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6b50
/*
 * Notes:
 * Member function on a large game object (this in ECX, one int index passed on the stack, callee pops 4 bytes). It reads four float fields at offsets 0x470, 0x478, 0x48C, and 0x47C and converts the selected one to a signed int using the classic MSVC x87 truncation sequence (fnstcw/movzx/or ah,0x0c/fldcw/fistp/fldcw), then returns the integer in EAX. Index 0 maps to offset 0x470, index 1 to 0x478, index 2 to 0x48C, index 3 to 0x47C; any other index returns 0 through a local result variable zero-initialized before the switch. The 4-case switch compiles into a jump table. In gameplay terms this likely exposes integer-rounded stats or dimensions of an entity (such as bounds, combat attributes, or animation parameters) to other systems, with out-of-range indices safely yielding zero.
 */

#include "je_common.h"

struct GameObject {
    uint8_t m_pad00[0x470];
    float m_f470;
    float m_f474;
    float m_f478;
    float m_f47c;
    uint8_t m_pad480[0x0c];
    float m_f48c;

    int32_t sub_004b6b50(int32_t index);
};

int32_t GameObject::sub_004b6b50(int32_t index)
{
    int32_t result = 0;
    switch (index) {
    case 0:
        result = (int32_t)m_f470;
        break;
    case 1:
        result = (int32_t)m_f478;
        break;
    case 2:
        result = (int32_t)m_f48c;
        break;
    case 3:
        result = (int32_t)m_f47c;
        break;
    }
    return result;
}

// Function: je_res_00665c80
// Address:  0x00665c80 (1048 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:11:38.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665c80
/*
 * Notes:
 * Reads an indexed integer property (indices 0 through 43) from a 22-byte packed stats/property block passed as the first stack argument in Resource_Scripting.cpp. Struct layout: offset 0x00 is a uint32_t bitmask storing 30 boolean flags (bits 0..29, mapped to cases 0..29); offsets 0x04..0x0B hold eight unsigned byte properties (uint8_t, zero-extended via movzx in cases 32..39); offsets 0x0C, 0x0E, 0x10, and 0x12 hold four signed 16-bit properties (int16_t, sign-extended via movsx in cases 40..43); and offset 0x14 holds a signed 16-bit bipolar property (such as Open Palm vs. Closed Fist alignment) queried as its positive component in case 30 (returning value if > 0, else 0) and its negative component in case 31 (returning value if < 0, else 0). ABI and codegen notes: __thiscall member function taking two 4-byte stack parameters (ret 0x8) without reading this in ecx. Using unsigned (flags & mask) > 0 prevents MSVC .NET 2003 from collapsing single-bit tests into shr+and 1, instead emitting unsigned 0 < cl for 7-bit immediates (0x01..0x40) and 0 < ecx for larger masks (0x80..0x20000000), both normalized via sbb eax, eax; neg eax. Edge cases: any property index outside 0..43 (negative or > 43, checked via unsigned ja 0x2b) returns 0, and a zero value at offset 0x14 returns 0 for both case 30 and case 31.
 */

#include "je_common.h"

struct ScriptingStats {
    uint32_t flags;
    uint8_t byteProp0;
    uint8_t byteProp1;
    uint8_t byteProp2;
    uint8_t byteProp3;
    uint8_t byteProp4;
    uint8_t byteProp5;
    uint8_t byteProp6;
    uint8_t byteProp7;
    int16_t shortProp0;
    int16_t shortProp1;
    int16_t shortProp2;
    int16_t shortProp3;
    int16_t alignment;
};

class CResourceScripting {
public:
    int sub_00665c80(const ScriptingStats* stats, int propertyId);
};

int CResourceScripting::sub_00665c80(const ScriptingStats* stats, int propertyId) {
    switch (propertyId) {
        case 0:  return (stats->flags & 0x00000001) > 0;
        case 1:  return (stats->flags & 0x00000002) > 0;
        case 2:  return (stats->flags & 0x00000004) > 0;
        case 3:  return (stats->flags & 0x00000008) > 0;
        case 4:  return (stats->flags & 0x00000010) > 0;
        case 5:  return (stats->flags & 0x00000020) > 0;
        case 6:  return (stats->flags & 0x00000040) > 0;
        case 7:  return (stats->flags & 0x00000080) > 0;
        case 8:  return (stats->flags & 0x00000100) > 0;
        case 9:  return (stats->flags & 0x00000200) > 0;
        case 10: return (stats->flags & 0x00000400) > 0;
        case 11: return (stats->flags & 0x00000800) > 0;
        case 12: return (stats->flags & 0x00001000) > 0;
        case 13: return (stats->flags & 0x00002000) > 0;
        case 14: return (stats->flags & 0x00004000) > 0;
        case 15: return (stats->flags & 0x00008000) > 0;
        case 16: return (stats->flags & 0x00010000) > 0;
        case 17: return (stats->flags & 0x00020000) > 0;
        case 18: return (stats->flags & 0x00040000) > 0;
        case 19: return (stats->flags & 0x00080000) > 0;
        case 20: return (stats->flags & 0x00100000) > 0;
        case 21: return (stats->flags & 0x00200000) > 0;
        case 22: return (stats->flags & 0x00400000) > 0;
        case 23: return (stats->flags & 0x00800000) > 0;
        case 24: return (stats->flags & 0x01000000) > 0;
        case 25: return (stats->flags & 0x02000000) > 0;
        case 26: return (stats->flags & 0x04000000) > 0;
        case 27: return (stats->flags & 0x08000000) > 0;
        case 28: return (stats->flags & 0x10000000) > 0;
        case 29: return (stats->flags & 0x20000000) > 0;
        case 30: if (stats->alignment > 0) return stats->alignment; break;
        case 31: if (stats->alignment < 0) return stats->alignment; break;
        case 32: return stats->byteProp0;
        case 33: return stats->byteProp1;
        case 34: return stats->byteProp2;
        case 35: return stats->byteProp3;
        case 36: return stats->byteProp4;
        case 37: return stats->byteProp5;
        case 38: return stats->byteProp6;
        case 39: return stats->byteProp7;
        case 40: return stats->shortProp0;
        case 41: return stats->shortProp1;
        case 42: return stats->shortProp2;
        case 43: return stats->shortProp3;
    }
    return 0;
}

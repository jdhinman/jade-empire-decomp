// Function: je_game_004e6e20
// Address:  0x004e6e20 (1045 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:14:39.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6e20
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004E6E20, 1045 bytes, ret 0xC) that builds and returns a 16-byte CResRef by value (via hidden sret pointer at [esp+0x148]) for a style/slot entry given (int32_t nCategory, int32_t nSubIndex). Struct layout on `this`: an array of 13 entries (`0x8C` bytes each) begins at offset `+0xA28`, where each entry contains a per-subindex uint8_t state table at `+0x0C` (`this + nCategory*0x8C + nSubIndex + 0xA34`), a 16-byte base ResRef at `+0x44` (`+0xA6C`), and an int32_t subtype field at `+0x54` (`+0xA7C`). Immediately following the 13-element table (`0xA28 + 13*0x8C = 0x1144`) sits `uint8_t m_nActiveCategory` at `+0x1144` (0xFF means none) and a 32-bit flag `m_bHighlightActive` at `+0x1170`. Behavior and edge cases: out-of-range categories (`nCategory < 0 || nCategory >= 13`) return a default-constructed ResRef immediately before saving ebx/esi. Category 10 overrides its base ResRef with entry 7 (`+0xE40`) when `nSubIndex == 0`, or entry 8 (`+0xECC`) otherwise. When an active category is set (`!= 0xFF`), highlight mode is enabled (`+0x1170 != 0`), `nCategory != m_nActiveCategory`, the subindex state equals 1, and `nCategory != 12`, a special suffix is appended. Otherwise a 6-case jump-table switch on the state byte (0..5 plus default) appends the appropriate suffix; case 0 additionally queries the global state singleton (`je_game_004092a0`) when `nCategory != m_nActiveCategory` and falls back to a 2-case switch on `m_nSubType` (1 or 2; other values append nothing). ABI/codegen rationale: Both `ResRef::operator=` (`je_res_00655020`) and `ResRef::operator+=` (`je_res_00655310`) return a 16-byte ResRef by value, triggering `/GS` stack-cookie protection for the local 16-byte `char[16]` buffer. Passing string literals directly via implicit conversion to a 12-byte `ExoString` (with non-trivial ctor/dtor) generates all 10 SEH states (0..9) in exact order, forces `lea reg, [esp+offset]` before each `operator+=` call instead of reusing the ctor's `eax` return value, and yields the exact 0x130-byte frame with 0 instruction diffs.
 */

#include "je_common.h"

struct ExoString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    ExoString(const char *str);
    ~ExoString();
};

struct ResRef {
    char m_resRef[16];

    ResRef();
    ResRef operator=(const ResRef &other);
    ResRef operator+=(const ExoString &suffix);
};

struct GlobalState {
    int32_t IsSpecialMode();
};

extern GlobalState *g_pGlobalState;

struct StyleEntry {
    uint8_t m_pad00[0x0c];
    uint8_t m_states[0x38];
    ResRef m_resRef;
    int32_t m_nSubType;
    uint8_t m_pad58[0x34];
};

struct StyleManager {
    uint8_t m_pad00[0xa28];
    StyleEntry m_entries[13];
    uint8_t m_nActiveCategory;
    uint8_t m_pad1145[0x2b];
    int32_t m_bHighlightActive;

    ResRef sub_004e6e20(int32_t nCategory, int32_t nSubIndex);
};

ResRef StyleManager::sub_004e6e20(int32_t nCategory, int32_t nSubIndex) {
    ResRef result;
    if (nCategory < 0 || nCategory >= 13) {
        return result;
    }
    result = m_entries[nCategory].m_resRef;
    if (nCategory == 10) {
        if (nSubIndex == 0) {
            result = m_entries[7].m_resRef;
        } else {
            result = m_entries[8].m_resRef;
        }
    }
    if (m_nActiveCategory != 0xff && m_bHighlightActive != 0 && nCategory != m_nActiveCategory && m_entries[nCategory].m_states[nSubIndex] == 1 && nCategory != 12) {
        result += "_0";
    } else {
        switch (m_entries[nCategory].m_states[nSubIndex]) {
        case 0:
            if (nCategory != m_nActiveCategory && g_pGlobalState->IsSpecialMode()) {
                result += "_1";
            } else {
                switch (m_entries[nCategory].m_nSubType) {
                case 1:
                    result += "_2";
                    break;
                case 2:
                    result += "_3";
                    break;
                }
            }
            break;
        case 1:
            result += "_4";
            break;
        case 2:
            result += "_5";
            break;
        case 3:
            result += "_6";
            break;
        case 4:
            result += "_7";
            break;
        case 5:
            result += "_8";
            break;
        default:
            result += "_9";
            break;
        }
    }
    return result;
}

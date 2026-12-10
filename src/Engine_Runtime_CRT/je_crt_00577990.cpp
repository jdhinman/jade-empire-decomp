// Function: je_crt_00577990
// Address:  0x00577990 (248 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:41:11.564Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577990
/*
 * Notes:
 * Role & Subsystem:
 * CGuiMenuStrRefMap::GetControlStrRef (VA 0x00577990, 248 bytes including two embedded jump tables, Engine_Runtime_CRT.cpp) maps a UI control/action index and input mode to its localized dialog.tlk StrRef identifier for menu display labels.
 * 
 * Parameters & Key Values:
 * - `nIndex` (`int32_t`, `[esp+0x4]`): zero-based control/action slot index (valid range `0..7` when `nMode == 1`, `0..9` when `nMode == 0`).
 * - `nMode` (`int32_t`, `[esp+0x8]`): input/layout mode selector (`1` for alternate/gamepad layout, `0` for primary/keyboard layout; any other value falls back to default StrRef `0xc1`).
 * - Calling convention: callee-clean 2-argument (`ret 0x8`, unused `this` pointer in ECX).
 * 
 * Algorithm & Jump Tables:
 * Initializes `nStrRef = 0xc1` as the default fallback StrRef.
 * - When `nMode == 1`, dispatches through an 8-entry dense jump table at `0x00577a40`: `case 0 -> 0xbf`, `case 1 -> 0xbe`, `case 2 -> 0xeb`, `case 3 -> 0x17a`, `case 4 -> 0xec`, `case 5 -> 0xed`, `case 6 -> 0xb1`, `case 7 -> 0xb8`, `default -> 0xc1`.
 * - When `nMode == 0`, dispatches through a 10-entry dense jump table at `0x00577a60`: `case 0 -> 0xc2`, `case 1 -> 0x17a`, `case 2 -> 0xb6`, `case 3 -> 0xb3`, `case 4 -> 0xbb`, `case 5 -> 0xb1`, `case 6 -> 0xb8`, `case 7 -> 0xa549`, `case 8 -> 0xbe`, `case 9 -> 0x1227b`, `default -> 0xc1`.
 * - Any `nMode` other than `0` or `1` returns `0xc1` directly without touching the jump tables.
 * 
 * Edge Cases & Codegen Details:
 * Explicitly assigning `nStrRef = 0xc1` in both `default:` branches kills the initial `eax = 0xc1` value on entry to both switches, causing MSVC 7.1 to reuse `eax` as the switch index register (`cmp eax, 7` / `cmp eax, 9`) while tail-merging shared StrRef returns (`0x17a`, `0xb1`, `0xb8`, `0xbe`) from the second switch into the first switch's identical `mov eax, imm; ret 0x8` blocks and routing out-of-range indices to the shared `mov eax, 0xc1; ret 0x8` tail.
 */

#include "je_common.h"

struct CGuiMenuStrRefMap {
    int32_t GetControlStrRef(int32_t nIndex, int32_t nMode);
};

int32_t CGuiMenuStrRefMap::GetControlStrRef(int32_t nIndex, int32_t nMode) {
    int32_t nStrRef = 0xc1;
    if (nMode == 1) {
        switch (nIndex) {
        case 2:
            nStrRef = 0xeb;
            break;
        case 0:
            nStrRef = 0xbf;
            break;
        case 1:
            nStrRef = 0xbe;
            break;
        case 3:
            nStrRef = 0x17a;
            break;
        case 4:
            nStrRef = 0xec;
            break;
        case 5:
            nStrRef = 0xed;
            break;
        case 6:
            nStrRef = 0xb1;
            break;
        case 7:
            nStrRef = 0xb8;
            break;
        default:
            nStrRef = 0xc1;
            break;
        }
    } else if (nMode == 0) {
        switch (nIndex) {
        case 0:
            nStrRef = 0xc2;
            break;
        case 4:
            nStrRef = 0xbb;
            break;
        case 3:
            nStrRef = 0xb3;
            break;
        case 2:
            nStrRef = 0xb6;
            break;
        case 1:
            nStrRef = 0x17a;
            break;
        case 5:
            nStrRef = 0xb1;
            break;
        case 6:
            nStrRef = 0xb8;
            break;
        case 7:
            nStrRef = 0xa549;
            break;
        case 8:
            nStrRef = 0xbe;
            break;
        case 9:
            nStrRef = 0x1227b;
            break;
        default:
            nStrRef = 0xc1;
            break;
        }
    }
    return nStrRef;
}

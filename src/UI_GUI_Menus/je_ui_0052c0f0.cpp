// Function: je_ui_0052c0f0
// Address:  0x0052c0f0 (533 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:49:17.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c0f0
/*
 * Notes:
 * UI_GUI_Menus.cpp menu dispatch helper (VA 0x0052C0F0, 533 bytes including inline jump/index tables, zero stack arguments, plain ret). Reads a global active-menu index, scales it by 0x30 (48 bytes via lea ecx,[ecx+ecx*2]; shl ecx,4) into a global MenuStateEntry array to extract a 32-bit menu/screen identifier, and maps that identifier through an 11-target switch statement to invoke __thiscall helper je_crt_0055d9f0 on the sub-object at offset +0xB4 of the global MenuSystem singleton ([g_pMenuSystem + 0xB4]). ABI and codegen rationale: initializing a local return variable nResult = 0 before the switch and breaking out of each case causes MSVC .NET 2003 (/O2) to emit xor eax, eax prior to the switch comparisons, preserving eax as the default return register across all unmatched edges to the shared trailing ret while forcing ecx for the stride calculation and switch key, edx for the byte-indexed jump table (range 0x00..0xC0), and round-robin eax/ecx/edx register cycling across all 11 call sites. Above 0xC0, the compiler builds a balanced binary search tree pivoted on 0x133A (arg 0x23) and 0x161E (arg 0x1B), matching 0x15F2 (arg 0x24), 0x161D (arg 0x53, lowered via sub 0x15F2 / sub 0x2B), 0x19CC (arg 0x31), and 0x1F0C (arg 0x37). Edge cases: any unrecognized menu ID returns 0 immediately without dereferencing the global MenuSystem pointer; the three interior case keys between 0x00 and 0xC0 are encoded in the binary's 193-byte jump index table and map to arguments 0x03, 0x04, 0x08, 0x13, and 0x26.
 */

#include "je_common.h"

struct MenuActionTarget {
    int32_t HandleAction(int32_t nActionId);
};

struct MenuSystem {
    uint8_t m_pad00[0xb4];
    MenuActionTarget *m_pTarget;
};

struct MenuStateEntry {
    uint32_t m_nMenuId;
    uint32_t m_nReserved[11];
};

extern MenuSystem *g_pMenuSystem;
extern MenuStateEntry g_MenuEntries[];
extern int32_t g_nCurrentMenuIndex;

struct MenuController {
    int32_t sub_0052c0f0();
};

int32_t MenuController::sub_0052c0f0() {
    int32_t nResult = 0;
    switch (g_MenuEntries[g_nCurrentMenuIndex].m_nMenuId) {
    case 0x0:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x3);
        break;
    case 0x1:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x4);
        break;
    case 0x2:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x8);
        break;
    case 0x3:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x13);
        break;
    case 0xc0:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x26);
        break;
    case 0x133a:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x23);
        break;
    case 0x15f2:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x24);
        break;
    case 0x161d:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x53);
        break;
    case 0x161e:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x1b);
        break;
    case 0x19cc:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x31);
        break;
    case 0x1f0c:
        nResult = g_pMenuSystem->m_pTarget->HandleAction(0x37);
        break;
    }
    return nResult;
}

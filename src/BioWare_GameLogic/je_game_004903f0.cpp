// Function: je_game_004903f0
// Address:  0x004903f0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:47.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004903f0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004903F0, 81 bytes, ret 0x8) taking two unused 32-bit stack arguments and ignoring `this` in ECX. Allocates a 4-byte stack local (`push ecx` / `pop ecx`) for `item`, reads the global application/context singleton pointer `g_pGameApp`, and loads the sub-manager at offset +0x9C into a local pointer before invoking `je_crt_006948f0` (`ManagerA::FetchItem(&item)`, `__thiscall` with 1 stack arg). Edge cases: if `FetchItem` returns 0, the function exits immediately with error code `-100` (`0xFFFFFF9C`) without modifying `g_nBusyFlag` or touching the second manager. Otherwise, it reads `item` and `g_pGameApp` into registers ahead of setting the 32-bit reentrancy/busy global flag `g_nBusyFlag = 1`, dereferences the second sub-manager at `g_pGameApp + 0xA0`, invokes `je_ai_0042d530` (`ManagerB::DispatchItem(item)`, `__thiscall` with 1 stack arg), clears `g_nBusyFlag = 0`, and returns `0` (`xor eax, eax`). Using local pointer variables for the `+0x9C` and `+0xA0` sub-managers reproduces the exact MSVC 2003 `/O2` register assignment (`eax`/`edx`/`ecx`).
 */

#include "je_common.h"

struct ManagerA {
    int32_t FetchItem(int32_t* pOut);
};

struct ManagerB {
    void DispatchItem(int32_t item);
};

struct GameApp {
    uint8_t m_pad00[0x9c];
    ManagerA* m_pMgrA;
    ManagerB* m_pMgrB;
};

extern GameApp* g_pGameApp;
extern int32_t g_nBusyFlag;

struct GameHandler {
    int32_t sub_004903f0(int32_t arg0, int32_t arg1);
};

int32_t GameHandler::sub_004903f0(int32_t arg0, int32_t arg1) {
    int32_t item;
    ManagerA* pMgrA = g_pGameApp->m_pMgrA;
    if (!pMgrA->FetchItem(&item)) {
        return -100;
    }
    g_nBusyFlag = 1;
    ManagerB* pMgrB = g_pGameApp->m_pMgrB;
    pMgrB->DispatchItem(item);
    g_nBusyFlag = 0;
    return 0;
}

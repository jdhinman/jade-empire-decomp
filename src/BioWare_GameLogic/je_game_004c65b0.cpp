// Function: je_game_004c65b0
// Address:  0x004c65b0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:42.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c65b0
/*
 * Notes:
 * Purpose: CGameLogic::sub_004c65b0 sets an active/dirty flag at this+0x7c0 to 1, stores the integer argument val at this+0x7c4, checks that the child sub-object pointer at this+0x1c (m_pSub) is non-null (invoking g_pDebug->m_pLog->Assert with line 0x41f if null), and forwards val into m_pSub+0xe0.
 * 
 * Struct offsets:
 * - CGameLogic+0x1c: CSubObj* m_pSub
 * - CGameLogic+0x7c0: int32_t m_bFlag (assigned 1)
 * - CGameLogic+0x7c4: int32_t m_nVal (assigned val)
 * - CSubObj+0xe0: int32_t m_nVal (assigned val)
 * - CDebugSystem+0x08: CDebugLog* m_pLog (reached via global pointer g_pDebug)
 * 
 * ABI and codegen rationale: Non-static __thiscall member function receiving `this` in ECX and one 32-bit stack argument (ret 0x4). Under MSVC .NET 2003 (/O2), the compiler hoists the null check `cmp DWORD PTR [esi+0x1c], 0` before the 0x7c0/0x7c4 writes and tail-duplicates the `m_pSub->m_nVal = val` epilogue across both paths (using ECX after the Assert call and EDX on the fast path).
 * 
 * Edge cases: If m_pSub is null at runtime, Assert(0x41f, ...) is called via g_pDebug->m_pLog; if execution continues past the assertion handler, dereferencing m_pSub+0xe0 will still fault. Assumes g_pDebug and g_pDebug->m_pLog are initialized whenever the null branch is reached.
 */

#include "je_common.h"

struct CDebugLog {
    void Assert(int line, const char* file, const char* msg);
};

struct CDebugSystem {
    uint8_t pad_00[0x08];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebug;

struct CSubObj {
    uint8_t pad_00[0xe0];
    int32_t m_nVal;
};

class CGameLogic {
public:
    uint8_t pad_00[0x1c];
    CSubObj* m_pSub;
    uint8_t pad_20[0x7c0 - 0x20];
    int32_t m_bFlag;
    int32_t m_nVal;

    void sub_004c65b0(int32_t val);
};

void CGameLogic::sub_004c65b0(int32_t val) {
    m_bFlag = 1;
    m_nVal = val;
    if (!m_pSub) {
        g_pDebug->m_pLog->Assert(0x41f, "BioWare_GameLogic.cpp", "m_pSub != NULL");
    }
    m_pSub->m_nVal = val;
}

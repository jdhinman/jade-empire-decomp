// Function: je_game_004c6610
// Address:  0x004c6610 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:14.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6610
/*
 * Notes:
 * Purpose: Configures a state flag and parameter on a BioWare_GameLogic object and propagates the parameter to an owned sub-object. Struct offsets: on the receiver (this), +0x1c is a pointer to the target sub-object (CSubObj*), +0x7c8 is an int32_t active/dirty flag set to 1, and +0x7cc is an int32_t field storing val; on the global manager pointer (g_pOuter), +0x8 holds the inner resource/diagnostic handler pointer (CInner*) on which je_res_006531f0 is invoked; on CSubObj, +0xe4 stores val. ABI and codegen rationale: uses MSVC __thiscall (this in ECX, 1 stack arg cleaned via ret 0x4). Writing m_pSub->m_nField = val once after the if (!m_pSub) guard causes MSVC 7.1 /O2 to emit cmp DWORD PTR [esi+0x1c], 0x0 directly (interleaving the +0x7c8/+0x7cc stores before jne) and tail-duplicate the post-branch reload/store/epilogue using ecx on fallthrough and edx on the taken jne path. Edge cases: if m_pSub is null at runtime, je_res_006531f0 is called with code/line 0x420 (1056) and two string pointers; execution then proceeds to dereference [esi+0x1c]+0xe4 unless the handler halts or populates m_pSub.
 */

#include "je_common.h"

struct CInner {
    void LogError(int line, const char* a, const char* b);
};

struct COuter {
    uint8_t pad[0x8];
    CInner* m_pInner;
};

extern COuter* g_pOuter;

struct CSubObj {
    uint8_t pad[0xe4];
    int32_t m_nField;
};

class CGameObj {
public:
    uint8_t pad0[0x1c];
    CSubObj* m_pSub;
    uint8_t pad1[0x7c8 - 0x20];
    int32_t m_bFlag;
    int32_t m_nVal;

    void sub_004c6610(int32_t val);
};

void CGameObj::sub_004c6610(int32_t val) {
    m_bFlag = 1;
    m_nVal = val;
    if (!m_pSub) {
        g_pOuter->m_pInner->LogError(0x420, "BioWare_GameLogic.cpp", "error");
    }
    m_pSub->m_nField = val;
}

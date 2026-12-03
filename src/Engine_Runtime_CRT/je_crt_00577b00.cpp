// Function: je_crt_00577b00
// Address:  0x00577b00 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:45.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577b00
/*
 * Notes:
 * Purpose: CTargetObj::sub_00577b00 flushes two 10-element arrays from the host object to a sub-object at +0x4f84 across channels 0 and 1 (je_crt_00456ec0), calls a post-loop finalizer on that sub-object (je_crt_00457610), and then tail-calls a zero-argument method on a global singleton pointer.
 * 
 * Struct offsets: m_arr0 (uint32_t[10], 40 bytes) sits at this+0x3edc, m_arr1 (uint32_t[10], 40 bytes) immediately follows at this+0x3f04, and m_pSubObj (CSubObject*) resides at this+0x4f84.
 * 
 * ABI and codegen rationale: Declared as a non-static C++ member function so MSVC 7.1 emits __thiscall (this in ECX, no stack args). Using unsigned uint32_t for the loop index produces the unsigned jb branch (cmp esi, 0xa). Because m_arr0 and m_arr1 are adjacent 40-byte arrays, /O2 strength reduction anchors EDI at this+0x3f04, indexing m_arr0[i] via [edi-0x28] and m_arr1[i] via [edi], and inserts a 3-byte lea ecx,[ecx+0x0] NOP to 16-byte-align the loop header. The final void call on g_pGlobalObj compiles into a tail-call jmp after restoring callee-saved registers.
 * 
 * Edge cases: Neither m_pSubObj nor g_pGlobalObj is null-checked prior to method dispatch, and the loop trip count is fixed at 10 iterations.
 */

#include "je_common.h"

struct CSubObject {
    void MethodA(int32_t channel, uint32_t index, uint32_t value);
    void MethodB();
};

struct CGlobalObj {
    void MethodC();
};

extern CGlobalObj* g_pGlobalObj;

class CTargetObj {
public:
    uint8_t m_pad0[0x3edc];
    uint32_t m_arr0[10];
    uint32_t m_arr1[10];
    uint8_t m_pad1[0x4f84 - 0x3f2c];
    CSubObject* m_pSubObj;

    void sub_00577b00();
};

void CTargetObj::sub_00577b00() {
    for (uint32_t i = 0; i < 10; ++i) {
        m_pSubObj->MethodA(0, i, m_arr0[i]);
        m_pSubObj->MethodA(1, i, m_arr1[i]);
    }
    m_pSubObj->MethodB();
    g_pGlobalObj->MethodC();
}

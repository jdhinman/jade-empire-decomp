// Function: je_crt_0056b3d0
// Address:  0x0056b3d0 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:41.188Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056b3d0
/*
 * Notes:
 * Purpose: sub_0056b3d0 (87 bytes, Engine_Runtime_CRT.cpp) acts as a three-way event/control dispatcher on a runtime panel or container object. Based on pointer identity of its first stack argument (pSender) against embedded subobjects at this+0xd4 and this+0x398, it looks up an action target via this->m_pDisp->GetTarget(id) using vtable slot 0 with ID 0x1fc16 (130070), 0x1fc17 (130071), or 0x1fc18 (130072), and invokes je_crt_00560520 (__thiscall, 0 stack args) on the returned pointer. Struct offsets: +0x28 holds CDisp* m_pDisp (whose virtual slot 0 takes one uint32_t ID and returns CActionTarget*), +0xd4 holds the first embedded subobject (m_ctrl1), and +0x398 holds the second embedded subobject (m_ctrl2). ABI and codegen rationale: defined as a non-static C++ member function so MSVC 2003 emits __thiscall (this in ECX, ret 0x8 cleaning up two 4-byte stack arguments, where arg2 is unused). Under /O2, MSVC hoists mov ecx, [ecx+0x28] ahead of the second jne since both remaining branches dereference m_pDisp, and cannot tail-call je_crt_00560520 because callee stack cleanup sizes differ (ret 0x8 vs ret). Edge cases: assumes this+0x28 (m_pDisp) and the pointer returned by vtable[0] are non-null, as neither is null-checked prior to dereferencing; any pSender other than this+0xd4 or this+0x398 (including null) falls through to the 0x1fc18 branch.
 */

#include "je_common.h"

struct CActionTarget {
    void sub_00560520();
};

struct CDisp {
    virtual CActionTarget* GetTarget(uint32_t id);
};

struct CPanel {
    uint8_t pad0[0x28];
    CDisp* m_pDisp;
    uint8_t pad2c[0xd4 - 0x2c];
    uint32_t m_ctrl1;
    uint8_t pad_d8[0x398 - 0xd8];
    uint32_t m_ctrl2;

    void sub_0056b3d0(void* pSender, uint32_t arg2);
};

void CPanel::sub_0056b3d0(void* pSender, uint32_t arg2) {
    if (pSender == &m_ctrl1) {
        m_pDisp->GetTarget(0x1fc16)->sub_00560520();
    } else if (pSender == &m_ctrl2) {
        m_pDisp->GetTarget(0x1fc17)->sub_00560520();
    } else {
        m_pDisp->GetTarget(0x1fc18)->sub_00560520();
    }
}

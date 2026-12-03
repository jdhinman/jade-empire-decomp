// Function: je_crt_00466ae0
// Address:  0x00466ae0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:21.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00466ae0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall method (VA 0x00466AE0, 91 bytes, ret 0x4) taking a signed 32-bit amount parameter (esp+0x8). Purpose: proportionally drains/transfers a clamped fraction of the object's stored pool at offset +0x10 (m_nCurrent) relative to its maximum/capacity denominator at offset +0x2C (m_nMax), and credits the resulting integer delta to an active target entity retrieved through global manager pointer g_pAppManager at offset +0xA0 (call je_game_00424700). ABI and codegen rationale: defined as a non-static struct member function so MSVC 2003 emits __thiscall (ECX=this, callee-cleaned ret 0x4) without using the reserved __thiscall keyword; the early return `if (m_nMax <= 0) return 0;` produces the exact `test edi, edi; jg` fast-fail block before saving ESI and fetching the stack argument. Edge cases: if m_nMax <= 0, division is skipped and 0 is returned without modifying state; if the input value exceeds m_nMax, it is clamped to m_nMax (making delta equal m_nCurrent); if je_game_00424700 returns null, the target update calls (je_game_004e6640(1) and je_game_004e6650(old + delta)) are skipped while m_nCurrent still decreases and delta is returned in EAX.
 */

#include "je_common.h"

struct TargetObject {
    int32_t GetStat(int32_t arg);
    void SetStat(int32_t val);
};

struct SubSystem {
    TargetObject *GetTargetObject();
};

struct AppManager {
    uint8_t pad00[0xa0];
    SubSystem *m_pSubSystem;
};

extern AppManager *g_pAppManager;

struct PoolComponent {
    uint8_t pad00[0x10];
    int32_t m_nCurrent;
    uint8_t pad14[0x18];
    int32_t m_nMax;

    int32_t sub_00466ae0(int32_t value);
};

int32_t PoolComponent::sub_00466ae0(int32_t value) {
    if (m_nMax <= 0) {
        return 0;
    }
    if (value > m_nMax) {
        value = m_nMax;
    }
    int32_t delta = (m_nCurrent * value) / m_nMax;
    m_nCurrent -= delta;
    TargetObject *obj = g_pAppManager->m_pSubSystem->GetTargetObject();
    if (obj != 0) {
        obj->SetStat(obj->GetStat(1) + delta);
    }
    return delta;
}

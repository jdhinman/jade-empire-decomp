// Function: je_render_005d9a60
// Address:  0x005d9a60 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:56.649Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9a60
/*
 * Notes:
 * Function je_render_005d9a60 (Aurora_Renderer_D3D9.cpp) is a __thiscall method on a D3D9 render object (1 unused 4-byte stack argument, ret 0x4, returns bool true) that lazily allocates and initializes a 20-byte (0x14) state block at this+0x20. If this+0x20 is already non-null, it immediately returns true without modifying state. Otherwise, it value-initializes a new 20-byte POD EffectState via operator new(0x14) (je_crt_006b27aa) and initializes its fields: +0x00 (m_flags) = 0xff, +0x08 (m_state) = 0, +0x04 (m_value) = lookup result from global manager g_EffectManager.Find(this->m_effectId) (this+0x1c, je_render_00647b10) -> GetValue() (je_crt_00643c50) if non-null else fallback float 1.0f (loaded via x87 fld from .rdata and stored via fstp), and +0x0c/+0x10 (m_scaleA/m_scaleB) = 1.0f (0x3f800000 stored via GPR). Codegen rationale: under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc), POD value-init new EffectState() lowers to a backend unrolled zero-fill using xor ecx,ecx and mov edx,eax rather than explicit IR zero stores, which prevents the optimizer from hoisting 0 into callee-saved edi; additionally, because MSVC lacks strict aliasing across pointer stores, each subsequent store through m_pEffectState reloads [esi+0x20]. Edge cases: if operator new returns null, the code falls through to dereference offset +0x00 without an extra null guard; if g_EffectManager.Find(m_effectId) returns null, m_value safely falls back to the constant float without calling GetValue(), and Find() is invoked twice on the non-null path (once for the null check and once to obtain the receiver for GetValue()).
 */

#include "je_common.h"

struct EffectState {
    uint32_t m_flags;
    float    m_value;
    uint32_t m_state;
    float    m_scaleA;
    float    m_scaleB;
};

struct EffectEntry {
    float GetValue();
};

struct EffectManager {
    EffectEntry* Find(uint32_t id);
};

extern EffectManager g_EffectManager;

struct RenderObject {
    uint8_t      m_pad00[0x1c];
    uint32_t     m_effectId;
    EffectState* m_pEffectState;

    bool sub_005d9a60(void* unused);
};

bool RenderObject::sub_005d9a60(void* unused) {
    if (m_pEffectState == 0) {
        m_pEffectState = new EffectState();
        m_pEffectState->m_flags = 0xff;
        m_pEffectState->m_state = 0;
        m_pEffectState->m_value = (g_EffectManager.Find(m_effectId) != 0)
            ? g_EffectManager.Find(m_effectId)->GetValue()
            : 1.0f;
        m_pEffectState->m_scaleA = 1.0f;
        m_pEffectState->m_scaleB = 1.0f;
    }
    return true;
}

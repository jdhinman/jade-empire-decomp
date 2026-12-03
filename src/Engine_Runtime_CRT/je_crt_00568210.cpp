// Function: je_crt_00568210
// Address:  0x00568210 (133 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:57.603Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00568210
/*
 * Notes:
 * Purpose: Member function sub_00568210 (je_crt_00568210, __thiscall, 1 stack arg resId, ret 0x4, void return) loads a resource identified by resId through the global resource subsystem into a stack-allocated 16-byte object and forwards a 12-byte value copy/view to sibling method je_ai_00568140 on `this` (preserved in esi across calls).
 * 
 * Struct Offsets & Callees: Dereferences global singleton pointer g_pResourceManager to load sub-object pointer m_pLoader at offset +0x10, clears a 1-byte status/mode flag at m_pLoader+0x0c to 0, and invokes je_res_0065a180(resId, &data, 0, 1). Local object `data` (16 bytes at [esp+0x4] after saving esi) is default-constructed via je_crt_00653480 and destroyed via je_render_005a1a50. Before calling je_ai_00568140, 12 bytes are reserved on the stack (sub esp, 0xc) and initialized via je_crt_00653540 from &data (equivalently a 12-byte converting constructor, base-class slice, or leading 12-byte member).
 * 
 * ABI, SEH & Codegen Rationale: Under MSVC .NET 2003 /O2 /EHsc, the 16-byte local frame (sub esp, 0x10) plus 12-byte SEH registration record yields add esp, 0x1c on exit, with unwind state set to 0 before je_res_0065a180 and reset to -1 before ~ResourceData(). Caching `loader = g_pResourceManager->m_pLoader` is essential: writing directly through the global causes MSVC to reload the global pointer after the byte store due to potential char/uint8_t aliasing. MSVC reuses the dead resId stack slot ([esp+0x30] after sub esp, 0xc) to spill the by-value argument pointer.
 * 
 * Edge Cases: Assumes g_pResourceManager and m_pLoader (+0x10) are non-null; if Load, the 12-byte constructor, or ApplyResource throws, the fs:0x0 EH handler destroys `data` cleanly.
 */

#include "je_common.h"

struct ResourceData {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_d;
    ResourceData();
    ~ResourceData();
};

struct ResourceView {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ResourceView(const ResourceData& src);
    ~ResourceView();
};

struct ResourceLoader {
    uint8_t m_pad[0x0c];
    uint8_t m_flag;
    void Load(uint32_t resId, ResourceData* outData, uint32_t arg3, uint32_t arg4);
};

struct ResourceManager {
    uint8_t m_pad[0x10];
    ResourceLoader* m_pLoader;
};

extern ResourceManager* g_pResourceManager;

class TargetClass {
public:
    void ApplyResource(ResourceView view);
    void sub_00568210(uint32_t resId);
};

void TargetClass::sub_00568210(uint32_t resId) {
    ResourceData data;
    ResourceLoader* loader = g_pResourceManager->m_pLoader;
    loader->m_flag = 0;
    loader->Load(resId, &data, 0, 1);
    ApplyResource(data);
}

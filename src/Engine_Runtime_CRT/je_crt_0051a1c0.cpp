// Function: je_crt_0051a1c0
// Address:  0x0051a1c0 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:26.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a1c0
/*
 * Notes:
 * Function je_crt_0051a1c0 (sub_0051a1c0, 155 bytes, Engine_Runtime_CRT.cpp) is a void-returning __thiscall class method (ret 0xc, 3 stack arguments: ResourceOwner* owner at [esp+0x28], uint32_t param at [esp+0x2c], and uint32_t resId at [esp+0x30]). It constructs a 16-byte stack-local RAII object LocalResource at [esp+0x8] via je_crt_00653480, protected by a standard MSVC 7.1 /EHsc SEH unwind record (fs:0x0, try-level transitions -1 -> 0 -> -1) that invokes destructor je_render_005a1a50 on normal exit or exception unwind. If owner is non-null, it performs a virtual dispatch through vtable offset +0xc4 (zero-based slot 49) returning a boolean byte flag, promoted to 32-bit int (movzx eax,al) with a null-owner fallback of 0 (xor eax,eax). It then loads the singleton pointer from global storage (g_pGlobalApp), dereferences its SubManager* sub-object at offset +0x10, stores the low byte of the flag into SubManager::m_bFlag at offset +0xc, and calls SubManager::LoadResource (je_res_0065a180) with (resId, &res, 0, 1). Finally, it forwards (owner, param, &res) to the host method je_crt_00519fe0 and destroys the local resource. Edge cases: passing a null owner safely bypasses the vtable call and forces SubManager::m_bFlag to 0; however, g_pGlobalApp and g_pGlobalApp->m_pSubManager are dereferenced unconditionally and must be initialized before invocation. For modding, hooking vtable slot 49 (+0xc4) on owner or overriding SubManager+0xc alters resource loading behavior for je_res_0065a180.
 */

#include "je_common.h"

struct LocalResource {
    uint32_t m_data[4];
    LocalResource();
    ~LocalResource();
};

struct ResourceOwner {
    virtual void VPad00();
    virtual void VPad01();
    virtual void VPad02();
    virtual void VPad03();
    virtual void VPad04();
    virtual void VPad05();
    virtual void VPad06();
    virtual void VPad07();
    virtual void VPad08();
    virtual void VPad09();
    virtual void VPad10();
    virtual void VPad11();
    virtual void VPad12();
    virtual void VPad13();
    virtual void VPad14();
    virtual void VPad15();
    virtual void VPad16();
    virtual void VPad17();
    virtual void VPad18();
    virtual void VPad19();
    virtual void VPad20();
    virtual void VPad21();
    virtual void VPad22();
    virtual void VPad23();
    virtual void VPad24();
    virtual void VPad25();
    virtual void VPad26();
    virtual void VPad27();
    virtual void VPad28();
    virtual void VPad29();
    virtual void VPad30();
    virtual void VPad31();
    virtual void VPad32();
    virtual void VPad33();
    virtual void VPad34();
    virtual void VPad35();
    virtual void VPad36();
    virtual void VPad37();
    virtual void VPad38();
    virtual void VPad39();
    virtual void VPad40();
    virtual void VPad41();
    virtual void VPad42();
    virtual void VPad43();
    virtual void VPad44();
    virtual void VPad45();
    virtual void VPad46();
    virtual void VPad47();
    virtual void VPad48();
    virtual bool IsFlagEnabled();
};

struct SubManager {
    uint32_t m_pad[3];
    uint8_t m_bFlag;
    void LoadResource(uint32_t resId, LocalResource* outRes, int32_t optA, int32_t optB);
};

struct GlobalApp {
    uint32_t m_pad[4];
    SubManager* m_pSubManager;
};

extern GlobalApp* g_pGlobalApp;

struct RuntimeHost {
    void ApplyResource(ResourceOwner* owner, uint32_t param, LocalResource* res);
    void sub_0051a1c0(ResourceOwner* owner, uint32_t param, uint32_t resId);
};

void RuntimeHost::sub_0051a1c0(ResourceOwner* owner, uint32_t param, uint32_t resId) {
    LocalResource res;
    int32_t flag = (owner != 0) ? owner->IsFlagEnabled() : 0;
    SubManager* mgr = g_pGlobalApp->m_pSubManager;
    mgr->m_bFlag = (uint8_t)flag;
    mgr->LoadResource(resId, &res, 0, 1);
    ApplyResource(owner, param, &res);
}

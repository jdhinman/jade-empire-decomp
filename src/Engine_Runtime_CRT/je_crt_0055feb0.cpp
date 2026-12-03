// Function: je_crt_0055feb0
// Address:  0x0055feb0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:24.739Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055feb0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall teardown method (VA 0x0055FEB0, 90 bytes, 0 stack arguments, plain ret). Purpose: shuts down an active channel/interface on the owner object, destroys an associated helper allocation, and updates a global 64-bit timestamp/state field. Struct layout and offsets: `this+0x50` (`m_pChannel`) points to an interface whose vtable slot `+0x44` (18th virtual method) is called with argument `0` and then cleared to `0`; `this+0x90` (`m_pHelper`) points to a helper object with a non-virtual destructor (`je_crt_00459970`) freed via `operator delete` (`je_crt_006b2306`) and cleared to `0`; `g_pResManager+0x04` holds the `CTimer*` whose `__thiscall` method `je_res_00653190` returns a 64-bit integer in `EAX:EDX`; `g_pGlobalTarget+0x50..+0x57` stores that 64-bit result. ABI and codegen rationale: MSVC 2003 shrink-wraps `push edi`/`pop edi` inside `if (m_pChannel != 0)`, emits direct destructor + `operator delete` calls because `~CHelper()` is non-virtual, and keeps `pTarget = g_pGlobalTarget` in `esi` across the call so `[esi+0x50]` and `[esi+0x54]` write without reloading the global pointer. Edge cases: returns immediately without touching `this+0x90` or the global target when `this+0x50` is null; safely skips destructor/delete when `this+0x90` is null; assumes `g_pResManager`, `g_pResManager->m_pTimer`, and `g_pGlobalTarget` are non-null when `this+0x50` is non-null.
 */

#include "je_common.h"

struct IChannel {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void Close(int32_t flag);
};

struct CHelper {
    uint32_t m_dummy;
    ~CHelper();
};

struct CTimer {
    uint64_t GetTimestamp();
};

struct CResManager {
    uint32_t m_pad00;
    CTimer* m_pTimer;
};

struct CGlobalTarget {
    uint8_t m_pad00[0x50];
    uint64_t m_llTimestamp;
};

extern CResManager* g_pResManager;
extern CGlobalTarget* g_pGlobalTarget;

struct CStreamOwner {
    uint8_t m_pad00[0x50];
    IChannel* m_pChannel;
    uint8_t m_pad54[0x3c];
    CHelper* m_pHelper;

    void sub_0055feb0();
};

void CStreamOwner::sub_0055feb0() {
    if (m_pChannel != 0) {
        m_pChannel->Close(0);
        m_pChannel = 0;
        delete m_pHelper;
        m_pHelper = 0;
        CGlobalTarget* pTarget = g_pGlobalTarget;
        pTarget->m_llTimestamp = g_pResManager->m_pTimer->GetTimestamp();
    }
}

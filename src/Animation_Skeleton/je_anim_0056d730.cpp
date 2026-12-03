// Function: je_anim_0056d730
// Address:  0x0056d730 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:41.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0056d730
/*
 * Notes:
 * Purpose: CAnimationSkeleton::sub_0056d730 (Animation_Skeleton.cpp, 174 bytes) resets or applies a default skeleton animation resource name. It constructs a 12-byte stack object (ResName) from a static string literal (je_crt_006534b0), fetches the active AnimResourceProvider from the global application manager singleton at g_pAppManager->m_pAnimSubsystem (offset 0xa0) via je_game_00424700, and if both this->m_bUseProvider (offset 0x1010) and the returned provider pointer are non-null, reads provider->m_resourceKey (offset 0x4e8), invokes je_game_004e8600 returning a 16-byte temporary ResHandle via hidden sret, and calls je_res_00654e20 on the returned handle. Unconditionally, it passes the ResName to this->m_pVisual (offset 0x16c) via je_ui_00527d20, copies it into the embedded member this->m_currentName (offset 0x1018) via je_crt_00653700, and destroys the local ResName via je_render_005a1a50.
 * 
 * ABI and Codegen Rationale: This is a zero-argument __thiscall member function (this in ECX, saved in ESI, plain ret). Under MSVC .NET 2003 /EHsc /O2, the 0x1c-byte local frame holds the 12-byte unwindable ResName at [esp+0x04] (protected by SEH trylevel 0 in fs:0x0) and the 16-byte hidden sret temporary ResHandle at [esp+0x10]. Calling a member function (.Release()) rather than a destructor on the returned 16-byte temporary causes MSVC to forward EAX directly into ECX (mov ecx, eax) instead of reloading lea ecx, [esp+0x10]. Hoisting uint32_t key = pProvider->m_resourceKey before the call reproduces the exact register assignment (ecx for [eax+0x4e8], edx for &defaultName).
 * 
 * Edge Cases: When m_bUseProvider (0x1010) is zero or GetProvider() returns NULL, the provider lookup branch is skipped cleanly, while ApplyResource and the member assignment at 0x1018 still execute unconditionally; g_pAppManager, m_pAnimSubsystem, and m_pVisual are assumed non-null. Any exception thrown after defaultName is constructed unwinds it via the SEH frame.
 */

#include "je_common.h"

struct ResName {
    uint32_t m_data[3];
    ResName(const char* name);
    ~ResName();
    ResName& operator=(const ResName& rhs);
};

struct ResHandle {
    uint32_t m_data[4];
    void Release();
};

struct AnimResourceProvider {
    uint8_t m_pad0[0x4e8];
    uint32_t m_resourceKey;
    ResHandle LoadResource(uint32_t key, const ResName& name);
};

struct AnimSubsystem {
    AnimResourceProvider* GetProvider();
};

struct AppManager {
    uint8_t m_pad0[0xa0];
    AnimSubsystem* m_pAnimSubsystem;
};

extern AppManager* g_pAppManager;

struct SkeletonVisual {
    void ApplyResource(const ResName& name);
};

struct CAnimationSkeleton {
    uint8_t m_pad0[0x16c];
    SkeletonVisual* m_pVisual;
    uint8_t m_pad1[0x1010 - 0x170];
    uint32_t m_bUseProvider;
    uint32_t m_pad2;
    ResName m_currentName;

    void sub_0056d730();
};

void CAnimationSkeleton::sub_0056d730() {
    ResName defaultName("default");
    AnimResourceProvider* pProvider = g_pAppManager->m_pAnimSubsystem->GetProvider();
    if (m_bUseProvider && pProvider) {
        uint32_t key = pProvider->m_resourceKey;
        pProvider->LoadResource(key, defaultName).Release();
    }
    m_pVisual->ApplyResource(defaultName);
    m_currentName = defaultName;
}

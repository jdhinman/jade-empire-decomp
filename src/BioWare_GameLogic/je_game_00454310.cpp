// Function: je_game_00454310
// Address:  0x00454310 (139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:51.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00454310
/*
 * Notes:
 * Purpose: Polymorphic C++ constructor in BioWare_GameLogic.cpp (sub_00454310, 139 bytes) that constructs a render-target or screen-capture helper object using the global application singleton's renderer subsystem (g_pApp->m_pRenderer at offset 0xd0). On construction, it stores its vtable pointer and boolean flag, queries the current dimensions via je_render_004a5b40(&m_nWidth, &m_nHeight), resolves two mode-dependent integer parameters via je_render_004a5a00(nMode) and je_render_004a5a70(nMode), invokes the 6-argument renderer creation routine je_render_004a58f0(m_nWidth, m_nHeight, fmtA, fmtB, &m_pTex, &m_pSurf), and initializes the trailing state field at offset 0x1c to 0.
 * 
 * Struct Layout (0x20 bytes): +0x00 vtable pointer (4B, implicit from virtual method); +0x04 bool m_bFlag (1B, followed by 3B alignment padding); +0x08 int m_nWidth (4B); +0x0c int m_nHeight (4B); +0x10 void* m_pTex (4B); +0x14 void* m_pSurf (4B); +0x18 uint32_t m_unk18 (4B, left uninitialized by this constructor); +0x1c uint32_t m_unk1c (4B, zeroed after resource creation). Global singleton CApp* g_pApp holds CRenderer* m_pRenderer at offset +0xd0.
 * 
 * ABI & Codegen Rationale: Compiled as an MSVC .NET 2003 __thiscall constructor (ecx = this, 2 stack arguments, callee-cleanup ret 0x8, returning this in eax). Initializing m_bFlag in the member initializer list prompts MSVC to load [esp+0x4] into al before pushing ebx/ebp/esi/edi, then write the vtable pointer at [esi] and m_bFlag at [esi+0x4]. Because external calls may alias globals, g_pApp and [g_pApp+0xd0] are reloaded before each of the four renderer calls. With all four callee-saved registers occupied (esi=this, ebx=&m_nWidth, edi=&m_nHeight, ebp=nMode), MSVC spills the return value of je_render_004a5a00 into the dead first-parameter stack slot [esp+0x14] (read back at [esp+0x20] after pushing three arguments) without allocating local stack space. All members are POD types, so /EHsc omits an SEH frame.
 * 
 * Edge Cases & Modding Notes: Neither g_pApp nor g_pApp->m_pRenderer is null-checked; callers must only construct this object after renderer initialization. Because m_unk18 is not initialized here, mods extending or inspecting this class should verify where offset 0x18 is written before reading it. Hooking je_render_004a5b40 or je_render_004a58f0 allows intercepting or overriding the allocated dimensions and render target handles.
 */

#include "je_common.h"

struct CRenderer {
    void GetDimensions(int* outWidth, int* outHeight);
    int GetFormatA(int mode);
    int GetFormatB(int mode);
    void CreateTarget(int width, int height, int fmtA, int fmtB, void** outTex, void** outSurf);
};

struct CApp {
    uint8_t pad_00[0xd0];
    CRenderer* m_pRenderer;
};

extern CApp* g_pApp;

class sub_00454310 {
public:
    bool m_bFlag;
    int m_nWidth;
    int m_nHeight;
    void* m_pTex;
    void* m_pSurf;
    uint32_t m_unk18;
    uint32_t m_unk1c;

    virtual void VFunc();
    sub_00454310(bool bFlag, int nMode);
};

sub_00454310::sub_00454310(bool bFlag, int nMode)
    : m_bFlag(bFlag)
{
    g_pApp->m_pRenderer->GetDimensions(&m_nWidth, &m_nHeight);
    int fmtA = g_pApp->m_pRenderer->GetFormatA(nMode);
    int fmtB = g_pApp->m_pRenderer->GetFormatB(nMode);
    g_pApp->m_pRenderer->CreateTarget(m_nWidth, m_nHeight, fmtA, fmtB, &m_pTex, &m_pSurf);
    m_unk1c = 0;
}

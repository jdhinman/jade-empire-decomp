// Function: je_render_005df1e0
// Address:  0x005df1e0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:26:28.661Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df1e0
/*
 * Notes:
 * Subsystem & Role:
 * D3D9 render-pass execution wrapper in Aurora_Renderer_D3D9.cpp (CAuroraRenderPass::ExecutePass, __thiscall, 0 stack arguments). Coordinates BeginRender/EndRender virtual hooks around drawing the attached render target while publishing the active pass pointer in a global variable.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): Polymorphic CAuroraRenderPass instance; vtable+0xA8 (slot 42) is bool BeginRender(), vtable+0xAC (slot 43) is void EndRender(), and offset +0x6C holds CAuroraRenderTarget* m_pTarget.
 * - CAuroraRenderTarget: vtable+0x20 (slot 8) dispatches void Draw(); offset +0x404 stores int m_nSkippedCount.
 * - Global: g_pCurrentRenderPass tracks the currently executing pass during Draw() and is cleared to NULL afterward.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pTarget is NULL, returns immediately without invoking BeginRender.
 * 2. Calls virtual BeginRender(). If it returns false, increments m_pTarget->m_nSkippedCount (+0x404) and returns early.
 * 3. Sets g_pCurrentRenderPass = this, dispatches m_pTarget->Draw() via vtable+0x20, clears g_pCurrentRenderPass = NULL, and finishes with EndRender().
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves this in ESI, keeps the BeginRender() failure path inline with an early pop esi; ret, and optimizes the final virtual EndRender() call into a tail jump (pop esi; jmp DWORD PTR [eax+0xAC]).
 */

#include "je_common.h"

class CAuroraRenderTarget {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Draw();

    unsigned char m_pad04[0x400];
    int m_nSkippedCount;
};

class CAuroraRenderPass;
extern CAuroraRenderPass* g_pCurrentRenderPass;

class CAuroraRenderPass {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual bool BeginRender();
    virtual void EndRender();

    unsigned char m_pad04[0x68];
    CAuroraRenderTarget* m_pTarget;

    void ExecutePass();
};

void CAuroraRenderPass::ExecutePass() {
    if (m_pTarget != 0) {
        if (!BeginRender()) {
            m_pTarget->m_nSkippedCount++;
            return;
        }
        g_pCurrentRenderPass = this;
        m_pTarget->Draw();
        g_pCurrentRenderPass = 0;
        EndRender();
    }
}

// Function: je_crt_004f5e10
// Address:  0x004f5e10 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:47.049Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f5e10
/*
 * Notes:
 * CGuiFadeOverlay::~CGuiFadeOverlay (0x004f5e10, 17 B) is a destructor that restores the class vftable pointer (0x006e7540) at offset +0x00 and releases overlay alpha/fade resources by calling ReleaseAlphaState(0xff) (0x004ff820).
 * 
 * Parameters & Layout:
 * - this (ecx): CGuiFadeOverlay instance; +0x00 is reset to the CGuiFadeOverlay vftable pointer 0x006e7540 before teardown.
 * - No stack parameters; returns void.
 * 
 * Behavior & Invariants:
 * 1. Restores the CGuiFadeOverlay vftable pointer into [ecx] per C++ destructor semantics.
 * 2. Calls ReleaseAlphaState(0xff) (0x004ff820) with this in ecx to tear down all alpha/fade channels.
 * 3. No stack frame or callee-saved register spills are required because destructors return void rather than this.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 schedules push 0xff before mov DWORD PTR [ecx], vftable and emits a direct __thiscall to ReleaseAlphaState, matching all 4 instructions in 17 bytes.
 */

struct CGuiFadeOverlay {
    virtual void OnRender();
    void ReleaseAlphaState(int nMask);

    ~CGuiFadeOverlay();
};

CGuiFadeOverlay::~CGuiFadeOverlay() {
    ReleaseAlphaState(0xff);
}

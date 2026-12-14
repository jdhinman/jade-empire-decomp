// Function: je_render_0063c540
// Address:  0x0063c540 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:55:38.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c540
/*
 * Notes:
 * Derived constructor for a multiple-inheritance D3D9 renderer object (`CAurRenderSpecialized` in `Aurora_Renderer_D3D9.cpp`), called from `0x63c970`.
 * 
 * Parameters & Layout:
 * - `this` (`CAurRenderSpecialized*`, in `ecx`): derived from `CAurRenderBase`, combining `CAurPrimaryBase` (vptr at `+0x0`, size `0x44`) and `CAurSecondaryBase` (vptr at `+0x44`).
 * - `pOwner` (`void*`, `[esp+0x4]`): forwarded to `CAurRenderBase::CAurRenderBase` (`0x63a1c0`).
 * - `m_nRenderMode` (`int` at `+0x134`): mode/type tag initialized to `2`.
 * - Return value (`CAurRenderSpecialized*`, in `eax`): returns `this`.
 * 
 * Algorithm & Side Effects:
 * - Constructs `CAurRenderBase(pOwner)` (`0x63a1c0`).
 * - Installs the derived primary vtable (`0x70ddf8`) at `+0x0` and secondary vtable (`0x70dc30`) at `+0x44`.
 * - Sets `m_nRenderMode = 2` at `+0x134` and returns `this`.
 * 
 * Edge Cases & Invariants:
 * - Assumes `this` has at least `0x138` bytes of storage; `pOwner` is passed straight through.
 * 
 * Codegen Notes:
 * - Without a throwing base destructor, MSVC 7.1 `/O2 /EHsc` omits SEH (`fs:0x0`), saves `this` in `esi`, chains the base constructor, writes both vptrs and `[esi+0x134] = 2`, and returns `esi` via `ret 0x4`.
 */

#include "je_common.h"

class CAurPrimaryBase {
public:
    unsigned char m_pad04[0x40];
    virtual void PrimaryMethod();
};

class CAurSecondaryBase {
public:
    virtual void SecondaryMethod();
};

class CAurRenderBase : public CAurPrimaryBase, public CAurSecondaryBase {
public:
    unsigned char m_pad48[0xec];
    int m_nRenderMode;

    CAurRenderBase(void* pOwner);
};

class CAurRenderSpecialized : public CAurRenderBase {
public:
    CAurRenderSpecialized(void* pOwner);
    virtual void PrimaryMethod();
    virtual void SecondaryMethod();
};

CAurRenderSpecialized::CAurRenderSpecialized(void* pOwner)
    : CAurRenderBase(pOwner)
{
    m_nRenderMode = 2;
}

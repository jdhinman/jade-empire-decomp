// Function: je_render_005b2820
// Address:  0x005b2820 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:05:42.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2820
/*
 * Notes:
 * CAuroraRenderer::CreateRenderObject is a D3D9 Aurora renderer factory method in Aurora_Renderer_D3D9.cpp that heap-allocates, constructs, and initializes a new 0x48-byte render object bound to the calling renderer instance.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 0 stack parameters, returns `CAuroraRenderObject*` in EAX).
 * - `CAuroraRenderObject`: polymorphic class of total size `0x48` bytes (4-byte vtable pointer at `+0x00` plus `0x44` bytes of member state), with a virtual initialization slot at vtable offset `+0xBC` (slot index 47).
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `this` in `esi` and allocates `0x48` bytes via global `operator new`.
 * 2. If allocation succeeds (`eax != 0`), invokes the `CAuroraRenderObject(CAuroraRenderer*)` constructor passing `this` as the owner argument and receives the constructed object pointer in `esi`.
 * 3. Dispatches the virtual `Initialize()` method through vtable offset `+0xBC` (`call DWORD PTR [eax+0xbc]`) and returns the object pointer in `eax`.
 * 
 * Edge Cases & Codegen:
 * - There is no null check after `operator new` before invoking `Initialize()`; on allocation failure `esi` is zeroed (`xor esi, esi`) and dereferenced.
 * - Declaring the constructor `throw()` under MSVC 7.1 `/EHsc /O2` suppresses the SEH cleanup frame (`fs:[0]`) for `operator new`, and `/O2` tail-duplicates the virtual `Initialize()` call and epilogue (`mov eax, esi; pop esi; ret`) onto both the success and null-allocation paths.
 */

#include "je_common.h"

struct CAuroraRenderer;

struct CAuroraRenderObject {
    uint8_t m_data[0x44];

    CAuroraRenderObject(CAuroraRenderer* pRenderer) throw();

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void Initialize();
};

struct CAuroraRenderer {
    CAuroraRenderObject* CreateRenderObject();
};

CAuroraRenderObject* CAuroraRenderer::CreateRenderObject() {
    CAuroraRenderObject* pObject = new CAuroraRenderObject(this);
    pObject->Initialize();
    return pObject;
}

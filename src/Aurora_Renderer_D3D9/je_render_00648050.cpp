// Function: je_render_00648050
// Address:  0x00648050 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:52:16.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648050
/*
 * Notes:
 * Role & Subsystem: Compiler-generated virtual scalar deleting destructor (`scalar deleting destructor`) for a renderer buffer/resource wrapper class in Aurora_Renderer_D3D9.cpp (VA 0x00648050, 47 bytes), occupying vtable slot 0 of vtable 0x0070EEDC. Destroys the owned heap buffer at +0x04 and conditionally frees the object itself when invoked via `delete`.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, callee cleans 4 bytes via ret 4) taking the MSVC deleting-destructor bitmask flag at [esp+0x4] (accessed at [esp+0x8] after `push esi`), and returning `this` in EAX. CRenderBufferBase has its vtable pointer at +0x00 and an owned heap allocation pointer m_pData at +0x04.
 * 
 * Algorithm, Side Effects & Edge Cases: Saves ESI for `this`, loads m_pData (+0x04), resets the vtable pointer at [this] to 0x0070EEDC, and if m_pData is non-null, calls the cdecl deallocator at 0x006B423A (`free` / `operator delete[]`). Next tests bit 0 of the deleting-destructor flag (`flags & 1`); if set, calls `::operator delete` (0x006B2306) on `this`. Finally returns `this` in EAX. Safely handles null m_pData and stack-allocated destruction (`flags == 0`).
 * 
 * Compiler Codegen: MSVC 7.1 /O2 inlines `~CRenderBufferBase()` directly into the scalar deleting destructor thunk, interleaving `mov DWORD PTR [esi], vftable` between `test eax, eax` and `je`, and cleaning up each cdecl free call with `add esp, 4`.
 */

#include "je_common.h"

extern "C" void FreeRenderBuffer(void* pMemory);

class CRenderBufferBase {
public:
    void* m_pData;

    virtual ~CRenderBufferBase() {
        if (m_pData != 0) {
            FreeRenderBuffer(m_pData);
        }
    }
};

CRenderBufferBase* CreateRenderBuffer() {
    return new CRenderBufferBase();
}

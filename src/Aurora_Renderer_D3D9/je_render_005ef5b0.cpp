// Function: je_render_005ef5b0
// Address:  0x005ef5b0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:25:41.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef5b0
/*
 * Notes:
 * CAuroraScene::SetSceneResource (0x005ef5b0) replaces an owned sub-object pointer at offset +0x378 on an Aurora D3D9 scene/renderer object, destroying and freeing any previously attached instance before storing the new pointer.
 * 
 * Subsystem & Layout:
 * Located in the Aurora D3D9 renderer subsystem alongside sibling scene-property accessors operating on adjacent fields (+0x37C..+0x38C scalars, +0x394 and +0x3A0 Vector3 pairs, and +0x4B0/+0x4B4 float parameters).
 * - +0x378 m_pSceneResource (CAuroraSceneResource*): owned heap-allocated resource object whose non-virtual destructor lives at 0x005f4ec0 (thunk to 0x005f4190).
 * 
 * Parameters & Return:
 * - this (ECX): CAuroraScene* instance
 * - pResource ([esp+0x4], __thiscall, ret 0x4): CAuroraSceneResource* new pointer to take ownership of (may be NULL to clear).
 * - Returns void.
 * 
 * Algorithm & Side Effects:
 * Checks if m_pSceneResource is non-NULL; if so, invokes its destructor (0x005f4ec0) and frees its memory via CRT operator delete (0x006b2306). Then stores pResource into m_pSceneResource. Does not guard against self-assignment (passing the currently owned pointer would cause use-after-free).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) saves this in EDI and the old pointer in ESI, branching past the destructor/delete block when ESI is NULL. It tail-duplicates the final parameter load, store to [edi+0x378], register restores, and ret 0x4 across both the non-NULL and NULL paths, folding the stack cleanup (add esp, 4) after operator delete between the parameter load and member store.
 */

#include "je_common.h"

class CAuroraSceneResource {
public:
    ~CAuroraSceneResource();
};

class CAuroraScene {
public:
    uint8_t m_pad000[0x378];
    CAuroraSceneResource* m_pSceneResource;

    void SetSceneResource(CAuroraSceneResource* pResource);
};

void CAuroraScene::SetSceneResource(CAuroraSceneResource* pResource) {
    if (m_pSceneResource != 0) {
        delete m_pSceneResource;
    }
    m_pSceneResource = pResource;
}

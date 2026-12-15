// Function: je_render_005aa8f0
// Address:  0x005aa8f0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:24:43.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aa8f0
/*
 * Notes:
 * CAurObject::GetRenderLayer (VA 0x005aa8f0, 68 B, Aurora_Renderer_D3D9.cpp) determines which of two scene render-layer lists (index 0 or 1) contains this Aurora render object, defaulting to 0 when the object has no parent scene or is absent from both lists.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, no stack arguments): `CAurObject*` instance.
 * - `this+0x68` (`m_pScene`): `CAurScene*` owning scene pointer (nullable).
 * - `m_pScene+0x408` (`m_aRenderLayers[2]`): two consecutive 12-byte (`0xc`) `CExoArrayList<CAurObject*>` structures (`+0x00` `m_pElements`, `+0x04` `m_nCount`, `+0x08` `m_nCapacity`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `m_pScene == NULL`.
 * 2. Loops `i` from `0` to `1`, scanning `m_pScene->m_aRenderLayers[i]` via an inlined `Contains(this)` helper that counts all matching element pointers (`m_pElements[j] == this`).
 * 3. If the match count is non-zero, returns the layer index `i` (`0` or `1`); otherwise returns `0` after checking both lists. Read-only leaf method called from `0x5af430`, `0x5dded0`, and `0x5deb80`.
 * 
 * Codegen Notes:
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: keeps `this` in `ecx` throughout, advances `edi` by `0xc` across `m_aRenderLayers`, converts the inner `Contains` loop into a pointer-stepping countdown (`add edx, 4; sub esi, 1; jne`) with `lea ecx, [ecx+0]` loop alignment, and accumulates matches in `ebx`.
 */

#include "je_common.h"

class CAurObject;

struct CAurObjectArray {
    CAurObject** m_pElements;
    int m_nCount;
    int m_nCapacity;

    int Contains(CAurObject* pObj) const {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == pObj) {
                nMatches++;
            }
        }
        return nMatches;
    }
};

class CAurScene {
public:
    unsigned char m_pad00[0x408];
    CAurObjectArray m_aRenderLayers[2];
};

class CAurObject {
public:
    unsigned char m_pad00[0x68];
    CAurScene* m_pScene;

    int GetRenderLayer();
};

int CAurObject::GetRenderLayer() {
    if (m_pScene == 0) {
        return 0;
    }
    for (int i = 0; i < 2; i++) {
        if (m_pScene->m_aRenderLayers[i].Contains(this)) {
            return i;
        }
    }
    return 0;
}

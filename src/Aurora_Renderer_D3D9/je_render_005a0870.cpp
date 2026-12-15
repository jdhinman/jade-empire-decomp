// Function: je_render_005a0870
// Address:  0x005a0870 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:49:17.817Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a0870
/*
 * Notes:
 * Subsystem & Role:
 * Type-filtered render-node accessor (`CAuroraSceneObject::GetRenderNode`, `__thiscall`, 55 bytes) in `Aurora_Renderer_D3D9.cpp`. Returns the scene object's attached polymorphic render node at offset `+0x20c` either unconditionally (when passed the `-1` wildcard) or only when its runtime type tag matches the requested type ID.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `ESI`): pointer to `CAuroraSceneObject`, storing `IAuroraRenderNode* m_pRenderNode` at byte offset `+0x20c`.
 * - `nNodeType` (`[esp+0x4]` -> `EDI`): signed 32-bit node type filter; `-1` (`0xffffffff`) acts as an unconstrained wildcard.
 * - `IAuroraRenderNode`: exposes virtual method `int32_t GetNodeType()` at vtable slot 4 (byte offset `+0x10`).
 * 
 * Algorithm & Edge Cases:
 * 1. If `nNodeType == -1`, immediately returns `m_pRenderNode` (which may itself be null).
 * 2. Otherwise, checks `m_pRenderNode != 0`; if null, returns `0`.
 * 3. Queries `m_pRenderNode->GetNodeType()` (`vtable[4]`) and compares the returned type ID against `nNodeType`.
 * 4. Returns `m_pRenderNode` on match, or `0` on mismatch.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`, saving `ESI` (`this`) and `EDI` (`nNodeType`), ordering the `return 0` fallthrough path (`pop edi; xor eax, eax; pop esi; ret 0x4`) ahead of the shared `return m_pRenderNode` tail (`mov eax, [esi+0x20c]; pop edi; pop esi; ret 0x4`), and cleaning the single stack argument with `ret 0x4`.
 */

#include "je_common.h"

class IAuroraRenderNode {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int32_t GetNodeType();
};

class CAuroraSceneObject {
public:
    unsigned char m_pad00[0x20C];
    IAuroraRenderNode* m_pRenderNode;

    IAuroraRenderNode* GetRenderNode(int32_t nNodeType);
};

IAuroraRenderNode* CAuroraSceneObject::GetRenderNode(int32_t nNodeType) {
    if (nNodeType == -1 || (m_pRenderNode != 0 && m_pRenderNode->GetNodeType() == nNodeType)) {
        return m_pRenderNode;
    }
    return 0;
}

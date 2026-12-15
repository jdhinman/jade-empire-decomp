// Function: je_render_005ab040
// Address:  0x005ab040 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:04:33.625Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab040
/*
 * Notes:
 * CAuroraSceneObject::SetTargetNodeProperty is a D3D9 Aurora renderer setter in Aurora_Renderer_D3D9.cpp that updates a 16-byte Vector4 property on a specialized child node in the scene object's node tree.
 * 
 * Signature & Layout:
 * - Calling convention: __thiscall (`this` in ECX, 1 stack parameter `const Vector4& vValue`, `ret 0x4`).
 * - `CAuroraSceneObject`: stores its hierarchy root pointer `m_pRootNode` at offset `+0x6C`.
 * - `CAuroraNode`: stores the target 16-byte `Vector4` field `m_vProperty` at offset `+0x14`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bool bResult = false` (kept in `bl` via `xor bl, bl`).
 * 2. Calls `FindTargetNode(m_pRootNode)`, which queries each node's virtual accessor (vtable `+0x74`) and recursively scans its child array (`+0x30`) until a matching node is found.
 * 3. If found (`eax != 0`), copies all four 32-bit components of `vValue` into `pNode->m_vProperty` (`+0x14..+0x20`) using four scalar `mov` pairs and returns `true` (`mov al, 1`).
 * 4. If no matching node exists, performs no writes and returns `false` (`mov al, bl`).
 * 
 * Edge Cases & Codegen:
 * - Unlike its companion pointer-based getter, this setter takes a C++ reference and performs no null check on `vValue`.
 * - Keeping `bResult = false` across the call and setting `bResult = true` inside the `if` branch reproduces MSVC 7.1 `/O2` register coloring (`bl`) and tail-duplicated `pop ebx; ret 0x4` epilogues.
 */

#include "je_common.h"

struct CAuroraNode {
    uint8_t m_pad00[0x14];
    Vector4 m_vProperty;
};

struct CAuroraSceneObject {
    uint8_t m_pad00[0x6c];
    CAuroraNode* m_pRootNode;

    CAuroraNode* FindTargetNode(CAuroraNode* pNode);
    bool SetTargetNodeProperty(const Vector4& vValue);
};

bool CAuroraSceneObject::SetTargetNodeProperty(const Vector4& vValue) {
    bool bResult = false;
    CAuroraNode* pNode = FindTargetNode(m_pRootNode);
    if (pNode != 0) {
        pNode->m_vProperty = vValue;
        bResult = true;
    }
    return bResult;
}

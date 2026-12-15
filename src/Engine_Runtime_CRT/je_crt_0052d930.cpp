// Function: je_crt_0052d930
// Address:  0x0052d930 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:08:24.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d930
/*
 * Notes:
 * Subsystem & Role:
 * Target-selection highlight/flag cleanup method in Engine_Runtime_CRT.cpp (CGameClientSession::ClearSelectedTargetHighlight). When the session's active-target flag bit is set, retrieves the currently selected target object, clears bit 6 (`0x40`) on its visual entity's render flags, looks up the entity's registered scene node, and clears bit 4 (`0x10`) on the scene node's byte flag field.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` passed in ECX, zero stack arguments, and `void` return (`ret`). Preserves `esi` across the call to hold `this`.
 * 
 * Key Struct Offsets & Virtual Dispatch:
 * - `CGameClientSession + 0xEAC`: `CTargetSelectionList m_targetSelection` — embedded target list whose `GetSelectedTarget()` validates a signed `int16_t` index at `+0x51E` against count `+0x4F0` and returns the pointer from array `+0x4F8`.
 * - `CGameClientSession + 0xEE4`: `uint8_t m_nSessionFlags` — bit 0 (`0x01`) gates whether target highlight state is active.
 * - `CGameClientSession + 0x2650`: `CSceneNodeRegistry* m_pSceneRegistry` — scene node lookup table whose `GetNodeByIndex(int32_t nIndex, int32_t bValidate)` resolves a scene node pointer from an index.
 * - `CGameTargetObject` vtable offset `0x44` (slot 17, `GetVisualEntity()`): virtual accessor returning `CGameVisualEntity*`.
 * - `CGameVisualEntity + 0x04C`: `int32_t m_nSceneNodeIndex` — index passed to `CSceneNodeRegistry::GetNodeByIndex(..., 1)`.
 * - `CGameVisualEntity + 0x1E8`: `uint32_t m_nRenderFlags` — cleared with `&= ~0x40u` (`0xFFFFFFBF`).
 * - `CSceneNode + 0x038`: `uint8_t m_nNodeFlags` — cleared with `&= ~0x10u` (`0xEF`).
 * 
 * Algorithm, Side Effects & Edge Cases:
 * Guards every pointer dereference (`m_nSessionFlags & 0x01`, `pTarget != NULL`, `pVisual != NULL`, `pNode != NULL`) and exits immediately if any check fails. Mutates `pVisual->m_nRenderFlags` before querying `m_pSceneRegistry->GetNodeByIndex(pVisual->m_nSceneNodeIndex, 1)`, so even if the scene node lookup returns NULL, the visual entity's `0x40` render flag bit is already cleared.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) keeps `this` in `esi`, chains all four guard branches directly to the single `pop esi; ret` epilogue, emits 32-bit `and DWORD PTR [eax+0x1e8], 0xffffffbf` for the `uint32_t` mask and 8-bit `and BYTE PTR [eax+0x38], 0xef` for the `uint8_t` mask, and reuses `eax` across `GetSelectedTarget()`, `GetVisualEntity()`, `m_nSceneNodeIndex`, and `GetNodeByIndex()` without spilling any locals.
 */

#include <stddef.h>

struct CSceneNode {
    unsigned char m_pad00[0x38];
    uint8_t m_nNodeFlags;
};

struct CSceneNodeRegistry {
    CSceneNode* GetNodeByIndex(int32_t nIndex, int32_t bValidate);
};

struct CGameVisualEntity {
    unsigned char m_pad00[0x4C];
    int32_t m_nSceneNodeIndex;
    unsigned char m_pad50[0x198];
    uint32_t m_nRenderFlags;
};

class CGameTargetObject {
public:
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
    virtual CGameVisualEntity* GetVisualEntity();
};

struct CTargetSelectionList {
    unsigned char m_pad00[0x38];
    CGameTargetObject* GetSelectedTarget();
};

class CGameClientSession {
public:
    unsigned char m_pad00[0xEAC];
    CTargetSelectionList m_targetSelection;
    uint8_t m_nSessionFlags;
    unsigned char m_padEE5[0x176B];
    CSceneNodeRegistry* m_pSceneRegistry;

    void ClearSelectedTargetHighlight();
};

void CGameClientSession::ClearSelectedTargetHighlight() {
    if (m_nSessionFlags & 0x01) {
        CGameTargetObject* pTarget = m_targetSelection.GetSelectedTarget();
        if (pTarget != NULL) {
            CGameVisualEntity* pVisual = pTarget->GetVisualEntity();
            if (pVisual != NULL) {
                pVisual->m_nRenderFlags &= ~0x40u;
                CSceneNode* pNode = m_pSceneRegistry->GetNodeByIndex(pVisual->m_nSceneNodeIndex, 1);
                if (pNode != NULL) {
                    pNode->m_nNodeFlags &= ~0x10u;
                }
            }
        }
    }
}

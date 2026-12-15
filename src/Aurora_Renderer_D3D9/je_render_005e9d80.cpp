// Function: je_render_005e9d80
// Address:  0x005e9d80 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:39:05.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9d80
/*
 * Notes:
 * Role and Subsystem:
 * CAurScene::UpdateSceneNodes (Aurora_Renderer_D3D9.cpp, vtable slot at 0x0070b53c) dispatches a per-node update or notification callback across all registered scene nodes owned by a D3D9 renderer scene instance while tracking the active scene globally.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CAurScene* scene object.
 *   - +0x3c: CAurSceneNode** m_pSceneNodes (pointer array backing the scene node list).
 *   - +0x40: int m_nNumSceneNodes (active element count in the scene node list).
 *   - +0x3ad: unsigned char m_bSceneDirty (byte flag cleared at the start of the pass).
 * - nUpdateParam ([esp+4], callee-cleaned via ret 4): 32-bit parameter forwarded verbatim to each node's virtual callback.
 * - Global 0x0079e124 (g_pCurrentScene): stores the currently executing CAurScene* during the traversal and is reset to NULL upon completion.
 * 
 * Algorithm and Side Effects:
 * 1. Clears m_bSceneDirty (offset +0x3ad) to 0 and sets g_pCurrentScene = this.
 * 2. Reads m_nNumSceneNodes (offset +0x40) into nIndex. If zero, bypasses the loop completely without spilling EBP.
 * 3. Otherwise loops backward while nIndex != 0: decrements nIndex, re-checks nIndex < m_nNumSceneNodes, reloads m_pSceneNodes[nIndex], and invokes virtual method slot 137 (vtable offset +0x224, OnSceneUpdate) with nUpdateParam.
 * 4. Clears g_pCurrentScene to NULL before returning.
 * 
 * Edge Cases and Invariants:
 * Iterating in reverse combined with re-validating nIndex < m_nNumSceneNodes on every iteration safely tolerates callbacks that remove or shrink entries in m_pSceneNodes during dispatch, preventing out-of-bounds reads if the list shrinks mid-pass. Note that g_pCurrentScene is not saved/restored as a stack, so nested re-entrant calls on different scenes are not supported.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy /G7): holds this in EDI and nIndex in ESI, defers push ebp / mov ebp, [esp+0x10] into the non-zero loop entry path, emits sub esi, 1 (Pentium 4 /G7 idiom) with a 3-byte lea ecx, [ecx+0] loop alignment NOP, and schedules the final store to g_pCurrentScene between pop edi and pop esi.
 */

#include "je_common.h"

class CAurSceneNode {
public:
    virtual void VSlot000() = 0; virtual void VSlot001() = 0; virtual void VSlot002() = 0; virtual void VSlot003() = 0;
    virtual void VSlot004() = 0; virtual void VSlot005() = 0; virtual void VSlot006() = 0; virtual void VSlot007() = 0;
    virtual void VSlot008() = 0; virtual void VSlot009() = 0; virtual void VSlot010() = 0; virtual void VSlot011() = 0;
    virtual void VSlot012() = 0; virtual void VSlot013() = 0; virtual void VSlot014() = 0; virtual void VSlot015() = 0;
    virtual void VSlot016() = 0; virtual void VSlot017() = 0; virtual void VSlot018() = 0; virtual void VSlot019() = 0;
    virtual void VSlot020() = 0; virtual void VSlot021() = 0; virtual void VSlot022() = 0; virtual void VSlot023() = 0;
    virtual void VSlot024() = 0; virtual void VSlot025() = 0; virtual void VSlot026() = 0; virtual void VSlot027() = 0;
    virtual void VSlot028() = 0; virtual void VSlot029() = 0; virtual void VSlot030() = 0; virtual void VSlot031() = 0;
    virtual void VSlot032() = 0; virtual void VSlot033() = 0; virtual void VSlot034() = 0; virtual void VSlot035() = 0;
    virtual void VSlot036() = 0; virtual void VSlot037() = 0; virtual void VSlot038() = 0; virtual void VSlot039() = 0;
    virtual void VSlot040() = 0; virtual void VSlot041() = 0; virtual void VSlot042() = 0; virtual void VSlot043() = 0;
    virtual void VSlot044() = 0; virtual void VSlot045() = 0; virtual void VSlot046() = 0; virtual void VSlot047() = 0;
    virtual void VSlot048() = 0; virtual void VSlot049() = 0; virtual void VSlot050() = 0; virtual void VSlot051() = 0;
    virtual void VSlot052() = 0; virtual void VSlot053() = 0; virtual void VSlot054() = 0; virtual void VSlot055() = 0;
    virtual void VSlot056() = 0; virtual void VSlot057() = 0; virtual void VSlot058() = 0; virtual void VSlot059() = 0;
    virtual void VSlot060() = 0; virtual void VSlot061() = 0; virtual void VSlot062() = 0; virtual void VSlot063() = 0;
    virtual void VSlot064() = 0; virtual void VSlot065() = 0; virtual void VSlot066() = 0; virtual void VSlot067() = 0;
    virtual void VSlot068() = 0; virtual void VSlot069() = 0; virtual void VSlot070() = 0; virtual void VSlot071() = 0;
    virtual void VSlot072() = 0; virtual void VSlot073() = 0; virtual void VSlot074() = 0; virtual void VSlot075() = 0;
    virtual void VSlot076() = 0; virtual void VSlot077() = 0; virtual void VSlot078() = 0; virtual void VSlot079() = 0;
    virtual void VSlot080() = 0; virtual void VSlot081() = 0; virtual void VSlot082() = 0; virtual void VSlot083() = 0;
    virtual void VSlot084() = 0; virtual void VSlot085() = 0; virtual void VSlot086() = 0; virtual void VSlot087() = 0;
    virtual void VSlot088() = 0; virtual void VSlot089() = 0; virtual void VSlot090() = 0; virtual void VSlot091() = 0;
    virtual void VSlot092() = 0; virtual void VSlot093() = 0; virtual void VSlot094() = 0; virtual void VSlot095() = 0;
    virtual void VSlot096() = 0; virtual void VSlot097() = 0; virtual void VSlot098() = 0; virtual void VSlot099() = 0;
    virtual void VSlot100() = 0; virtual void VSlot101() = 0; virtual void VSlot102() = 0; virtual void VSlot103() = 0;
    virtual void VSlot104() = 0; virtual void VSlot105() = 0; virtual void VSlot106() = 0; virtual void VSlot107() = 0;
    virtual void VSlot108() = 0; virtual void VSlot109() = 0; virtual void VSlot110() = 0; virtual void VSlot111() = 0;
    virtual void VSlot112() = 0; virtual void VSlot113() = 0; virtual void VSlot114() = 0; virtual void VSlot115() = 0;
    virtual void VSlot116() = 0; virtual void VSlot117() = 0; virtual void VSlot118() = 0; virtual void VSlot119() = 0;
    virtual void VSlot120() = 0; virtual void VSlot121() = 0; virtual void VSlot122() = 0; virtual void VSlot123() = 0;
    virtual void VSlot124() = 0; virtual void VSlot125() = 0; virtual void VSlot126() = 0; virtual void VSlot127() = 0;
    virtual void VSlot128() = 0; virtual void VSlot129() = 0; virtual void VSlot130() = 0; virtual void VSlot131() = 0;
    virtual void VSlot132() = 0; virtual void VSlot133() = 0; virtual void VSlot134() = 0; virtual void VSlot135() = 0;
    virtual void VSlot136() = 0;
    virtual void OnSceneUpdate(int nUpdateParam) = 0;
};

class CAurScene {
public:
    unsigned char m_pad00[0x3c];
    CAurSceneNode** m_pSceneNodes;
    int m_nNumSceneNodes;
    unsigned char m_pad44[0x369];
    unsigned char m_bSceneDirty;

    void UpdateSceneNodes(int nUpdateParam);
};

extern CAurScene* g_pCurrentScene;

void CAurScene::UpdateSceneNodes(int nUpdateParam) {
    m_bSceneDirty = 0;
    g_pCurrentScene = this;
    int nIndex = m_nNumSceneNodes;
    while (nIndex != 0) {
        --nIndex;
        if (nIndex < m_nNumSceneNodes) {
            m_pSceneNodes[nIndex]->OnSceneUpdate(nUpdateParam);
        }
    }
    g_pCurrentScene = 0;
}

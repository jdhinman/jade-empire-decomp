// Function: je_game_004b67c0
// Address:  0x004b67c0 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:46.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b67c0
/*
 * Notes:
 * CNWSCreatureVisual::DetachAllEffects (0x004b67c0, 156 bytes) detaches up to six visual attachment/effect pointers stored on a creature from its model's target node (node type 0xff) and clears the primary attachment flag.
 * 
 * Parameters & Key Fields:
 * - this (CNWSCreatureVisual*): Creature instance with:
 *   - vtable +0xcc (GetVisualModel): Returns CAuroraModel* whose vtable +0x0c (GetNodeByType(0xff)) yields the target CAuroraNode* (vtable +0x68 = DetachEffect).
 *   - m_pEffect0..m_pEffect5 (+0x35c..+0x370, 6 consecutive void* slots): Attached visual effect pointers.
 *   - m_bEffect0Attached (+0x640, int): Guard flag checked before detaching m_pEffect0 and unconditionally cleared to 0 afterward.
 * 
 * Algorithm & Side Effects:
 * 1. Obtains pNode = GetVisualModel()->GetNodeByType(0xff).
 * 2. If m_pEffect0 != NULL and m_bEffect0Attached != 0, calls pNode->DetachEffect(m_pEffect0); then clears m_bEffect0Attached = 0.
 * 3. For each of m_pEffect1 through m_pEffect5, if non-null, calls pNode->DetachEffect(m_pEffectN).
 * 
 * Compiler & Codegen Notes:
 * - Keeps this in esi and pNode in edi with zero stack frame; MSVC schedules m_bEffect0Attached = 0 between testing m_pEffect1 and branching on it, and reuses esi for m_pEffect5 on the final check.
 */

#include "je_common.h"

class CAuroraNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64();
    virtual void DetachEffect(void* pEffect);
};

class CAuroraModel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAuroraNode* GetNodeByType(int nNodeType);
};

class CNWSCreatureVisual {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8();
    virtual CAuroraModel* GetVisualModel();

    unsigned char m_pad04[0x358];
    void* m_pEffect0;
    void* m_pEffect1;
    void* m_pEffect2;
    void* m_pEffect3;
    void* m_pEffect4;
    void* m_pEffect5;
    unsigned char m_pad374[0x2CC];
    int m_bEffect0Attached;

    void DetachAllEffects();
};

void CNWSCreatureVisual::DetachAllEffects() {
    CAuroraNode* pNode = GetVisualModel()->GetNodeByType(0xff);
    if (m_pEffect0 != 0 && m_bEffect0Attached != 0) {
        pNode->DetachEffect(m_pEffect0);
    }
    m_bEffect0Attached = 0;

    if (m_pEffect1 != 0) {
        pNode->DetachEffect(m_pEffect1);
    }
    if (m_pEffect2 != 0) {
        pNode->DetachEffect(m_pEffect2);
    }
    if (m_pEffect3 != 0) {
        pNode->DetachEffect(m_pEffect3);
    }
    if (m_pEffect4 != 0) {
        pNode->DetachEffect(m_pEffect4);
    }
    if (m_pEffect5 != 0) {
        pNode->DetachEffect(m_pEffect5);
    }
}

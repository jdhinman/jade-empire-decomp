// Function: je_game_004b6950
// Address:  0x004b6950 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:01:59.335Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6950
/*
 * Notes:
 * Role & Subsystem: Retrieves the world-space position of an equipped creature weapon/hand attachment (modeled as CCreatureCombat::GetWeaponPosition in BioWare_GameLogic.cpp), called from 0x004bb480, with a bounding-box center fallback when the attachment or scene node is unavailable.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, hidden 12-byte CVector3 return buffer at [esp+0x14], int nWeaponSide at [esp+0x18]; callee cleans 8 bytes via ret 0x8).
 * - CCreatureCombat::m_vBoundsMin at +0x44 (CVector3, 12 B).
 * - CCreatureCombat::m_vBoundsExtent at +0x50 (CVector3, 12 B).
 * - CCreatureCombat::m_pEquipment at +0x37C (CEquipmentRig*).
 * - CEquipmentRig::m_ppAttachments at +0x14 (IAttachment**).
 * - IAttachment vtable +0x84 (slot 33): GetSceneNode() returning CSceneNode*.
 * - CSceneNode::GetWorldPosition() at 0x005e3b60 returning const CVector3& in EAX.
 * 
 * Algorithm & Side Effects:
 * 1. Maps nWeaponSide == 0 to attachment index 5 and nWeaponSide == 1 to attachment index 7; any other value jumps directly to the fallback path.
 * 2. Walks m_pEquipment -> m_ppAttachments[nAttachIndex] -> GetSceneNode(), checking each pointer for null.
 * 3. When a valid scene node exists, calls GetWorldPosition() and copies its 3 floats into the return buffer.
 * 4. Otherwise computes and returns m_vBoundsMin + m_vBoundsExtent * 0.5f.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Safely handles missing equipment rig, attachment array, attachment entry, or scene node without dereferencing null.
 * - MSVC 7.1 (/O2) merges both fallback returns into a single tail block, spills the x/y products of operator*(0.5f) into the 12-byte local frame, and evaluates CVector3(x+rhs.x, y+rhs.y, z+rhs.z) right-to-left on the x87 stack so z, y, x pop directly into [eax], [eax+4], [eax+8].
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator*(float fScale) const {
        return CVector3(x * fScale, y * fScale, z * fScale);
    }

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

class CSceneNode {
public:
    const CVector3& GetWorldPosition();
};

class IAttachment {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void VSlot13() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot15() = 0;
    virtual void VSlot16() = 0;
    virtual void VSlot17() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot19() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot21() = 0;
    virtual void VSlot22() = 0;
    virtual void VSlot23() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot25() = 0;
    virtual void VSlot26() = 0;
    virtual void VSlot27() = 0;
    virtual void VSlot28() = 0;
    virtual void VSlot29() = 0;
    virtual void VSlot30() = 0;
    virtual void VSlot31() = 0;
    virtual void VSlot32() = 0;
    virtual CSceneNode* GetSceneNode() = 0;
};

struct CEquipmentRig {
    unsigned char m_pad00[0x14];
    IAttachment** m_ppAttachments;
};

class CCreatureCombat {
public:
    unsigned char m_pad00[0x44];
    CVector3 m_vBoundsMin;
    CVector3 m_vBoundsExtent;
    unsigned char m_pad5C[0x320];
    CEquipmentRig* m_pEquipment;

    CVector3 GetWeaponPosition(int nWeaponSide);
};

CVector3 CCreatureCombat::GetWeaponPosition(int nWeaponSide) {
    int nAttachIndex;
    if (nWeaponSide == 0) {
        nAttachIndex = 5;
    } else if (nWeaponSide == 1) {
        nAttachIndex = 7;
    } else {
        return m_vBoundsMin + m_vBoundsExtent * 0.5f;
    }

    if (m_pEquipment && m_pEquipment->m_ppAttachments) {
        IAttachment* pAttach = m_pEquipment->m_ppAttachments[nAttachIndex];
        if (pAttach) {
            CSceneNode* pNode = pAttach->GetSceneNode();
            if (pNode) {
                return pNode->GetWorldPosition();
            }
        }
    }

    return m_vBoundsMin + m_vBoundsExtent * 0.5f;
}

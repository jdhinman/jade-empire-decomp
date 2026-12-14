// Function: je_game_004503a0
// Address:  0x004503a0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:52.642Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004503a0
/*
 * Notes:
 * Role & Subsystem: Computes a creature's head height above its root model position (modeled as CCreatureAppearance::GetHeadHeight in BioWare_GameLogic.cpp), used by camera/targeting/UI height queries across six callers (0x00414a10, 0x00416450, 0x00417010, 0x00434b90, 0x00438650, 0x0043c0d0).
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, returns float on x87 ST(0)).
 * - CCreatureAppearance::m_pModel at offset +0x00 (IModel*).
 * - IModel vtable +0x0C (slot 3): GetPart(int nPartId) — invoked with 0xFF.
 * - IModel vtable +0x44 (slot 17): GetPosition() — returns CVector3 by value via hidden stack buffer.
 * - IModelPart vtable +0xE4 (slot 57): GetBoneWorldTransform(const char*, CVector3*, CQuaternion*).
 * 
 * Algorithm & Side Effects:
 * 1. If m_pModel is null, returns 0.0f.
 * 2. Initializes a local CVector3 vHeadPos to (0, 0, 0) and a local CQuaternion qHeadOrient to identity (w=1, x=0, y=0, z=0), then queries m_pModel->GetPart(0xFF).
 * 3. If the part pointer is null, returns 0.0f.
 * 4. Calls pPart->GetBoneWorldTransform("HeadBone", &vHeadPos, &qHeadOrient).
 * 5. If vHeadPos.z equals 0.0f (e.g., missing or unposed HeadBone), returns a default fallback height of 1.5f.
 * 6. Otherwise returns vHeadPos.z - m_pModel->GetPosition().z.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Stack frame is 0x28 bytes (12 B vHeadPos, 12 B temporary GetPosition() return buffer, 16 B qHeadOrient) with only ESI saved.
 * - MSVC 7.1 (/O2) inlines both default constructors with immediate DWORD stores (0x3F800000 for w=1.0f) and emits fucompp/fnstsw/test ah, 0x44/jp for the exact zero comparison.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

class IModelPart {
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
    virtual void VSlot33() = 0;
    virtual void VSlot34() = 0;
    virtual void VSlot35() = 0;
    virtual void VSlot36() = 0;
    virtual void VSlot37() = 0;
    virtual void VSlot38() = 0;
    virtual void VSlot39() = 0;
    virtual void VSlot40() = 0;
    virtual void VSlot41() = 0;
    virtual void VSlot42() = 0;
    virtual void VSlot43() = 0;
    virtual void VSlot44() = 0;
    virtual void VSlot45() = 0;
    virtual void VSlot46() = 0;
    virtual void VSlot47() = 0;
    virtual void VSlot48() = 0;
    virtual void VSlot49() = 0;
    virtual void VSlot50() = 0;
    virtual void VSlot51() = 0;
    virtual void VSlot52() = 0;
    virtual void VSlot53() = 0;
    virtual void VSlot54() = 0;
    virtual void VSlot55() = 0;
    virtual void VSlot56() = 0;
    virtual void GetBoneWorldTransform(const char* sBoneName, CVector3* pPos, CQuaternion* pOrient) = 0;
};

class IModel {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual IModelPart* GetPart(int nPartId) = 0;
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
    virtual CVector3 GetPosition() = 0;
};

class CCreatureAppearance {
public:
    IModel* m_pModel;

    float GetHeadHeight();
};

float CCreatureAppearance::GetHeadHeight() {
    if (m_pModel) {
        CVector3 vHeadPos;
        CQuaternion qHeadOrient;
        IModelPart* pPart = m_pModel->GetPart(0xFF);
        if (pPart) {
            pPart->GetBoneWorldTransform("HeadBone", &vHeadPos, &qHeadOrient);
            if (vHeadPos.z == 0.0f) {
                return 1.5f;
            }
            return vHeadPos.z - m_pModel->GetPosition().z;
        }
    }
    return 0.0f;
}

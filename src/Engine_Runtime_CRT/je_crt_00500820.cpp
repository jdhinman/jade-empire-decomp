// Function: je_crt_00500820
// Address:  0x00500820 (397 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:37:45.021Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500820
/*
 * Notes:
 * CCreatureModelViewer::ApplyModelSnapshot (0x00500820, 397 bytes, Engine_Runtime_CRT.cpp) applies saved transform and animation playback states from a snapshot structure onto up to three attached Aurora model instances (body, primary weapon, and secondary weapon).
 * 
 * Parameters & Layout:
 * - this (CCreatureModelViewer*): viewer/actor controller storing CAurModelInstance* m_pBodyModel (+0x40), m_pPrimaryWeaponModel (+0x90), and m_pSecondaryWeaponModel (+0x94).
 * - pSnapshot (CCharacterModelSnapshot*): contains three 0x24-byte CModelPartState blocks at offsets +0x00 (m_BodyPart), +0x24 (m_SecondaryPart), and +0x48 (m_PrimaryPart).
 * - CModelPartState (0x24 bytes): { int m_nAnimCount (+0x00), CModelAnimEntry* m_pAnims (+0x04), CVector3 m_vPosition (+0x08), CQuaternion m_qOrientation (+0x14) }.
 * - CModelAnimEntry (0x1C bytes): { CAnimResRef m_resAnim (+0x00, 16-byte resref with GetResRefStr at 0x0043F350), float m_fSpeed (+0x10), int m_nLooping (+0x14), int m_nBlendMode (+0x18) }.
 * 
 * Algorithm & Side Effects:
 * Executes three symmetrical blocks in order: (m_pBodyModel, m_BodyPart at +0x00), (m_pPrimaryWeaponModel, m_PrimaryPart at +0x48), and (m_pSecondaryWeaponModel, m_SecondaryPart at +0x24). For each pair where both the model pointer and m_pAnims are non-null, invokes SetPosition (vtable +0xF4) and SetOrientation (vtable +0xFC), then iterates i from 0 to m_nAnimCount - 1 calling PlayAnimation (vtable +0x18) with (m_resAnim.GetResRefStr(), m_nLooping, m_nBlendMode, m_fSpeed, -1.0f, 0).
 * 
 * Modding & Codegen Notes:
 * Used to synchronize character and weapon model poses/animations (such as portrait/preview renders or state restoration). Notice that m_PrimaryPart (+0x48) is applied before m_SecondaryPart (+0x24), matching the target's exact block ordering.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;
};

class CAnimResRef {
public:
    char m_szResRef[16];

    const char* GetResRefStr();
};

struct CModelAnimEntry {
    CAnimResRef m_resAnim;
    float m_fSpeed;
    int m_nLooping;
    int m_nBlendMode;
};

struct CModelPartState {
    int m_nAnimCount;
    CModelAnimEntry* m_pAnims;
    CVector3 m_vPosition;
    CQuaternion m_qOrientation;
};

struct CCharacterModelSnapshot {
    CModelPartState m_BodyPart;
    CModelPartState m_SecondaryPart;
    CModelPartState m_PrimaryPart;
};

class CAurModelInstance {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void PlayAnimation(const char* szAnim, int nLooping, int nBlendMode, float fSpeed, float fBlendTime, int nUnknown) = 0;
    virtual void Pad07() = 0; virtual void Pad08() = 0; virtual void Pad09() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0;
    virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0;
    virtual void Pad19() = 0; virtual void Pad20() = 0; virtual void Pad21() = 0;
    virtual void Pad22() = 0; virtual void Pad23() = 0; virtual void Pad24() = 0;
    virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0;
    virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0;
    virtual void Pad34() = 0; virtual void Pad35() = 0; virtual void Pad36() = 0;
    virtual void Pad37() = 0; virtual void Pad38() = 0; virtual void Pad39() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0;
    virtual void Pad43() = 0; virtual void Pad44() = 0; virtual void Pad45() = 0;
    virtual void Pad46() = 0; virtual void Pad47() = 0; virtual void Pad48() = 0;
    virtual void Pad49() = 0; virtual void Pad50() = 0; virtual void Pad51() = 0;
    virtual void Pad52() = 0; virtual void Pad53() = 0; virtual void Pad54() = 0;
    virtual void Pad55() = 0; virtual void Pad56() = 0; virtual void Pad57() = 0;
    virtual void Pad58() = 0; virtual void Pad59() = 0; virtual void Pad60() = 0;
    virtual void SetPosition(const CVector3* pvPos) = 0;
    virtual void Pad62() = 0;
    virtual void SetOrientation(const CQuaternion* pqOrient) = 0;
};

class CCreatureModelViewer {
public:
    unsigned char m_pad00[0x40];
    CAurModelInstance* m_pBodyModel;
    unsigned char m_pad44[0x4C];
    CAurModelInstance* m_pPrimaryWeaponModel;
    CAurModelInstance* m_pSecondaryWeaponModel;

    void ApplyModelSnapshot(CCharacterModelSnapshot* pSnapshot);
};

void CCreatureModelViewer::ApplyModelSnapshot(CCharacterModelSnapshot* pSnapshot) {
    int i;
    if (m_pBodyModel && pSnapshot->m_BodyPart.m_pAnims) {
        m_pBodyModel->SetPosition(&pSnapshot->m_BodyPart.m_vPosition);
        m_pBodyModel->SetOrientation(&pSnapshot->m_BodyPart.m_qOrientation);
        for (i = 0; i < pSnapshot->m_BodyPart.m_nAnimCount; ++i) {
            m_pBodyModel->PlayAnimation(
                pSnapshot->m_BodyPart.m_pAnims[i].m_resAnim.GetResRefStr(),
                pSnapshot->m_BodyPart.m_pAnims[i].m_nLooping,
                pSnapshot->m_BodyPart.m_pAnims[i].m_nBlendMode,
                pSnapshot->m_BodyPart.m_pAnims[i].m_fSpeed,
                -1.0f,
                0
            );
        }
    }
    if (m_pPrimaryWeaponModel && pSnapshot->m_PrimaryPart.m_pAnims) {
        m_pPrimaryWeaponModel->SetPosition(&pSnapshot->m_PrimaryPart.m_vPosition);
        m_pPrimaryWeaponModel->SetOrientation(&pSnapshot->m_PrimaryPart.m_qOrientation);
        for (i = 0; i < pSnapshot->m_PrimaryPart.m_nAnimCount; ++i) {
            m_pPrimaryWeaponModel->PlayAnimation(
                pSnapshot->m_PrimaryPart.m_pAnims[i].m_resAnim.GetResRefStr(),
                pSnapshot->m_PrimaryPart.m_pAnims[i].m_nLooping,
                pSnapshot->m_PrimaryPart.m_pAnims[i].m_nBlendMode,
                pSnapshot->m_PrimaryPart.m_pAnims[i].m_fSpeed,
                -1.0f,
                0
            );
        }
    }
    if (m_pSecondaryWeaponModel && pSnapshot->m_SecondaryPart.m_pAnims) {
        m_pSecondaryWeaponModel->SetPosition(&pSnapshot->m_SecondaryPart.m_vPosition);
        m_pSecondaryWeaponModel->SetOrientation(&pSnapshot->m_SecondaryPart.m_qOrientation);
        for (i = 0; i < pSnapshot->m_SecondaryPart.m_nAnimCount; ++i) {
            m_pSecondaryWeaponModel->PlayAnimation(
                pSnapshot->m_SecondaryPart.m_pAnims[i].m_resAnim.GetResRefStr(),
                pSnapshot->m_SecondaryPart.m_pAnims[i].m_nLooping,
                pSnapshot->m_SecondaryPart.m_pAnims[i].m_nBlendMode,
                pSnapshot->m_SecondaryPart.m_pAnims[i].m_fSpeed,
                -1.0f,
                0
            );
        }
    }
}

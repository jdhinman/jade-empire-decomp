// Function: je_render_005aacf0
// Address:  0x005aacf0 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:37:33.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005aacf0
/*
 * Notes:
 * CAurModel::UpdateLodAndFade computes a scene model's effective level-of-detail distance m_fLodDistance (+0x1f8) and distance-based fade alpha m_fFadeAlpha (+0x144). If IsLodSystemEnabled() returns false, it resets m_fLodDistance to 0.0f and m_fFadeAlpha to 1.0f. If attached to a parent via m_pParentLink (+0x20c)->GetParentHolder() (vtable +0x14), it updates the parent model (vtable +0x26c) and copies its m_fLodDistance and m_fFadeAlpha. Otherwise, it initializes m_fLodDistance from m_fCameraDistance (+0x18), computes the bounding-box diagonal length from m_vBoundsMax (+0x1dc) - m_vBoundsMin (+0x1d0), and divides m_fLodDistance by (fDiagLen / 3.52f) when fDiagLen exceeds 3.52f. If m_pModelFlags (+0x44) has bit 2 or bit 5 set at +0x50 and IsFadeEnabled() (+0x120) is true, it linearly fades m_fFadeAlpha from 1.0f at g_fFadeStartDist to 0.0f at g_fFadeEndDist.
 */

extern float g_fFadeStartDist;
extern float g_fFadeEndDist;

struct SVector3 {
    float x;
    float y;
    float z;
};

float ComputeVectorLength(const SVector3* pVec);

struct CAurModel;

struct CAurParentHolder {
    unsigned int m_pad00[5];
    CAurModel* m_pParentModel;
};

struct CAurParentLink {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual CAurParentHolder* GetParentHolder() = 0;
};

struct CAurModelFlags {
    unsigned int m_pad00[20];
    unsigned char m_bBit0 : 1;
    unsigned char m_bBit1 : 1;
    unsigned char m_bFadeFlagA : 1;
    unsigned char m_bBit3 : 1;
    unsigned char m_bBit4 : 1;
    unsigned char m_bFadeFlagB : 1;
};

struct CAurModel {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual bool IsFadeEnabled() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1BC() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C4() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1CC() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D4() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1DC() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E4() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1EC() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F4() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc1FC() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc204() = 0;
    virtual void VFunc208() = 0;
    virtual void VFunc20C() = 0;
    virtual void VFunc210() = 0;
    virtual void VFunc214() = 0;
    virtual void VFunc218() = 0;
    virtual void VFunc21C() = 0;
    virtual void VFunc220() = 0;
    virtual void VFunc224() = 0;
    virtual void VFunc228() = 0;
    virtual void VFunc22C() = 0;
    virtual void VFunc230() = 0;
    virtual void VFunc234() = 0;
    virtual void VFunc238() = 0;
    virtual void VFunc23C() = 0;
    virtual void VFunc240() = 0;
    virtual void VFunc244() = 0;
    virtual void VFunc248() = 0;
    virtual void VFunc24C() = 0;
    virtual void VFunc250() = 0;
    virtual void VFunc254() = 0;
    virtual void VFunc258() = 0;
    virtual void VFunc25C() = 0;
    virtual void VFunc260() = 0;
    virtual void VFunc264() = 0;
    virtual void VFunc268() = 0;
    virtual void UpdateParentLod() = 0;

    unsigned int m_pad04[5];
    float m_fCameraDistance;
    unsigned int m_pad1C[10];
    CAurModelFlags* m_pModelFlags;
    unsigned int m_pad48[63];
    float m_fFadeAlpha;
    unsigned int m_pad148[34];
    SVector3 m_vBoundsMin;
    SVector3 m_vBoundsMax;
    unsigned int m_pad1E8[4];
    float m_fLodDistance;
    unsigned int m_pad1FC[4];
    CAurParentLink* m_pParentLink;

    bool HasFlagA() { if (m_pModelFlags) return m_pModelFlags->m_bFadeFlagA; return false; }
    bool HasFlagB() { if (m_pModelFlags) return m_pModelFlags->m_bFadeFlagB; return false; }
    bool IsLodSystemEnabled();
    void UpdateLodAndFade();
};

void CAurModel::UpdateLodAndFade() {
    if (!IsLodSystemEnabled()) {
        m_fLodDistance = 0.0f;
        m_fFadeAlpha = 1.0f;
        return;
    }
    if (m_pParentLink != 0 && m_pParentLink->GetParentHolder() != 0) {
        CAurModel* pParent = m_pParentLink->GetParentHolder()->m_pParentModel;
        pParent->UpdateParentLod();
        m_fLodDistance = pParent->m_fLodDistance;
        m_fFadeAlpha = pParent->m_fFadeAlpha;
        return;
    }
    float fDist;
    fDist = m_fLodDistance = m_fCameraDistance;
    SVector3 vDiag;
    vDiag.x = m_vBoundsMax.x - m_vBoundsMin.x;
    vDiag.y = m_vBoundsMax.y - m_vBoundsMin.y;
    vDiag.z = m_vBoundsMax.z - m_vBoundsMin.z;
    float fDiagLen = ComputeVectorLength(&vDiag);
    if (fDiagLen > 3.52f) {
        m_fLodDistance = m_fLodDistance / (fDiagLen * 0.28409091f);
    }
    if (HasFlagA() || HasFlagB()) {
        if (IsFadeEnabled()) {
            if (fDist < g_fFadeStartDist) {
                m_fFadeAlpha = 1.0f;
                return;
            }
            if (fDist > g_fFadeEndDist) {
                m_fFadeAlpha = 0.0f;
            } else {
                m_fFadeAlpha = (g_fFadeEndDist - fDist) / (g_fFadeEndDist - g_fFadeStartDist);
            }
            return;
        }
    }
    m_fFadeAlpha = 1.0f;
}

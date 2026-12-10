// Function: je_ui_00437990
// Address:  0x00437990 (381 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:46:41.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437990
/*
 * Notes:
 * CMovementController::ComputeMoveSpeed determines the target locomotion speed for a creature based on override mode, remaining distance to destination, and sprinting eligibility. Parameters: implicit this pointer in ecx (CMovementController*). If m_nSpeedOverrideMode (+0xf4) is not -1, a switch directly returns m_fSpeedMode0 (+0x40), m_fSpeedMode1 (+0x44), m_fSpeedMode2 (+0x48), or m_fRunSpeed (+0x4c) from m_pOwner->m_pSpeedStats (+0x524). In automatic mode (-1), it computes planar XY distance fDist from m_pOwner->m_vPosition (+0x44) to m_vGoalPos (+0xb4) via ComputeVectorLength2D. When (fDist > 5.0f || HasCombatStateFlag(0x2d)) and fDist > 0.5f, with sprinting permitted (m_bWalkModeLocked == 0, m_bCanSprint != 0, m_bForceWalkFlag == 0, and virtual GetEncumbranceScale < 1.0f), it enables combat state flag 0x2d and returns m_fRunSpeed. Otherwise it clears flag 0x2d and returns m_fBaseWalkSpeed (+0x70) from the creature's 188-byte SAppearanceEntry in CClientRules::m_aAppearances (+0x4c).
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

float __cdecl ComputeVectorLength2D(const SVector3* pVec);

struct SAppearanceEntry {
    unsigned int m_pad00[28];
    float m_fBaseWalkSpeed;
    unsigned int m_pad74[18];
};

struct CAppearanceArray {
    SAppearanceEntry* m_pElement;
    unsigned int m_nNum;

    __forceinline SAppearanceEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nNum) {
            return &m_pElement[nIndex];
        }
        return 0;
    }
};

struct CClientRules {
    unsigned int m_pad00[19];
    CAppearanceArray m_aAppearances;
};

struct CClientExoApp {
    unsigned int m_pad00[3];
    CClientRules* m_pRules;
};

struct CAppManager {
    unsigned int m_pad00[43];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

struct CCreatureSpeedStats {
    unsigned int m_pad00[16];
    float m_fSpeedMode0;
    float m_fSpeedMode1;
    float m_fSpeedMode2;
    float m_fRunSpeed;
    unsigned int m_pad50;
    int m_bForceWalkFlag;
};

struct CCreatureObject {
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
    virtual float GetEncumbranceScale() = 0;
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
    virtual unsigned int GetAppearanceId() = 0;

    unsigned int m_pad04[16];
    SVector3 m_vPosition;
    unsigned int m_pad50[309];
    CCreatureSpeedStats* m_pSpeedStats;

    inline const SVector3& GetPosition() const { return m_vPosition; }
    int HasCombatStateFlag(int nFlagId);
    void SetCombatStateFlag(int nFlagId, int bEnable, int nDuration, unsigned int nFlags);
};

struct CMovementController {
    unsigned int m_pad00;
    CCreatureObject* m_pOwner;
    unsigned int m_pad08[2];
    int m_bCanSprint;
    unsigned int m_pad14[40];
    SVector3 m_vGoalPos;
    int m_bWalkModeLocked;
    unsigned int m_padC4[12];
    int m_nSpeedOverrideMode;

    float ComputeMoveSpeed();
};

float CMovementController::ComputeMoveSpeed() {
    if (m_nSpeedOverrideMode != -1) {
        switch (m_nSpeedOverrideMode) {
        case 0:
            return m_pOwner->m_pSpeedStats->m_fSpeedMode0;
        case 1:
            return m_pOwner->m_pSpeedStats->m_fSpeedMode1;
        case 2:
            return m_pOwner->m_pSpeedStats->m_fSpeedMode2;
        default:
            return m_pOwner->m_pSpeedStats->m_fRunSpeed;
        }
    }
    const SVector3& vPos = m_pOwner->GetPosition();
    SVector3 vDelta(m_vGoalPos.x - vPos.x, m_vGoalPos.y - vPos.y, 0.0f);
    float fDist = ComputeVectorLength2D(&vDelta);
    if ((fDist > 5.0f || m_pOwner->HasCombatStateFlag(0x2d) != 0) &&
        fDist > 0.5f &&
        m_bWalkModeLocked == 0 &&
        m_bCanSprint != 0 &&
        m_pOwner->m_pSpeedStats->m_bForceWalkFlag == 0 &&
        m_pOwner->GetEncumbranceScale() < 1.0f) {
        float fRunSpeed = m_pOwner->m_pSpeedStats->m_fRunSpeed;
        m_pOwner->SetCombatStateFlag(0x2d, 1, -1, 0x40000000);
        return fRunSpeed;
    }
    CAppearanceArray* pAppearances = &g_pAppManager->m_pClientExoApp->m_pRules->m_aAppearances;
    SAppearanceEntry* pEntry = pAppearances->GetEntry(m_pOwner->GetAppearanceId());
    float fWalkSpeed = pEntry->m_fBaseWalkSpeed;
    m_pOwner->SetCombatStateFlag(0x2d, 0, -1, 0x40000000);
    return fWalkSpeed;
}

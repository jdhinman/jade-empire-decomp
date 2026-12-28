// Function: je_render_0060c870
// Address:  0x0060c870 (866 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T22:43:48.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060c870
/*
 * Notes:
 * Fires the key events of one animation controller for a time step and then reports the leftover time to the node. It does nothing when the instance has no node. Start time is clamped to at least 0 and end time to at most the global animation length. The key times are floats in the array at +0x54 of the animation data; this controller owns GetNumKeys() of them (+0x06) from index GetKeyOffset() (+0x08). Two scans count the keys before the start and before the end time. If bit 0 of a global flag word is set, it stops there. When start < end, each key in between is sent to EmitKeyEvent with the time since the previous key, or since the start time for the first. Otherwise the step wrapped around the end of the animation: keys from the start index to the last are sent, then keys from 0 to the end index, the first of these with the wrapped remainder added. Quirk to keep: in the wrapped case the first key time is read at index i without adding the key offset, unlike every other read, so it is only right when the offset is 0. Finally the node gets virtual call +0x230 with controller type 9 and a value holding a global step minus the total time sent, plus a flag that is set when the low four bits at +0x0c equal 2. Names of helpers, globals and most fields are inferred.
 */

struct CControllerValue {
    float m_fVal0;          // +0x00
    int m_nVal1;            // +0x04
    int m_nVal2;            // +0x08
    unsigned char m_bFlag;  // +0x0c
};

class CAnimNode {
public:
    virtual void VFunc000() {} virtual void VFunc001() {} virtual void VFunc002() {} virtual void VFunc003() {}
    virtual void VFunc004() {} virtual void VFunc005() {} virtual void VFunc006() {} virtual void VFunc007() {}
    virtual void VFunc008() {} virtual void VFunc009() {} virtual void VFunc010() {} virtual void VFunc011() {}
    virtual void VFunc012() {} virtual void VFunc013() {} virtual void VFunc014() {} virtual void VFunc015() {}
    virtual void VFunc016() {} virtual void VFunc017() {} virtual void VFunc018() {} virtual void VFunc019() {}
    virtual void VFunc020() {} virtual void VFunc021() {} virtual void VFunc022() {} virtual void VFunc023() {}
    virtual void VFunc024() {} virtual void VFunc025() {} virtual void VFunc026() {} virtual void VFunc027() {}
    virtual void VFunc028() {} virtual void VFunc029() {} virtual void VFunc030() {} virtual void VFunc031() {}
    virtual void VFunc032() {} virtual void VFunc033() {} virtual void VFunc034() {} virtual void VFunc035() {}
    virtual void VFunc036() {} virtual void VFunc037() {} virtual void VFunc038() {} virtual void VFunc039() {}
    virtual void VFunc040() {} virtual void VFunc041() {} virtual void VFunc042() {} virtual void VFunc043() {}
    virtual void VFunc044() {} virtual void VFunc045() {} virtual void VFunc046() {} virtual void VFunc047() {}
    virtual void VFunc048() {} virtual void VFunc049() {} virtual void VFunc050() {} virtual void VFunc051() {}
    virtual void VFunc052() {} virtual void VFunc053() {} virtual void VFunc054() {} virtual void VFunc055() {}
    virtual void VFunc056() {} virtual void VFunc057() {} virtual void VFunc058() {} virtual void VFunc059() {}
    virtual void VFunc060() {} virtual void VFunc061() {} virtual void VFunc062() {} virtual void VFunc063() {}
    virtual void VFunc064() {} virtual void VFunc065() {} virtual void VFunc066() {} virtual void VFunc067() {}
    virtual void VFunc068() {} virtual void VFunc069() {} virtual void VFunc070() {} virtual void VFunc071() {}
    virtual void VFunc072() {} virtual void VFunc073() {} virtual void VFunc074() {} virtual void VFunc075() {}
    virtual void VFunc076() {} virtual void VFunc077() {} virtual void VFunc078() {} virtual void VFunc079() {}
    virtual void VFunc080() {} virtual void VFunc081() {} virtual void VFunc082() {} virtual void VFunc083() {}
    virtual void VFunc084() {} virtual void VFunc085() {} virtual void VFunc086() {} virtual void VFunc087() {}
    virtual void VFunc088() {} virtual void VFunc089() {} virtual void VFunc090() {} virtual void VFunc091() {}
    virtual void VFunc092() {} virtual void VFunc093() {} virtual void VFunc094() {} virtual void VFunc095() {}
    virtual void VFunc096() {} virtual void VFunc097() {} virtual void VFunc098() {} virtual void VFunc099() {}
    virtual void VFunc100() {} virtual void VFunc101() {} virtual void VFunc102() {} virtual void VFunc103() {}
    virtual void VFunc104() {} virtual void VFunc105() {} virtual void VFunc106() {} virtual void VFunc107() {}
    virtual void VFunc108() {} virtual void VFunc109() {} virtual void VFunc110() {} virtual void VFunc111() {}
    virtual void VFunc112() {} virtual void VFunc113() {} virtual void VFunc114() {} virtual void VFunc115() {}
    virtual void VFunc116() {} virtual void VFunc117() {} virtual void VFunc118() {} virtual void VFunc119() {}
    virtual void VFunc120() {} virtual void VFunc121() {} virtual void VFunc122() {} virtual void VFunc123() {}
    virtual void VFunc124() {} virtual void VFunc125() {} virtual void VFunc126() {} virtual void VFunc127() {}
    virtual void VFunc128() {} virtual void VFunc129() {} virtual void VFunc130() {} virtual void VFunc131() {}
    virtual void VFunc132() {} virtual void VFunc133() {} virtual void VFunc134() {} virtual void VFunc135() {}
    virtual void VFunc136() {} virtual void VFunc137() {} virtual void VFunc138() {} virtual void VFunc139() {}
    virtual void ApplyControllerValue(int nCtrlType, CControllerValue* pVal); // +0x230 (slot 140)
};

class CAnimInstance {
public:
    int m_pad00[14];
    CAnimNode* m_pNode; // +0x38

    CAnimNode* GetNode() const { return m_pNode; }
};

class CAnimData {
public:
    int m_pad00[21];
    float* m_pKeyTimes; // +0x54

    float GetKeyTime(int n) const { return m_pKeyTimes[n]; }
};

extern float g_fAnimLength;
extern unsigned int g_nAnimFlags;
extern float g_fMaxStep;

class CAnimController {
public:
    int m_pad00;
    unsigned short m_wPad04;
    unsigned short m_wNumKeys;   // +0x06
    unsigned short m_wKeyOffset; // +0x08
    unsigned short m_wPad0a;
    unsigned char m_nFlags;      // +0x0c

    int GetNumKeys() const { return m_wNumKeys; }
    int GetKeyOffset() const { return m_wKeyOffset; }
    int GetType() const { return m_nFlags & 0xf; }

    void EmitKeyEvent(CAnimInstance* pInst, CAnimData* pData, int nKeyIdx, float fDelta);
    void UpdateKeyEvents(CAnimInstance* pInst, CAnimData* pData, float fStartTime, float fEndTime);
};

void CAnimController::UpdateKeyEvents(CAnimInstance* pInst, CAnimData* pData, float fStartTime, float fEndTime) {
    if (!pInst->GetNode()) {
        return;
    }

    int nKeyStart = GetKeyOffset();
    if (fStartTime < 0.0f) {
        fStartTime = 0.0f;
    }
    if (fEndTime > g_fAnimLength) {
        fEndTime = g_fAnimLength;
    }

    int nStartIdx = 0;
    CControllerValue val;
    val.m_nVal1 = 0;
    val.m_nVal2 = 0;
    val.m_bFlag = 1;
    float fTotalTime = 0.0f;
    int nEndIdx = 0;

    while (nStartIdx < GetNumKeys() && fStartTime > pData->GetKeyTime(nKeyStart + nStartIdx)) {
        nStartIdx++;
    }
    while (nEndIdx < GetNumKeys() && fEndTime > pData->GetKeyTime(nKeyStart + nEndIdx)) {
        nEndIdx++;
    }

    if (g_nAnimFlags & 1) {
        return;
    }

    if (fStartTime < fEndTime) {
        for (int i = nStartIdx; i < nEndIdx; ++i) {
            if (i == nStartIdx) {
                fEndTime = pData->GetKeyTime(nKeyStart + i) - fStartTime;
            } else {
                fEndTime = pData->GetKeyTime(nKeyStart + i) - pData->GetKeyTime(nKeyStart + i - 1);
            }
            EmitKeyEvent(pInst, pData, i, fEndTime);
            fTotalTime += fEndTime;
        }
    } else {
        float fWrapDelta;
        if (nStartIdx == GetNumKeys()) {
            fWrapDelta = g_fAnimLength - fStartTime;
        } else {
            fWrapDelta = g_fAnimLength - pData->GetKeyTime(nKeyStart + GetNumKeys() - 1);
        }
        for (int i = nStartIdx; i < GetNumKeys(); ++i) {
            if (i == nStartIdx && i < GetNumKeys()) {
                fEndTime = pData->GetKeyTime(i) - fStartTime;
            } else {
                fEndTime = pData->GetKeyTime(i + nKeyStart) - pData->GetKeyTime(i + nKeyStart - 1);
            }
            EmitKeyEvent(pInst, pData, i, fEndTime);
            fTotalTime += fEndTime;
        }
        for (int i = 0; i < nEndIdx; ++i) {
            if (i == 0) {
                fEndTime = fWrapDelta + pData->GetKeyTime(nKeyStart);
            } else {
                fEndTime = pData->GetKeyTime(i + nKeyStart) - pData->GetKeyTime(i + nKeyStart - 1);
            }
            EmitKeyEvent(pInst, pData, i, fEndTime);
            fTotalTime += fEndTime;
        }
    }

    val.m_fVal0 = g_fMaxStep - fTotalTime;
    val.m_nVal2 = 0;
    val.m_nVal1 = 0;
    val.m_bFlag = GetType() == 2;
    pInst->GetNode()->ApplyControllerValue(9, &val);
}

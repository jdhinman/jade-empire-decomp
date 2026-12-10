// Function: je_crt_00502760
// Address:  0x00502760 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:43:47.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502760
/*
 * Notes:
 * CVisualEffectGroup::IsPhaseComplete (Engine_Runtime_CRT.cpp, 0x00502760, 296 bytes) checks whether every playing visual-effect instance in the group has completed the animation corresponding to the group's current lifecycle phase.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CVisualEffectGroup* instance:
 *   - +0x00: m_aInstances (CEffectInstanceArray / CExoArrayList<SEffectInstance*>) holding m_nCount (+0x00), m_nAlloc (+0x04), and m_ppElements (+0x08), with bounds assertion at exobase.h line 0x72B.
 *   - +0x14: m_nPhase (int32_t) current effect phase: cases 2 and 3 query "impact", case 4 queries "duration", case 5 queries m_sCustomAnim.CStr().
 *   - +0x44: m_sCustomAnim (CAuroraString) custom phase animation name.
 * - CVisualNode virtuals: GetAnimEventTime(const char*, float*, float*) at vtable +0x24; IsPlaying() at vtable +0x180.
 * 
 * Algorithm & Side Effects:
 * Initializes bComplete = 1, bFoundAnim = 0, fCurTime = 0.0f, fEndTime = 0.0f. Iterates i = 0..m_aInstances.m_nCount - 1: fetches SEffectInstance* pInst = m_aInstances[i], breaks out early if !pInst->m_pNode->IsPlaying(), dispatches via 4-entry jump table on m_nPhase to query the phase animation's current and end times into fCurTime/fEndTime (saving return status in bFoundAnim), and updates bComplete = (bComplete && (fCurTime >= fEndTime || !bFoundAnim)) ? 1 : 0. Returns bComplete.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) emits a dense 4-entry jump table at 0x00502878 (cases 2..5 with cases 2 and 3 sharing the "impact" block) and x87 fcomp + fnstsw ax + test ah, 0x01 for fCurTime >= fEndTime, matching all 96 instructions on the first compile.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CAuroraString {
public:
    uint8_t m_pad00[0x08];
    const char* CStr();
};

class CVisualNode {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {}
    virtual int32_t GetAnimEventTime(const char* szName, float* pOutCurTime, float* pOutEndTime) { return 0; }
    virtual void V0A() {} virtual void V0B() {} virtual void V0C() {} virtual void V0D() {}
    virtual void V0E() {} virtual void V0F() {} virtual void V10() {} virtual void V11() {}
    virtual void V12() {} virtual void V13() {} virtual void V14() {} virtual void V15() {}
    virtual void V16() {} virtual void V17() {} virtual void V18() {} virtual void V19() {}
    virtual void V1A() {} virtual void V1B() {} virtual void V1C() {} virtual void V1D() {}
    virtual void V1E() {} virtual void V1F() {} virtual void V20() {} virtual void V21() {}
    virtual void V22() {} virtual void V23() {} virtual void V24() {} virtual void V25() {}
    virtual void V26() {} virtual void V27() {} virtual void V28() {} virtual void V29() {}
    virtual void V2A() {} virtual void V2B() {} virtual void V2C() {} virtual void V2D() {}
    virtual void V2E() {} virtual void V2F() {} virtual void V30() {} virtual void V31() {}
    virtual void V32() {} virtual void V33() {} virtual void V34() {} virtual void V35() {}
    virtual void V36() {} virtual void V37() {} virtual void V38() {} virtual void V39() {}
    virtual void V3A() {} virtual void V3B() {} virtual void V3C() {} virtual void V3D() {}
    virtual void V3E() {} virtual void V3F() {} virtual void V40() {} virtual void V41() {}
    virtual void V42() {} virtual void V43() {} virtual void V44() {} virtual void V45() {}
    virtual void V46() {} virtual void V47() {} virtual void V48() {} virtual void V49() {}
    virtual void V4A() {} virtual void V4B() {} virtual void V4C() {} virtual void V4D() {}
    virtual void V4E() {} virtual void V4F() {} virtual void V50() {} virtual void V51() {}
    virtual void V52() {} virtual void V53() {} virtual void V54() {} virtual void V55() {}
    virtual void V56() {} virtual void V57() {} virtual void V58() {} virtual void V59() {}
    virtual void V5A() {} virtual void V5B() {} virtual void V5C() {} virtual void V5D() {}
    virtual void V5E() {} virtual void V5F() {}
    virtual int32_t IsPlaying() { return 0; }
};

struct SEffectInstance {
    CVisualNode* m_pNode;
};

class CEffectInstanceArray {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    SEffectInstance** m_ppElements;

    SEffectInstance*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_ppElements[nIndex];
    }
};

class CVisualEffectGroup {
public:
    CEffectInstanceArray m_aInstances;
    uint8_t m_pad0C[0x08];
    int32_t m_nPhase;
    uint8_t m_pad18[0x2C];
    CAuroraString m_sCustomAnim;

    int32_t IsPhaseComplete();
};

int32_t CVisualEffectGroup::IsPhaseComplete() {
    float fCurTime = 0.0f;
    float fEndTime = 0.0f;
    int32_t bComplete = 1;
    int32_t bFoundAnim = 0;

    for (int32_t i = 0; i < m_aInstances.m_nCount; ++i) {
        SEffectInstance* pInst = m_aInstances[i];
        if (!pInst->m_pNode->IsPlaying()) {
            break;
        }

        switch (m_nPhase) {
            case 2:
            case 3:
                bFoundAnim = pInst->m_pNode->GetAnimEventTime("impact", &fCurTime, &fEndTime);
                break;
            case 4:
                bFoundAnim = pInst->m_pNode->GetAnimEventTime("duration", &fCurTime, &fEndTime);
                break;
            case 5:
                bFoundAnim = pInst->m_pNode->GetAnimEventTime(m_sCustomAnim.CStr(), &fCurTime, &fEndTime);
                break;
        }

        if (bComplete && (fCurTime >= fEndTime || !bFoundAnim)) {
            bComplete = 1;
        } else {
            bComplete = 0;
        }
    }

    return bComplete;
}

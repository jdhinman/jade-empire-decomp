// Function: je_crt_004be3d0
// Address:  0x004be3d0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:41:40.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004be3d0
/*
 * Notes:
 * CSWSCreature::ResetToIdleAnimation (VA 0x004be3d0, Engine_Runtime_CRT.cpp) transitions a creature back to its idle animation state when not blocked by status flags, handling both combat idle resets and non-combat animation layer cleanup.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSWSCreature instance; +0x004 uint32_t m_nFlags, +0x358 CCombatController* m_pCombatController, +0x528 CAnimController m_animController, +0x588 int32_t m_nCombatState, +0x678 CCreatureFlagSet m_flagSet, +0x7D4 int32_t m_bAllowIdleReset, vtable +0xCC GetModel().
 * - bCheckActiveLayer ([esp+4]): int32_t flag enabling inspection of the active animation channel (channel 0xFF) before resetting to idle.
 * - CAnimChannel vtable: +0x18 SetBlendLayer(0, 1.0f, 0x1000, 0, -1.0f, 0), +0x34 GetActiveAnimCount(), +0x38 GetAnimInfo(0, ...).
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if m_flagSet.HasFlag(9) or m_flagSet.HasFlag(8) (0x0058b910) is set.
 * 2. If m_nCombatState is non-zero, delegates to m_pCombatController->ResetIdleAnimation(-1.0f) (0x00440730) and returns.
 * 3. Otherwise initializes nPlayFlags = 0. If bCheckActiveLayer is non-zero, queries channel 0xFF via GetModel()->GetAnimChannel(0xFF) (vtable +0x0C); when GetActiveAnimCount() > 0, fetches slot 0 info via GetAnimInfo and, if bit 0 of nAnimFlags is set, sets nPlayFlags = 0x20 and clears the blend layer via SetBlendLayer.
 * 4. If m_bAllowIdleReset is non-zero, clears bit 0x10 of m_nFlags and invokes m_animController.PlayAnimation(8, 1.0f, nPlayFlags, 0, 0) (0x00405be0).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) reuses the dead bCheckActiveLayer parameter slot [esp+0x20] for the local nAnimFlags out-parameter while allocating the four remaining GetAnimInfo outputs in the 16-byte stack frame (sub esp, 0x10), matching 82/82 instructions on the first compile.
 */

#include "je_common.h"

class CAnimChannel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void SetBlendLayer(int32_t nAnimId, float fSpeed, uint32_t nFlags, int32_t nArg4, float fFadeTime, int32_t nArg6);
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual int32_t GetActiveAnimCount();
    virtual void GetAnimInfo(int32_t nIndex, uint32_t* pOutA, float* pOutB, float* pOutC, uint32_t* pOutFlags, uint32_t* pOutE);
};

class CCreatureModel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CAnimChannel* GetAnimChannel(int32_t nChannelId);
};

class CCombatController {
public:
    void ResetIdleAnimation(float fBlendTime);
};

class CAnimController {
public:
    void PlayAnimation(int32_t nAnimId, float fSpeed, uint32_t nFlags, int32_t nArg4, int32_t nArg5);
};

class CCreatureFlagSet {
public:
    int32_t HasFlag(int32_t nFlagId);
};

class CSWSCreature {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual CCreatureModel* GetModel();

    uint32_t m_nFlags;
    uint8_t m_pad08[0x350];
    CCombatController* m_pCombatController;
    uint8_t m_pad35C[0x1CC];
    CAnimController m_animController;
    uint8_t m_pad529[0x5F];
    int32_t m_nCombatState;
    uint8_t m_pad58C[0xEC];
    CCreatureFlagSet m_flagSet;
    uint8_t m_pad679[0x15B];
    int32_t m_bAllowIdleReset;

    void ResetToIdleAnimation(int32_t bCheckActiveLayer);
};

void CSWSCreature::ResetToIdleAnimation(int32_t bCheckActiveLayer) {
    if (m_flagSet.HasFlag(9) || m_flagSet.HasFlag(8)) {
        return;
    }

    if (m_nCombatState != 0) {
        m_pCombatController->ResetIdleAnimation(-1.0f);
        return;
    }

    uint32_t nPlayFlags = 0;
    if (bCheckActiveLayer) {
        CAnimChannel* pChannel = GetModel()->GetAnimChannel(0xFF);
        if (pChannel->GetActiveAnimCount() > 0) {
            uint32_t nOutA;
            float fOutB;
            float fOutC;
            uint32_t nAnimFlags;
            uint32_t nOutE;
            pChannel->GetAnimInfo(0, &nOutA, &fOutB, &fOutC, &nAnimFlags, &nOutE);
            if (nAnimFlags & 1) {
                nPlayFlags = 0x20;
                pChannel->SetBlendLayer(0, 1.0f, 0x1000, 0, -1.0f, 0);
            }
        }
    }

    if (m_bAllowIdleReset) {
        m_nFlags &= ~0x10;
        m_animController.PlayAnimation(8, 1.0f, nPlayFlags, 0, 0);
    }
}

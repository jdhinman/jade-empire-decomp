// Function: je_crt_0040bbc0
// Address:  0x0040bbc0 (679 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:35:56.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040bbc0
/*
 * Notes:
 * CAppBase::DeactivateFocusMode (VA 0x0040bbc0, 679 bytes, cappbase.cpp:2846 / Engine_Runtime_CRT.cpp) exits Jade Empire's Focus (bullet-time) mode, restoring scene time scaling, creature animation/simulation time scales, audio state, GUI notifications, and focus tracking fields.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CAppBase*` containing `m_pWorld` (+0xa0), `m_pGuiManager` (+0xb4), `m_oidFocusCreature` (+0xeb88, `CObjectId`), and `m_nFocusState` (+0xec24).
 * - `bResetAudio` (`int`, stack +0x04): when non-zero, restores normal audio playback via `g_pSoundManager->SetFocusModeAudio(1, 1)`.
 * - `bUnused` (`int`, stack +0x08): unused parameter preserved by the `ret 0x8` ABI.
 * - `CCreature`: virtual table (+0x00: `IsPlayer` at +0x28, `GetAnimController` at +0xcc), `m_dTimeScale` (+0x190, `double`), `m_fFocusTimeScale` (+0x49c), `m_fTimeScale` (+0x570), and `m_fOverrideFocusRate` (+0x12ec).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `m_oidFocusCreature == g_oidInvalid`.
 * 2. Retrieves the active `CGameArea*` (logging an assertion failure at `cappbase.cpp:2846` if null), looks up `pFocusCreature` via `GetObjectById(m_oidFocusCreature)->AsCreature()`, and fetches `pPlayer`.
 * 3. Reads `fFocusScale = pFocusCreature->m_fFocusTimeScale`; if `pFocusCreature->IsPlayer()`, overrides `fFocusScale` from `pPlayer->m_fOverrideFocusRate` and resets `m_fOverrideFocusRate = -1.0f`.
 * 4. Optionally resets focus audio, captures `fAnimScale` from animation layer `0xff` (defaulting to `1.0f`), and scales scene time by `fInvScale = 1.0f / fFocusScale` (`ScaleSceneTime(fInvScale, 3, 1)`).
 * 5. Restores `fAnimScale` on animation layer `0xff` (checking layers `0xff` and `0xfe`, preserving the original `0xfe`->`0xff` check).
 * 6. Saves `pFocusCreature->m_fTimeScale`, multiplies `pPlayer` and every creature in the active area (count queried from `GetAreaObjectCount(areaIdx, 2, 1) + GetAreaObjectCount(areaIdx, 2, 0)`) by `fInvScale` into both `m_fTimeScale` and `m_dTimeScale`, then restores `pFocusCreature`'s saved time scale.
 * 7. Clears `m_oidFocusCreature = g_oidInvalid`, `m_nFocusState = g_nFocusInvalidState`, and `g_bFocusModeActive = 0`. If `pPlayer == pFocusCreature`, calls `pPlayer->SetFocusModeActive(0)` and notifies `m_pGuiManager->SendGuiEvent(0x4f)`. Calls `UpdateFocusPostDeactivate()`.
 * 
 * Compiler Codegen Notes:
 * In MSVC 7.1 `/O2`, `CCreature`'s `double m_dTimeScale` imposes 8-byte struct alignment, placing 4 bytes of padding after `vptr` (+0x00) before the first data field (+0x08). Inline `CObjectId::operator==` and `operator=` reproduce the exact address calculation `add eax, 0xeb88` and register coloring across all 191 instructions.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;

    inline bool operator==(const CObjectId& other) const {
        return m_nId == other.m_nId;
    }
    inline CObjectId& operator=(const CObjectId& other) {
        m_nId = other.m_nId;
        return *this;
    }
};

extern CObjectId g_oidInvalid;
extern uint32_t g_nAreaIdMask;
extern uint32_t g_nAreaIdShift;
extern uint32_t g_nFocusInvalidState;
extern uint8_t g_bFocusModeActive;

struct CDebugLogger {
    void AssertFail(int nLine, const char* pszFile, const char* pszMessage);
};

struct CErrorSystem {
    uint8_t m_pad00[0x8];
    CDebugLogger* m_pLogger;
};

extern CErrorSystem* g_pErrorSystem;

struct CSoundManager {
    void SetFocusModeAudio(int bEnable, int bFade);
};

extern CSoundManager* g_pSoundManager;

struct CAnimLayer {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual void VPad31() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual void VPad36() = 0;
    virtual void VPad37() = 0;
    virtual void VPad38() = 0;
    virtual void VPad39() = 0;
    virtual void VPad40() = 0;
    virtual void VPad41() = 0;
    virtual void VPad42() = 0;
    virtual void VPad43() = 0;
    virtual void VPad44() = 0;
    virtual void VPad45() = 0;
    virtual void VPad46() = 0;
    virtual void VPad47() = 0;
    virtual void VPad48() = 0;
    virtual void VPad49() = 0;
    virtual void VPad50() = 0;
    virtual void VPad51() = 0;
    virtual void VPad52() = 0;
    virtual void VPad53() = 0;
    virtual void VPad54() = 0;
    virtual void VPad55() = 0;
    virtual void VPad56() = 0;
    virtual void VPad57() = 0;
    virtual void VPad58() = 0;
    virtual void VPad59() = 0;
    virtual void VPad60() = 0;
    virtual void VPad61() = 0;
    virtual void VPad62() = 0;
    virtual void VPad63() = 0;
    virtual void VPad64() = 0;
    virtual void VPad65() = 0;
    virtual void VPad66() = 0;
    virtual void VPad67() = 0;
    virtual void VPad68() = 0;
    virtual void VPad69() = 0;
    virtual void VPad70() = 0;
    virtual void VPad71() = 0;
    virtual void VPad72() = 0;
    virtual void VPad73() = 0;
    virtual void VPad74() = 0;
    virtual void VPad75() = 0;
    virtual void VPad76() = 0;
    virtual void VPad77() = 0;
    virtual void VPad78() = 0;
    virtual void VPad79() = 0;
    virtual void VPad80() = 0;
    virtual void VPad81() = 0;
    virtual void VPad82() = 0;
    virtual void VPad83() = 0;
    virtual void VPad84() = 0;
    virtual void VPad85() = 0;
    virtual void VPad86() = 0;
    virtual void VPad87() = 0;
    virtual void VPad88() = 0;
    virtual void VPad89() = 0;
    virtual void VPad90() = 0;
    virtual void VPad91() = 0;
    virtual void VPad92() = 0;
    virtual void VPad93() = 0;
    virtual void VPad94() = 0;
    virtual void VPad95() = 0;
    virtual void VPad96() = 0;
    virtual void VPad97() = 0;
    virtual void VPad98() = 0;
    virtual void VPad99() = 0;
    virtual void VPad100() = 0;
    virtual void VPad101() = 0;
    virtual void VPad102() = 0;
    virtual void VPad103() = 0;
    virtual void VPad104() = 0;
    virtual void VPad105() = 0;
    virtual void VPad106() = 0;
    virtual void VPad107() = 0;
    virtual void VPad108() = 0;
    virtual void VPad109() = 0;
    virtual void VPad110() = 0;
    virtual void VPad111() = 0;
    virtual void VPad112() = 0;
    virtual void VPad113() = 0;
    virtual void VPad114() = 0;
    virtual void VPad115() = 0;
    virtual void VPad116() = 0;
    virtual void VPad117() = 0;
    virtual void SetTimeScale(float fScale, int bFlag) = 0;
    virtual float GetTimeScale() = 0;
};

struct CAnimController {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual CAnimLayer* GetLayer(int nLayer) = 0;
};

struct CSceneTimeController {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad10() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual void VPad31() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual void VPad36() = 0;
    virtual void VPad37() = 0;
    virtual void VPad38() = 0;
    virtual void VPad39() = 0;
    virtual void VPad40() = 0;
    virtual void VPad41() = 0;
    virtual void VPad42() = 0;
    virtual void VPad43() = 0;
    virtual void VPad44() = 0;
    virtual void VPad45() = 0;
    virtual void VPad46() = 0;
    virtual void VPad47() = 0;
    virtual void VPad48() = 0;
    virtual void VPad49() = 0;
    virtual void VPad50() = 0;
    virtual void VPad51() = 0;
    virtual void VPad52() = 0;
    virtual void VPad53() = 0;
    virtual void VPad54() = 0;
    virtual void VPad55() = 0;
    virtual void VPad56() = 0;
    virtual void VPad57() = 0;
    virtual void VPad58() = 0;
    virtual void VPad59() = 0;
    virtual void ScaleSceneTime(float fScale, int nMode, int bApply) = 0;
};

struct CGameArea {
    uint8_t m_pad00[0x1c8];
    CSceneTimeController* m_pTimeController;
};

struct CCreature;

struct CGameObject {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual CCreature* AsCreature() = 0;
};

struct CCreature {
    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void VPad07() = 0;
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual int IsPlayer() = 0;
    virtual void VPad11() = 0;
    virtual void VPad12() = 0;
    virtual void VPad13() = 0;
    virtual void VPad14() = 0;
    virtual void VPad15() = 0;
    virtual void VPad16() = 0;
    virtual void VPad17() = 0;
    virtual void VPad18() = 0;
    virtual void VPad19() = 0;
    virtual void VPad20() = 0;
    virtual void VPad21() = 0;
    virtual void VPad22() = 0;
    virtual void VPad23() = 0;
    virtual void VPad24() = 0;
    virtual void VPad25() = 0;
    virtual void VPad26() = 0;
    virtual void VPad27() = 0;
    virtual void VPad28() = 0;
    virtual void VPad29() = 0;
    virtual void VPad30() = 0;
    virtual void VPad31() = 0;
    virtual void VPad32() = 0;
    virtual void VPad33() = 0;
    virtual void VPad34() = 0;
    virtual void VPad35() = 0;
    virtual void VPad36() = 0;
    virtual void VPad37() = 0;
    virtual void VPad38() = 0;
    virtual void VPad39() = 0;
    virtual void VPad40() = 0;
    virtual void VPad41() = 0;
    virtual void VPad42() = 0;
    virtual void VPad43() = 0;
    virtual void VPad44() = 0;
    virtual void VPad45() = 0;
    virtual void VPad46() = 0;
    virtual void VPad47() = 0;
    virtual void VPad48() = 0;
    virtual void VPad49() = 0;
    virtual void VPad50() = 0;
    virtual CAnimController* GetAnimController() = 0;

    uint8_t m_pad08[0x188];
    double m_dTimeScale;
    uint8_t m_pad198[0x304];
    float m_fFocusTimeScale;
    uint8_t m_pad4a0[0xd0];
    float m_fTimeScale;
    uint8_t m_pad574[0xd78];
    float m_fOverrideFocusRate;

    void SetFocusModeActive(int bActive);
};

struct CGameWorld {
    uint8_t m_pad00[0x11c];
    uint32_t m_oidActiveArea;

    CGameArea* GetActiveArea();
    CGameObject* GetObjectById(const CObjectId& oid);
    CCreature* GetPlayerCreature();
    int GetAreaObjectCount(uint32_t nAreaIdx, int nType, int bFlag);
    CCreature* GetAreaCreature(int nIndex);
};

struct CGuiManager {
    void SendGuiEvent(int nEventId);
};

class CAppBase {
public:
    uint8_t m_pad00[0xa0];
    CGameWorld* m_pWorld;
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    uint8_t m_padB8[0xead0];
    CObjectId m_oidFocusCreature;
    uint8_t m_padEb8c[0x98];
    uint32_t m_nFocusState;

    void UpdateFocusPostDeactivate();
    void DeactivateFocusMode(int bResetAudio, int bUnused);
};

extern CAppBase* g_pApp;

void CAppBase::DeactivateFocusMode(int bResetAudio, int bUnused) {
    if (m_oidFocusCreature == g_oidInvalid) {
        return;
    }

    CGameArea* pArea = g_pApp->m_pWorld->GetActiveArea();
    if (!pArea) {
        g_pErrorSystem->m_pLogger->AssertFail(0xb1e, ".\\cappbase.cpp", "No active area when deactivating focus mode.");
    }

    CCreature* pFocusCreature = g_pApp->m_pWorld->GetObjectById(m_oidFocusCreature)->AsCreature();
    CCreature* pPlayer = g_pApp->m_pWorld->GetPlayerCreature();

    float fFocusScale = pFocusCreature->m_fFocusTimeScale;
    if (pFocusCreature->IsPlayer()) {
        fFocusScale = pPlayer->m_fOverrideFocusRate;
        pPlayer->m_fOverrideFocusRate = -1.0f;
    }

    if (bResetAudio) {
        g_pSoundManager->SetFocusModeAudio(1, 1);
    }

    float fAnimScale = 1.0f;
    if (pFocusCreature->GetAnimController()->GetLayer(0xff)) {
        fAnimScale = pFocusCreature->GetAnimController()->GetLayer(0xff)->GetTimeScale();
    }

    float fInvScale = 1.0f / fFocusScale;
    pArea->m_pTimeController->ScaleSceneTime(fInvScale, 3, 1);

    if (pFocusCreature->GetAnimController()->GetLayer(0xff)) {
        pFocusCreature->GetAnimController()->GetLayer(0xff)->SetTimeScale(fAnimScale, 1);
    }

    if (pFocusCreature->GetAnimController()->GetLayer(0xfe)) {
        pFocusCreature->GetAnimController()->GetLayer(0xff)->SetTimeScale(fAnimScale, 1);
    }

    float fSavedFocusScale = pFocusCreature->m_fTimeScale;
    pPlayer->m_fTimeScale *= fInvScale;
    pPlayer->m_dTimeScale = pPlayer->m_fTimeScale;

    CGameWorld* pWorld = g_pApp->m_pWorld;
    uint32_t nAreaIdx = (pWorld->m_oidActiveArea & g_nAreaIdMask) >> g_nAreaIdShift;
    int nCount = pWorld->GetAreaObjectCount(nAreaIdx, 2, 1) + pWorld->GetAreaObjectCount(nAreaIdx, 2, 0);

    for (int i = 0; i < nCount; ++i) {
        CCreature* pCreature = m_pWorld->GetAreaCreature(i);
        pCreature->m_fTimeScale *= fInvScale;
        pCreature->m_dTimeScale = pCreature->m_fTimeScale;
    }

    pFocusCreature->m_dTimeScale = fSavedFocusScale;
    pFocusCreature->m_fTimeScale = fSavedFocusScale;

    m_oidFocusCreature = g_oidInvalid;
    m_nFocusState = g_nFocusInvalidState;
    g_bFocusModeActive = 0;

    if (pPlayer == pFocusCreature) {
        pPlayer->SetFocusModeActive(0);
        m_pGuiManager->SendGuiEvent(0x4f);
    }

    UpdateFocusPostDeactivate();
}

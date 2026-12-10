// Function: je_crt_004cb0f0
// Address:  0x004cb0f0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:10:42.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cb0f0
/*
 * Notes:
 * OnCreatureAnimEvent is a __cdecl animation event callback that detects completion of the "donediebck2" death-back animation and triggers the creature's death finalization and overlay animation.
 * 
 * Parameters: void* pUnused (callback sender/context, unused), const char* szEvent (animation event name string), CCreature* pCreature (creature receiving the animation event).
 * 
 * Key fields: CCreature::m_nDeathOverlayId (+0x740), virtual GetAnimController() (+0xCC), CAnimController::GetOverlayChannel(int) (+0x0C), and CAnimOverlayChannel::PlayOverlay(int) (+0x68).
 * 
 * Algorithm: Tests whether szEvent begins with "done" via ComparePrefix(szEvent, "done", 4) == 0 and whether szEvent + 4 equals "diebck2" via strcmp. If both match, invokes pCreature->FinishDeathAnim() and then calls pCreature->GetAnimController()->GetOverlayChannel(255)->PlayOverlay(pCreature->m_nDeathOverlayId).
 * 
 * Compiler codegen details: Under /O2 /Oi, MSVC 7.1 expands strcmp(szEvent + 4, "diebck2") inline as an 8-byte repz cmpsb loop against the string literal (shrink-wrapping push/pop edi around it) while leaving ComparePrefix as a __cdecl call.
 */

#include <string.h>

extern "C" int ComparePrefix(const char* pA, const char* pB, unsigned int nLen);

class CAnimOverlayChannel {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64();
    virtual void PlayOverlay(int nOverlayId);
};

class CAnimController {
public:
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual CAnimOverlayChannel* GetOverlayChannel(int nChannelId);
};

class CCreature {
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
    virtual CAnimController* GetAnimController();

    int m_nPad4[463];
    int m_nDeathOverlayId;

    void FinishDeathAnim();
};

void OnCreatureAnimEvent(void* pUnused, const char* szEvent, CCreature* pCreature) {
    if (ComparePrefix(szEvent, "done", 4) == 0 && strcmp(szEvent + 4, "diebck2") == 0) {
        pCreature->FinishDeathAnim();
        pCreature->GetAnimController()->GetOverlayChannel(255)->PlayOverlay(pCreature->m_nDeathOverlayId);
    }
}

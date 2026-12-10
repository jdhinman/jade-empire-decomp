// Function: je_game_004b7570
// Address:  0x004b7570 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:21:23.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7570
/*
 * Notes:
 * CServerCreature::MultiplyTimeScale (gameplay / Focus mode & creature animation-speed scaling subsystem) multiplies a creature's time-scale factor by fMultiplier, updates both its float and double time-scale members, and propagates the normalized rate to its primary (0xFF) and secondary (0xFE) visual parts.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CServerCreature instance.
 *   - virtual +0xCC: GetVisualController() returning CVisualController* (with virtual +0x0C GetPartBySlot(int32_t)).
 *   - +0x190: double m_dTimeScale (8-byte aligned).
 *   - +0x570: float m_fTimeScale.
 * - CVisualPart: virtual +0x1D0 SetTimeScale(float), virtual +0x1DC GetBaseTimeScale().
 * - fMultiplier ([esp+0x8] after push ecx): scalar multiplier (callee cleans 4 bytes via ret 0x4).
 * 
 * Algorithm & Side Effects:
 * 1. Computes fNewScale = m_fTimeScale * fMultiplier and writes it to both m_fTimeScale (+0x570) and m_dTimeScale (+0x190).
 * 2. If GetVisualController() is non-null, fetches part slots 0xFF (pPrimary) and 0xFE (pSecondary).
 * 3. Determines fBaseScale: uses pPrimary->GetBaseTimeScale() if pPrimary exists, else pSecondary->GetBaseTimeScale() if pSecondary exists, else defaults to 1.0f.
 * 4. Computes fAppliedScale = (fBaseScale > 0.0f) ? (fNewScale / fBaseScale) : fNewScale, and invokes SetTimeScale(fAppliedScale) on whichever of pPrimary and pSecondary are non-null.
 * 
 * Compiler Codegen Notes:
 * Accounting for MSVC's 4-byte padding after the vptr when a polymorphic class contains an 8-byte-aligned double places m_dTimeScale at +0x190 and m_fTimeScale at +0x570, reproducing the exact shrink-wrapped push ebx/edi, dead parameter slot reuse [esp+0x14], and trailing fdiv block.
 */

#include "je_common.h"

class CVisualPart {
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011();
    virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035();
    virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051();
    virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075();
    virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091();
    virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void SetTimeScale(float fScale);
    virtual void V117(); virtual void V118();
    virtual float GetBaseTimeScale();
};

class CVisualController {
public:
    virtual void V00(); virtual void V01(); virtual void V02();
    virtual CVisualPart* GetPartBySlot(int32_t nSlot);
};

class CServerCreature {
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
    virtual CVisualController* GetVisualController();

    uint8_t m_pad08[0x188];
    double m_dTimeScale;
    uint8_t m_pad198[0x3D8];
    float m_fTimeScale;

    void MultiplyTimeScale(float fMultiplier);
};

void CServerCreature::MultiplyTimeScale(float fMultiplier) {
    float fNewScale = m_fTimeScale * fMultiplier;
    m_fTimeScale = fNewScale;
    m_dTimeScale = fNewScale;

    if (GetVisualController()) {
        float fBaseScale = 1.0f;
        CVisualPart* pPrimary = GetVisualController()->GetPartBySlot(0xFF);
        CVisualPart* pSecondary = GetVisualController()->GetPartBySlot(0xFE);

        if (pPrimary) {
            fBaseScale = pPrimary->GetBaseTimeScale();
        } else if (pSecondary) {
            fBaseScale = pSecondary->GetBaseTimeScale();
        }

        float fAppliedScale = (fBaseScale > 0.0f) ? (fNewScale / fBaseScale) : fNewScale;
        if (pPrimary) {
            pPrimary->SetTimeScale(fAppliedScale);
        }
        if (pSecondary) {
            pSecondary->SetTimeScale(fAppliedScale);
        }
    }
}

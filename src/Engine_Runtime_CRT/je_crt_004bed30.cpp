// Function: je_crt_004bed30
// Address:  0x004bed30 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:20:14.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bed30
/*
 * Notes:
 * CGameCreature::UpdateTargetVisibility (0x004bed30, 338 B, Engine_Runtime_CRT.cpp) determines whether a creature's primary (0xFF) and secondary (0xFE) visual parts should be visible during combat targeting and special moves, then applies that visibility state to both parts.
 * 
 * Parameters and key class layout:
 * - pPrimaryTarget (CGameCreature*): preferred combat target; if null, falls back to pFallbackTarget (callee cleans 8 bytes via ret 0x8).
 * - CGameCreature: virtual IsPlayerControlled() at vtable +0x28 (slot 10), virtual GetVisualController() at vtable +0xCC (slot 51), CCombatStatusTracker m_statusTracker at +0x678 (HasFlag at 0x0058b910), IsCombatHighlightActive (0x004b8920), IsInSpecialMove (0x0040ee80).
 * - CVisualController: virtual GetPart(int nPartId) at vtable +0x0C (slot 3).
 * - CVisualPart: virtual SetVisible(bool) at vtable +0x40 (slot 16), virtual float GetFadeTimer() at vtable +0x13C (slot 79), virtual bool IsFadeActive() at vtable +0x174 (slot 93).
 * 
 * Algorithm & side effects:
 * 1. Initializes bool bVisible = true and selects pTarget = pPrimaryTarget ? pPrimaryTarget : pFallbackTarget.
 * 2. Skips updates and returns 1 if m_statusTracker.HasFlag(9) or HasFlag(8) is active.
 * 3. If GetVisualController() and GetPart(0xFF) are non-null, and either !pMainPart->IsFadeActive() or pMainPart->GetFadeTimer() == 0.0f, sets bVisible = true when IsCombatHighlightActive() is true or when pTarget is non-null and satisfies IsPlayerControlled(), IsCombatHighlightActive(), or IsInSpecialMove(); otherwise sets bVisible = false.
 * 4. Calls GetPart(0xFF)->SetVisible(bVisible) and, if GetPart(0xFE) is non-null, GetPart(0xFE)->SetVisible(bVisible). Returns bVisible zero-extended to int.
 * 
 * Compiler codegen details:
 * - Declaring local bool bVisible = true while returning int emits movzx eax, bl in the unified epilogue and reproduces the exact push ecx slot ([esp+0x10]) passed to SetVisible(bool) on MSVC 7.1 /O2.
 */

class CVisualPart {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void SetVisible(bool bVisible); // +0x40 (slot 16)
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual void Unused66();
    virtual void Unused67();
    virtual void Unused68();
    virtual void Unused69();
    virtual void Unused70();
    virtual void Unused71();
    virtual void Unused72();
    virtual void Unused73();
    virtual void Unused74();
    virtual void Unused75();
    virtual void Unused76();
    virtual void Unused77();
    virtual void Unused78();
    virtual float GetFadeTimer(); // +0x13C (slot 79)
    virtual void Unused80();
    virtual void Unused81();
    virtual void Unused82();
    virtual void Unused83();
    virtual void Unused84();
    virtual void Unused85();
    virtual void Unused86();
    virtual void Unused87();
    virtual void Unused88();
    virtual void Unused89();
    virtual void Unused90();
    virtual void Unused91();
    virtual void Unused92();
    virtual bool IsFadeActive(); // +0x174 (slot 93)
};

class CVisualController {
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual CVisualPart* GetPart(int nPartId); // +0x0C (slot 3)
};

class CCombatStatusTracker {
public:
    int HasFlag(int nFlagId);
};

class CGameCreature {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual int IsPlayerControlled(); // +0x28 (slot 10)
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual CVisualController* GetVisualController(); // +0xCC (slot 51)

    uint32_t m_pad04[(0x678 - 0x04) / 4];
    CCombatStatusTracker m_statusTracker; // +0x678

    int IsInSpecialMove();
    int IsCombatHighlightActive();
    int UpdateTargetVisibility(CGameCreature* pPrimaryTarget, CGameCreature* pFallbackTarget);
};

int CGameCreature::UpdateTargetVisibility(CGameCreature* pPrimaryTarget, CGameCreature* pFallbackTarget)
{
    bool bVisible = true;
    CGameCreature* pTarget = pPrimaryTarget;
    if (pTarget == 0) {
        pTarget = pFallbackTarget;
    }

    if (!m_statusTracker.HasFlag(9) && !m_statusTracker.HasFlag(8)) {
        if (GetVisualController() != 0 && GetVisualController()->GetPart(0xFF) != 0) {
            CVisualPart* pMainPart = GetVisualController()->GetPart(0xFF);
            if (!pMainPart->IsFadeActive() || pMainPart->GetFadeTimer() == 0.0f) {
                if (IsCombatHighlightActive()) {
                    bVisible = true;
                } else if (pTarget == 0) {
                    bVisible = false;
                } else if (pTarget->IsPlayerControlled() || pTarget->IsCombatHighlightActive() || pTarget->IsInSpecialMove()) {
                    bVisible = true;
                } else {
                    bVisible = false;
                }
            }
        }

        GetVisualController()->GetPart(0xFF)->SetVisible(bVisible);
        if (GetVisualController()->GetPart(0xFE) != 0) {
            GetVisualController()->GetPart(0xFE)->SetVisible(bVisible);
        }
    }

    return bVisible;
}

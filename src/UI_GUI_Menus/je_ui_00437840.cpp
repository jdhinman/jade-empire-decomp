// Function: je_ui_00437840
// Address:  0x00437840 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:28:08.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437840
/*
 * Notes:
 * CAiActionEvaluator::CanExecuteAction() (__thiscall, 95 B) checks whether the owning creature satisfies any eligible action condition tier (1, 2, or 3) for condition type 0x4b, subject to an enable/disable flag.
 * 
 * Struct Layout & Parameters:
 * - CAiActionEvaluator::m_pOwner (+0x0c): CCreatureOwner* providing CheckCondition(int nType, int nTier) (0x004b8200, __thiscall, 2 stack args).
 * - CAiActionEvaluator::m_bDisabled (+0x148): integer flag; when nonzero, evaluation immediately returns 0 without querying m_pOwner.
 * - CAiActionEvaluator::m_nMinTier (+0x168): minimum starting tier (1, 2, or >= 3).
 * 
 * Algorithm:
 * 1. Initializes bResult = 0 and caches nTier = m_nMinTier. If m_bDisabled != 0, returns 0.
 * 2. Cascading tier evaluation:
 *    - If nTier == 1, calls m_pOwner->CheckCondition(0x4b, 1); if nonzero, sets bResult = 1 and returns 1, otherwise promotes nTier = 2.
 *    - If !bResult and nTier == 2, calls m_pOwner->CheckCondition(0x4b, 2); if nonzero, returns 1.
 *    - Otherwise falls back to m_pOwner->CheckCondition(0x4b, 3); returns 1 if nonzero, else 0.
 * 
 * Codegen notes: Initializing int bResult = 0 before the m_bDisabled guard and using cascading tier promotion (nTier = 2) with !bResult causes MSVC 7.1 to cache 0 in edi (xor edi, edi), jump-thread tier 1 failure directly into the tier 2 check, and emit the exact mov eax, 1 / jne / mov eax, edi tail.
 */

class CCreatureOwner {
public:
    int CheckCondition(int nType, int nTier);
};

class CAiActionEvaluator {
public:
    unsigned char m_pad00[0x0c];
    CCreatureOwner* m_pOwner;
    unsigned char m_pad10[0x138];
    int m_bDisabled;
    unsigned char m_pad14C[0x1c];
    int m_nMinTier;

    int CanExecuteAction();
};

int CAiActionEvaluator::CanExecuteAction() {
    int bResult = 0;
    int nTier = m_nMinTier;
    if (m_bDisabled == 0) {
        if (nTier == 1) {
            if (m_pOwner->CheckCondition(0x4b, 1)) {
                bResult = 1;
            } else {
                nTier = 2;
            }
        }
        if (!bResult) {
            if (nTier == 2 && m_pOwner->CheckCondition(0x4b, 2)) {
                bResult = 1;
            } else if (m_pOwner->CheckCondition(0x4b, 3)) {
                bResult = 1;
            }
        }
    }
    return bResult;
}

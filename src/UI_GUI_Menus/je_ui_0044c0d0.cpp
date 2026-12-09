// Function: je_ui_0044c0d0
// Address:  0x0044c0d0 (740 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:34:34.667Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044c0d0
/*
 * Notes:
 * Role & Subsystem:
 * CCombatHintUI::ShowMoveHint (VA 0x0044c0d0, 740 bytes) selects and triggers combat combo/move tutorial hint messages based on the active combat style, move flags, and combo chain depth in Jade Empire (UI/combat hint subsystem).
 * 
 * Parameters & Key Offsets:
 * - `this` (ecx): `CCombatHintUI*` with `m_pHintState` (`CStyleHintState*` at +0x48: `m_nAction` at +0x28, `m_bEnabled` at +0x2c), `m_pStyles` (`CStyleEntry*` at +0x4c, stride 0xbc = 188 bytes, `CStyleStorage*` at +0x00), and `m_nNumStyles` (`unsigned int` at +0x50).
 * - `nMoveIndex` (int): index into the active `CStyleStorage::m_pMoves` (`CStyleMove*` at +0x00, stride 0x30 = 48 bytes; `m_nNumMoves` at +0x04; `CStyleMove::m_nParentMove` at +0x08, `m_nFlags` at +0x10).
 * - `CPlayerCreature`: obtained via `g_pAppManager->m_pObjectTable->GetPlayerCreature()` (0x0076c924 -> +0xa0 -> 0x00424700), invoking virtual `GetActiveStyleIndex()` (+0x11c) and `GetActiveStyleSubMode()` (+0x124).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `nAction = m_pHintState->m_nAction`, initializes `nComboDepth = 0`, fetches `pPlayer`, and returns early if `!m_pHintState->m_bEnabled || nAction == -1`.
 * 2. Queries the active style index and bounds-checked move flags (`cstylestorage.h` line 0x251 assert via `g_pExoBase`). For `nAction == 0xb` with `(nFlags & 0x100)` triggers hint 0x426; for `nAction == 0xc` with `(nFlags & 0x101) == 0x101` triggers hint 0x427.
 * 3. Walks `m_nParentMove` links while `>= 0` and `!= 0xc8`, incrementing `nComboDepth` on each step.
 * 4. Dispatches on `nComboDepth` via the 4-entry jump table at 0x0044c3a4 (depths 0..3), matching pairs of `(nAction, nFlags & 0x1 / 0x100)` to hints 0x410..0x417, or falls through to default hint 0x429 via `TriggerHintMessage` (0x0044b7e0).
 * 
 * Compiler Codegen Notes:
 * Expressing the parent walk as a guarded `do { ... if (pMove->m_nParentMove < 0) break; nCur = pMove->m_nParentMove; } while (nCur != 0xc8);` reproduces the exact `add eax, [edi]; mov eax, [eax+0x8]; test eax, eax; jl; mov esi, eax; cmp esi, 0xc8; jne` loop tail, aligns `nStyleIndex` to `ebp` and `pStorage`/`nAction` to `edi`, and shrink-wraps `push ebp` past the early-return guard.
 */

typedef int BOOL;

struct CExoAssertLogger {
    void LogAssert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertLogger* m_pAssertLogger;
};

extern CExoBase* g_pExoBase;

struct CStyleMove {
    unsigned char m_pad00[0x08];
    int m_nParentMove;
    unsigned char m_pad0c[0x04];
    unsigned int m_nFlags;
    unsigned char m_pad14[0x1c];
};

struct CStyleStorage {
    CStyleMove* m_pMoves;
    int m_nNumMoves;

    CStyleMove& GetMove(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumMoves) {
            g_pExoBase->m_pAssertLogger->LogAssert(0x251, "c:\\backup\\bioware\\jadepc\\warriors\\cstylestorage.h", 0);
        }
        return m_pMoves[nIndex];
    }

    CStyleMove* GetMovePtr(int nIndex);
};

struct CStyleEntry {
    CStyleStorage* m_pStorage;
    unsigned char m_pad04[0xb8];
};

struct CStyleHintState {
    unsigned char m_pad00[0x28];
    int m_nAction;
    BOOL m_bEnabled;
};

class CPlayerCreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual void VFunc56() {}
    virtual void VFunc57() {}
    virtual void VFunc58() {}
    virtual void VFunc59() {}
    virtual void VFunc60() {}
    virtual void VFunc61() {}
    virtual void VFunc62() {}
    virtual void VFunc63() {}
    virtual void VFunc64() {}
    virtual void VFunc65() {}
    virtual void VFunc66() {}
    virtual void VFunc67() {}
    virtual void VFunc68() {}
    virtual void VFunc69() {}
    virtual void VFunc70() {}
    virtual unsigned int GetActiveStyleIndex();
    virtual void VFunc72() {}
    virtual int GetActiveStyleSubMode();
};

struct CObjectTable {
    CPlayerCreature* GetPlayerCreature();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;

class CCombatHintUI {
public:
    void ShowMoveHint(int nMoveIndex);
    void TriggerHintMessage(int nHintID);

    CStyleStorage* GetStyleStorage(unsigned int nStyleIndex) {
        if (nStyleIndex < m_nNumStyles) {
            return m_pStyles[nStyleIndex].m_pStorage;
        }
        return 0;
    }

    unsigned char m_pad00[0x48];
    CStyleHintState* m_pHintState;
    CStyleEntry* m_pStyles;
    unsigned int m_nNumStyles;
};

void CCombatHintUI::ShowMoveHint(int nMoveIndex) {
    int nAction = m_pHintState->m_nAction;
    int nComboDepth = 0;
    CPlayerCreature* pPlayer = g_pAppManager->m_pObjectTable->GetPlayerCreature();

    if (!m_pHintState->m_bEnabled || nAction == -1) {
        return;
    }

    unsigned int nStyleIndex = pPlayer->GetActiveStyleIndex();
    pPlayer->GetActiveStyleSubMode();

    unsigned int nFlags = GetStyleStorage(nStyleIndex)->GetMove(nMoveIndex).m_nFlags;

    switch (nAction) {
    case 0xb:
        if (nFlags & 0x100) {
            TriggerHintMessage(0x426);
            return;
        }
        break;
    case 0xc:
        if ((nFlags & 0x101) == 0x101) {
            TriggerHintMessage(0x427);
            return;
        }
        break;
    }

    CStyleMove* pMove = GetStyleStorage(nStyleIndex)->GetMovePtr(nMoveIndex);
    int nCur = pMove->m_nParentMove;
    if (nCur >= 0 && nCur != 0xc8) {
        do {
            nComboDepth++;
            pMove = &GetStyleStorage(nStyleIndex)->GetMove(nCur);
            if (pMove->m_nParentMove < 0) break;
            nCur = pMove->m_nParentMove;
        } while (nCur != 0xc8);
    }

    switch (nComboDepth) {
    case 0:
        if (nAction == 0) {
            if (nFlags & 0x1) {
                TriggerHintMessage(0x410);
                return;
            }
        } else if (nAction == 1) {
            if (nFlags & 0x100) {
                TriggerHintMessage(0x414);
                return;
            }
        }
        break;
    case 1:
        if (nAction == 0xf) {
            if (nFlags & 0x1) {
                TriggerHintMessage(0x411);
                return;
            }
        } else if (nAction == 0x12) {
            if (nFlags & 0x100) {
                TriggerHintMessage(0x415);
                return;
            }
        }
        break;
    case 2:
        if (nAction == 0x10) {
            if (nFlags & 0x1) {
                TriggerHintMessage(0x412);
                return;
            }
        } else if (nAction == 0x13) {
            if (nFlags & 0x100) {
                TriggerHintMessage(0x416);
                return;
            }
        }
        break;
    case 3:
        if (nAction == 0x11) {
            if (nFlags & 0x1) {
                TriggerHintMessage(0x413);
                return;
            }
        } else if (nAction == 0x14) {
            if (nFlags & 0x100) {
                TriggerHintMessage(0x417);
                return;
            }
        }
        break;
    }

    TriggerHintMessage(0x429);
}

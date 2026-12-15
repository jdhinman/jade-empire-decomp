// Function: je_crt_00552790
// Address:  0x00552790 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:25:39.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552790
/*
 * Notes:
 * CGuiCombatStylePanel::UpdateStyleIcons refreshes the combat-style icon textures on the GUI combat-style panel from the active player creature.
 * 
 * Parameters & Layout:
 * - Implicit `this` (`CGuiCombatStylePanel*`, ECX), 0 stack arguments.
 * - `CClientExoApp` (`g_pClientExoApp`) holds `m_pInternal` at offset +0xA0, whose `GetPlayerCreature()` retrieves the controlled `CGameCreature*`.
 * - `CRules` (`g_pRules`) holds `m_p2DArrays` at offset +0x00; `Get2DA(0x54)` returns the 2DA table mapping combat-style rows to GUI slot indices.
 * - `CGuiCombatStylePanel` stores an array `m_aStyleSlots[13]` starting at offset +0x3C4 with stride 0x2C4 (708 bytes). Each `SGuiStyleSlot` contains two `CGuiIconControl` subobjects at relative offsets +0x000 (`m_primaryIcon`, panel +0x3C4) and +0x0C4 (`m_secondaryIcon`, panel +0x488).
 * 
 * Algorithm & Invariants:
 * - Early-returns if no player creature is active.
 * - Initializes a stack `CResRef` and `nGuiIndex = -1`, then iterates rows 0..12 (`nRow < 13`).
 * - For each row, queries the `"GUIIndex"` integer column via `C2DA::GetINTEntry`. If `nGuiIndex != -1`, fetches the creature's icon `CResRef` via `GetStyleIconResRef(nRow, 0)` and assigns it to both `m_primaryIcon` and `m_secondaryIcon` via `SetTexture(iconResRef, 0)`.
 * 
 * Compiler Codegen Notes:
 * - `CExoString` is 12 bytes (`m_sString`, `m_nBufferLength`, `m_nMemoryTag`); 8-byte sizing would cause MSVC 7.1 to emit 8-byte stack alignment (`and esp, -8`) for the EH loop.
 * - `CResRef::operator=` returns `CResRef` by value (allocating two hidden sret temporaries alongside `iconResRef`), and its 16-byte `char` array triggers `/GS` stack cookie protection.
 * - Block-scoping `const CExoString sCol("GUIIndex")` preserves the exact EH state transitions (0/-1) and `lea eax, [esp+0x18]` scratch-register phase.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemoryTag;

    CExoString(const char* sSource);
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    CResRef();
    CResRef operator=(const CResRef& rhs);
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pValue);
};

class CTwoDimArrays {
public:
    C2DA* Get2DA(int nTableId);
};

class CRules {
public:
    CTwoDimArrays* m_p2DArrays;
};

class CGameCreature {
public:
    CResRef GetStyleIconResRef(int nStyleIndex, int nUnused);
};

class CClientExoAppInternal {
public:
    CGameCreature* GetPlayerCreature();
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
};

class CGuiIconControl {
public:
    unsigned char m_pad00[0xc4];
    void SetTexture(const CResRef& resRef, int nForceReload);
};

struct SGuiStyleSlot {
    CGuiIconControl m_primaryIcon;
    CGuiIconControl m_secondaryIcon;
    unsigned char m_pad188[0x2c4 - 0x188];
};

extern CClientExoApp* g_pClientExoApp;
extern CRules* g_pRules;

class CGuiCombatStylePanel {
public:
    unsigned char m_pad000[0x3c4];
    SGuiStyleSlot m_aStyleSlots[13];

    void UpdateStyleIcons();
};

void CGuiCombatStylePanel::UpdateStyleIcons() {
    CGameCreature* pCreature = g_pClientExoApp->m_pInternal->GetPlayerCreature();
    if (!pCreature) {
        return;
    }

    CResRef iconResRef;
    int nGuiIndex = -1;
    C2DA* pStyleTable = g_pRules->m_p2DArrays->Get2DA(0x54);

    for (int nRow = 0; nRow < 13; ++nRow) {
        {
            const CExoString sCol("GUIIndex");
            pStyleTable->GetINTEntry(nRow, sCol, &nGuiIndex);
        }
        if (nGuiIndex != -1) {
            iconResRef = pCreature->GetStyleIconResRef(nRow, 0);
            m_aStyleSlots[nGuiIndex].m_primaryIcon.SetTexture(iconResRef, 0);
            m_aStyleSlots[nGuiIndex].m_secondaryIcon.SetTexture(iconResRef, 0);
        }
    }
}

// Function: je_crt_00587c40
// Address:  0x00587c40 (326 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:22:06.025Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587c40
/*
 * Notes:
 * CStyleUpgradePanel::UpdateUpgradeCostDisplay (VA 0x00587C40, __thiscall, 326 bytes) updates the upgrade point cost text and color indicator for the currently selected martial/combat style upgrade slot in the style upgrade UI panel.
 * 
 * Parameters & Key Fields:
 * - nCategory, nTier (int, int): Passed swapped to CheckUpgradeState(nTier, nCategory) (VA 0x005879A0). After the state check, both stack parameter slots are reused as output buffers for 2DA integer lookups (&nTier for the cost-table row index, &nCategory for the point cost).
 * - this+0x00D4 (CTwoDA* m_pStyleTable): Style definition 2DA queried at row m_nSelectedCategory, column m_nSelectedTier + 2 to retrieve the cost-table row index.
 * - this+0x1210 (CGuiTextLabel m_costLabel): UI text widget updated via SetText (0x00529280) and SetColor (0x005276A0).
 * - this+0x3070 (CStyleUpgradeMask m_upgradeMask): Bit-packed upgrade ownership state checked via HasUpgrade(m_nSelectedCategory + 1, m_nSelectedTier + 1) (0x0046B4B0).
 * - this+0x3128 (m_nSelectedTier), this+0x312C (m_nSelectedCategory), this+0x3134 (m_nAvailablePoints).
 * 
 * Algorithm & Side Effects:
 * 1. Calls CheckUpgradeState(nTier, nCategory); returns immediately if state == 2 (invalid/out-of-range).
 * 2. Fetches 2DA table ID 0x57 via g_pRules->m_pTwoDAManager->Get2DA(0x57) (0x0065E030), resolves the cost row from m_pStyleTable, and reads column 2 from table 0x57 for the upgrade cost.
 * 3. Formats the cost as "%d" into a 12-byte CExoString; clears the string to "" when m_nSelectedCategory is 4 or 3, then calls m_costLabel.SetText.
 * 4. Sets label color to red (0.78, 0.0, 0.0) if cost > m_nAvailablePoints, state == 1, or (state == 0 && HasUpgrade is non-zero); otherwise sets green (0.392, 0.749, 0.004).
 * 
 * Compiler Codegen:
 * MSVC 7.1 emits SEH frame setup/teardown around the 12-byte CExoString local (12-byte frame, state 0 after ctor, -1 before dtor) and hoists the shared m_costLabel.SetColor call across the two color branches.
 */

struct ColorRGB {
    float r;
    float g;
    float b;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocationTag;

    CExoString();
    ~CExoString();
    void __cdecl Format(const char* szFormat, ...);
    CExoString& operator=(const char* szText);
};

class CTwoDA {
public:
    int GetINTEntry(int nRow, int nColumn, int* pOutValue);
};

class CTwoDAManager {
public:
    CTwoDA* Get2DA(int nTableId);
};

class CRulesSystem {
public:
    CTwoDAManager* m_pTwoDAManager;
};

extern CRulesSystem* g_pRules;
extern const ColorRGB g_kStyleUpgradeUnavailableColor;
extern const ColorRGB g_kStyleUpgradeAvailableColor;

class CGuiTextLabel {
public:
    void SetText(const CExoString& sText);
    void SetColor(const ColorRGB& color);
};

class CStyleUpgradeMask {
public:
    int HasUpgrade(int nCategory, int nTier);
};

class CStyleUpgradePanel {
public:
    unsigned char m_pad00[0xd4];
    CTwoDA* m_pStyleTable;           // 0xd4
    unsigned char m_padD8[0x1138];
    CGuiTextLabel m_costLabel;       // 0x1210
    unsigned char m_pad1211[0x1e5f];
    CStyleUpgradeMask m_upgradeMask; // 0x3070
    unsigned char m_pad3071[0xb7];
    int m_nSelectedTier;             // 0x3128
    int m_nSelectedCategory;         // 0x312c
    int m_nUnused3130;               // 0x3130
    int m_nAvailablePoints;          // 0x3134

    int CheckUpgradeState(int nTier, int nCategory);
    void UpdateUpgradeCostDisplay(int nCategory, int nTier);
};

void CStyleUpgradePanel::UpdateUpgradeCostDisplay(int nCategory, int nTier) {
    int nState = CheckUpgradeState(nTier, nCategory);
    if (nState == 2) {
        return;
    }

    CTwoDA* pCostTable = g_pRules->m_pTwoDAManager->Get2DA(0x57);
    m_pStyleTable->GetINTEntry(m_nSelectedCategory, m_nSelectedTier + 2, &nTier);

    CExoString sCostText;
    pCostTable->GetINTEntry(nTier, 2, &nCategory);
    sCostText.Format("%d", nCategory);

    if (m_nSelectedCategory == 4 || m_nSelectedCategory == 3) {
        sCostText = "";
    }

    m_costLabel.SetText(sCostText);

    if (nCategory > m_nAvailablePoints ||
        nState == 1 ||
        (nState == 0 && m_upgradeMask.HasUpgrade(m_nSelectedCategory + 1, m_nSelectedTier + 1))) {
        m_costLabel.SetColor(g_kStyleUpgradeUnavailableColor);
    } else {
        m_costLabel.SetColor(g_kStyleUpgradeAvailableColor);
    }
}

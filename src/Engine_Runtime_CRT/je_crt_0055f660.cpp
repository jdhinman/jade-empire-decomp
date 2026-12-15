// Function: je_crt_0055f660
// Address:  0x0055f660 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:05:38.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f660
/*
 * Notes:
 * CGuiLevelUpPanel::AutoDistributeAttributes (VA 0x0055F660, 353 bytes) implements the level-up screen's "Auto-Distribute" button, resetting pending attribute points and distributing them across Body, Spirit, and Mind.
 * 
 * Object layout (this, ECX):
 * - +0x42D8: CGuiTextField m_lblRemaining (label displaying remaining unspent attribute points)
 * - +0x460C: float m_fFlashTimer (reset to 1.0f / 0x3F800000 to trigger UI highlight)
 * - +0x4D4C: int32_t m_nBaseBody, +0x4D50: int32_t m_nBaseSpirit, +0x4D54: int32_t m_nBaseMind
 * - +0x4D64: int32_t m_nBodyAdded, +0x4D68: int32_t m_nSpiritAdded, +0x4D6C: int32_t m_nMindAdded
 * - +0x4D70: int32_t m_nRemainingPoints
 * 
 * Algorithm and side effects:
 * 1. Refunds m_nSpiritAdded + m_nBodyAdded + m_nMindAdded back into m_nRemainingPoints and zeros the three pending counters.
 * 2. Loads base Body/Spirit/Mind into locals and loops while m_nRemainingPoints > 0:
 *    - If Body is lowest (nBody <= nSpirit && nBody <= nMind), computes nAdd = clamp(min(nSpirit, nMind) - nBody, 1, m_nRemainingPoints) and adds nAdd to Body.
 *    - Else if Spirit is lowest (nSpirit <= nBody && nSpirit <= nMind), computes nAdd = clamp(min(nBody, nMind) - nSpirit, 1, m_nRemainingPoints) and adds nAdd to Spirit.
 *    - Else (Mind is lowest), computes nAdd = clamp(nMind - nSpirit, 1, m_nRemainingPoints) (original quirk: nMind - nSpirit is negative, so nAdd always clamps to 1) and adds nAdd to Mind.
 *    - Subtracts nAdd from m_nRemainingPoints.
 * 3. Refreshes Body/Spirit/Mind UI widgets (UpdateBodyDisplay, UpdateSpiritDisplay, UpdateMindDisplay), updates m_lblRemaining via CJadeString(m_nRemainingPoints) (EH state 0, 12-byte local frame), and sets m_fFlashTimer = 1.0f.
 */

class CJadeString {
public:
    CJadeString(int32_t nValue);
    ~CJadeString();

    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;
};

class CGuiTextField {
public:
    void SetText(const CJadeString& sText);
    int32_t m_nPlaceholder;
};

class CGuiLevelUpPanel {
public:
    void AutoDistributeAttributes();
    void UpdateBodyDisplay();
    void UpdateSpiritDisplay();
    void UpdateMindDisplay();

    unsigned char m_pad00[0x42D8];
    CGuiTextField m_lblRemaining;
    unsigned char m_pad42DC[0x330];
    float m_fFlashTimer;
    unsigned char m_pad4610[0x73C];
    int32_t m_nBaseBody;
    int32_t m_nBaseSpirit;
    int32_t m_nBaseMind;
    unsigned char m_pad4D58[0x0C];
    int32_t m_nBodyAdded;
    int32_t m_nSpiritAdded;
    int32_t m_nMindAdded;
    int32_t m_nRemainingPoints;
};

void CGuiLevelUpPanel::AutoDistributeAttributes() {
    m_nRemainingPoints += m_nSpiritAdded + m_nBodyAdded + m_nMindAdded;
    m_nBodyAdded = 0;
    m_nSpiritAdded = 0;
    m_nMindAdded = 0;

    int32_t nBody = m_nBaseBody;
    int32_t nSpirit = m_nBaseSpirit;
    int32_t nMind = m_nBaseMind;

    while (m_nRemainingPoints > 0) {
        int32_t nAdd;
        if (nBody <= nSpirit && nBody <= nMind) {
            nAdd = ((nSpirit < nMind) ? nSpirit : nMind) - nBody;
            if (nAdd < 1) {
                nAdd = 1;
            }
            if (nAdd >= m_nRemainingPoints) {
                nAdd = m_nRemainingPoints;
            }
            m_nBodyAdded += nAdd;
            nBody += nAdd;
        } else if (nSpirit <= nBody && nSpirit <= nMind) {
            nAdd = ((nBody < nMind) ? nBody : nMind) - nSpirit;
            if (nAdd < 1) {
                nAdd = 1;
            }
            if (nAdd >= m_nRemainingPoints) {
                nAdd = m_nRemainingPoints;
            }
            m_nSpiritAdded += nAdd;
            nSpirit += nAdd;
        } else {
            nAdd = nMind - nSpirit;
            if (nAdd < 1) {
                nAdd = 1;
            }
            if (nAdd >= m_nRemainingPoints) {
                nAdd = m_nRemainingPoints;
            }
            m_nMindAdded += nAdd;
            nMind += nAdd;
        }
        m_nRemainingPoints -= nAdd;
    }

    UpdateBodyDisplay();
    UpdateSpiritDisplay();
    UpdateMindDisplay();
    m_lblRemaining.SetText(CJadeString(m_nRemainingPoints));
    m_fFlashTimer = 1.0f;
}

// Function: je_anim_005381f0
// Address:  0x005381f0 (644 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:39:20.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_005381f0
/*
 * Notes:
 * UI handler for incrementing or decrementing one of the three core character attributes (Body, Spirit, Mind at +0x5C08, +0x5C0C, +0x5C10) during character creation or level-up. It first checks that subtracting nDelta from the remaining point pool at +0x5C14 does not go negative, then dispatches on nStat (0, 1, or 2), enforcing a hard minimum attribute floor of 2 for each stat. Upon passing the floor check, it updates the stat value, animates the corresponding progress bar widget (+0x37C0, +0x39EC, or +0x3C18) with a 0.1-second transition, refreshes two paired numeric text labels per attribute (+0x1E58/+0x29F8, +0x2048/+0x2BE8, or +0x2238/+0x2DD8) using temporary integer-formatted CExoString instances, and updates the shared description box at +0x1690 with TLK string references 0xF01A, 0xF01C, or 0xF01F. Finally, it deducts nDelta from the remaining points pool and formats the updated count into the points label at +0x31B8 using the format string at +0x5C18. Modders can adjust the minimum stat floor (2) or description TLK IDs here.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(int32_t nVal);
    ~CExoString();
    const char* CStr() const;
};

void __cdecl FormatExoString(CExoString* pOut, const char* szFmt, ...);

struct CStatBar {
    void SetValue(int32_t nVal, float fTime);
};

struct CLabel {
    void SetText(const CExoString& sText);
};

struct CDescBox {
    void SetStrRef(int32_t nStrRef);
};

struct CLevelUpMenu {
    uint8_t m_pad0[0x1690];
    CDescBox m_descBox;         // 0x1690
    uint8_t m_pad1[0x1e58 - 0x1691];
    CLabel m_lbl0A;             // 0x1e58
    uint8_t m_pad2[0x2048 - 0x1e59];
    CLabel m_lbl1A;             // 0x2048
    uint8_t m_pad3[0x2238 - 0x2049];
    CLabel m_lbl2A;             // 0x2238
    uint8_t m_pad4[0x29f8 - 0x2239];
    CLabel m_lbl0B;             // 0x29f8
    uint8_t m_pad5[0x2be8 - 0x29f9];
    CLabel m_lbl1B;             // 0x2be8
    uint8_t m_pad6[0x2dd8 - 0x2be9];
    CLabel m_lbl2B;             // 0x2dd8
    uint8_t m_pad7[0x31b8 - 0x2dd9];
    CLabel m_lblPoints;         // 0x31b8
    uint8_t m_pad8[0x37c0 - 0x31b9];
    CStatBar m_bar0;            // 0x37c0
    uint8_t m_pad9[0x39ec - 0x37c1];
    CStatBar m_bar1;            // 0x39ec
    uint8_t m_pad10[0x3c18 - 0x39ed];
    CStatBar m_bar2;            // 0x3c18
    uint8_t m_pad11[0x5c08 - 0x3c19];
    int32_t m_nStat0;           // 0x5c08
    int32_t m_nStat1;           // 0x5c0c
    int32_t m_nStat2;           // 0x5c10
    int32_t m_nPoints;          // 0x5c14
    CExoString m_sPointsFmt;    // 0x5c18

    void AdjustStat(int32_t nStat, int32_t nDelta);
};

void CLevelUpMenu::AdjustStat(int32_t nStat, int32_t nDelta) {
    if (m_nPoints - nDelta < 0) {
        return;
    }

    switch (nStat) {
        case 0:
            if (m_nStat0 + nDelta < 2) {
                return;
            }
            m_nStat0 += nDelta;
            m_bar0.SetValue(m_nStat0, 0.1f);
            m_lbl0A.SetText(CExoString(m_nStat0));
            m_lbl0B.SetText(CExoString(m_nStat0));
            m_descBox.SetStrRef(0xf01a);
            break;
        case 1:
            if (m_nStat1 + nDelta < 2) {
                return;
            }
            m_nStat1 += nDelta;
            m_bar1.SetValue(m_nStat1, 0.1f);
            m_lbl1A.SetText(CExoString(m_nStat1));
            m_lbl1B.SetText(CExoString(m_nStat1));
            m_descBox.SetStrRef(0xf01c);
            break;
        case 2:
            if (m_nStat2 + nDelta < 2) {
                return;
            }
            m_nStat2 += nDelta;
            m_bar2.SetValue(m_nStat2, 0.1f);
            m_lbl2A.SetText(CExoString(m_nStat2));
            m_lbl2B.SetText(CExoString(m_nStat2));
            m_descBox.SetStrRef(0xf01f);
            break;
        default:
            return;
    }

    m_nPoints -= nDelta;
    CExoString sPoints;
    FormatExoString(&sPoints, m_sPointsFmt.CStr(), m_nPoints);
    m_lblPoints.SetText(sPoints);
}

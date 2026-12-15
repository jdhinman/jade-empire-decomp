// Function: je_crt_0055df00
// Address:  0x0055df00 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:43:48.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055df00
/*
 * Notes:
 * CGuiLoadScreen::SelectRandomBackground selects the next loading screen background texture using a non-repeating 7-entry shuffle bag covering the seven character portraits (ui_ls_tiger, ui_ls_furious, ui_ls_lu, ui_ls_monk, ui_ls_scholar, ui_ls_wu, ui_ls_radient).
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CGuiLoadScreen instance.
 * - +0xd4..+0xec: m_abUsed[7] (array of 7 32-bit flags tracking which backgrounds have already been shown in the current cycle).
 * - Globals: g_pExoRand (CExoRand* with LCG state m_nSeed at +0x24) and g_apszLoadScreenTextures[7] (table of 7 texture ResRef strings).
 * 
 * Algorithm and Codegen:
 * 1. Counts unused slots in m_abUsed[0..6] (fully unrolled by MSVC /O2).
 * 2. If any slots remain unused, draws an index via inline LCG (m_nSeed = m_nSeed * 0x15a4e35 + 1; (nSeed >> 16) & 0x7fff) modulo nRemaining and scans m_abUsed to find the Nth unused slot.
 * 3. Otherwise clears m_abUsed with memset (expanded inline to seven DWORD stores) and draws modulo 7.
 * 4. Marks m_abUsed[nSelected] = 1, constructs a local CExoString from g_apszLoadScreenTextures[nSelected] (guarded by an EH unwind frame), converts it to a temporary CResRef, and calls SetBackgroundTexture.
 */

#include <string.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString(const char* pszText);
    ~CExoString();
};

struct CResRef {
    char m_resRef[16];

    CResRef(const CExoString& sName);
};

class CExoRand {
public:
    unsigned char m_pad00[0x24];
    unsigned int m_nSeed;

    inline int Rand() {
        unsigned int nSeed = m_nSeed * 0x15a4e35 + 1;
        m_nSeed = nSeed;
        return (int)((nSeed >> 16) & 0x7fff);
    }
};

extern CExoRand* g_pExoRand;
extern const char* g_apszLoadScreenTextures[7];

class CGuiLoadScreen {
public:
    unsigned char m_pad00[0xd4];
    int m_abUsed[7];

    void SetBackgroundTexture(const CResRef& cResRef);
    void SelectRandomBackground();
};

void CGuiLoadScreen::SelectRandomBackground() {
    int nRemaining = 0;
    for (int i = 0; i < 7; ++i) {
        if (!m_abUsed[i]) {
            nRemaining++;
        }
    }

    int nSelected;
    if (nRemaining > 0) {
        nSelected = g_pExoRand->Rand() % nRemaining;
        for (int i = 0; i < 7; ++i) {
            if (!m_abUsed[i]) {
                if (nSelected == 0) {
                    nSelected = i;
                    break;
                }
                nSelected--;
            }
        }
    } else {
        memset(m_abUsed, 0, sizeof(m_abUsed));
        nSelected = g_pExoRand->Rand() % 7;
    }

    m_abUsed[nSelected] = 1;
    CExoString sTexture(g_apszLoadScreenTextures[nSelected]);
    SetBackgroundTexture(CResRef(sTexture));
}

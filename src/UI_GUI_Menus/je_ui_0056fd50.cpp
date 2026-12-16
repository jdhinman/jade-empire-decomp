// Function: je_ui_0056fd50
// Address:  0x0056fd50 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:45:29.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056fd50
/*
 * Notes:
 * CGuiOptionsPanel::GetSettingValueText formats the display string for one of five option settings in the UI options menu into caller-provided buffer pOutBuf.
 * 
 * Parameters & Struct Layout:
 * - this (CGuiOptionsPanel*): m_bSettingEnabled (+0x24A4), m_nSliderValueA (+0x24A8), m_nSliderValueB (+0x24AC), m_nQualityMode (+0x24B0), m_nSliderValueC (+0x24B4).
 * - nSettingIndex: 0..4 index selecting the option row (indices > 4 exit without modifying pOutBuf).
 * - pOutBuf: destination C-string buffer receiving either a localized TLK label or base-10 integer text.
 * - Global g_pExoResMan->m_pTlkTable (+0x10): CTlkTable with m_bUseGender flag at +0x0C.
 * 
 * Algorithm & Side Effects:
 * - Case 0: looks up localized toggle label StrRef 0x93 (enabled) or 0x94 (disabled) via CTlkTable::GetTlkString (clears m_bUseGender, calls GetSimpleString(strref, &sText, 0, 1)) and copies sText.CStr() into pOutBuf with strcpy.
 * - Cases 1, 2, 4: convert m_nSliderValueA, m_nSliderValueB, or m_nSliderValueC to decimal ASCII via _itoa(..., pOutBuf, 10).
 * - Case 3: maps m_nQualityMode (0 -> StrRef 0x1FC60, 1 -> StrRef 0x1FC5D, other -> StrRef 0x1FC5E) through GetTlkString and strcpy.
 * 
 * Codegen: MSVC 7.1 (/O2 /Oi /EHsc) emits a 5-entry direct jump table, 1 SEH state for local CExoString sText (-0x1C, 0x10-byte frame), inlined GetTlkString hoisting shared pushes across if/else, and inlined byte-copy strcpy loops.
 */

#include <stddef.h>
#include <string.h>
#include <stdlib.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
    unsigned int m_nExtra;

    CExoString();
    ~CExoString();
    const char* CStr();
};

class CTlkTable {
public:
    unsigned char m_pad00[0x0C];
    unsigned char m_bUseGender;
    unsigned char m_pad0D[3];

    void GetSimpleString(unsigned int nStrRef, CExoString* pOut, int nGender, int bFlag);

    inline void GetTlkString(unsigned int nStrRef, CExoString* pOut) {
        m_bUseGender = 0;
        GetSimpleString(nStrRef, pOut, 0, 1);
    }
};

class CExoResMan {
public:
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CExoResMan* g_pExoResMan;

class CGuiOptionsPanel {
public:
    unsigned char m_pad00[0x24A4];
    int m_bSettingEnabled;
    int m_nSliderValueA;
    int m_nSliderValueB;
    int m_nQualityMode;
    int m_nSliderValueC;

    void GetSettingValueText(int nSettingIndex, char* pOutBuf);
};

void CGuiOptionsPanel::GetSettingValueText(int nSettingIndex, char* pOutBuf) {
    CExoString sText;

    switch (nSettingIndex) {
    case 0:
        if (m_bSettingEnabled) {
            g_pExoResMan->m_pTlkTable->GetTlkString(0x93, &sText);
        } else {
            g_pExoResMan->m_pTlkTable->GetTlkString(0x94, &sText);
        }
        strcpy(pOutBuf, sText.CStr());
        break;

    case 1:
        _itoa(m_nSliderValueA, pOutBuf, 10);
        break;

    case 2:
        _itoa(m_nSliderValueB, pOutBuf, 10);
        break;

    case 3:
        if (m_nQualityMode == 0) {
            g_pExoResMan->m_pTlkTable->GetTlkString(0x1FC60, &sText);
        } else if (m_nQualityMode == 1) {
            g_pExoResMan->m_pTlkTable->GetTlkString(0x1FC5D, &sText);
        } else {
            g_pExoResMan->m_pTlkTable->GetTlkString(0x1FC5E, &sText);
        }
        strcpy(pOutBuf, sText.CStr());
        break;

    case 4:
        _itoa(m_nSliderValueC, pOutBuf, 10);
        break;
    }
}

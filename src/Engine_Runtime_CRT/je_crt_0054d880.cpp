// Function: je_crt_0054d880
// Address:  0x0054d880 (257 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:22:28.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d880
/*
 * Notes:
 * CGuiVideoOptionsPanel::ResetToDefaults (0x0054d880, Engine_Runtime_CRT.cpp) resets the PC video options panel settings to safe defaults (640x480 @ 60 Hz, AA off, detail level 1) and refreshes all 8 option row labels in the UI.
 * 
 * Struct Layout & Parameters:
 * - `__thiscall` (`ret 0x4`): `this` (`CGuiVideoOptionsPanel*`, ECX) and `int bKeepDisplayMode` (`[esp+0x2c]`).
 * - Key `CGuiVideoOptionsPanel` fields:
 *   - `+0xB18`: `int m_nNumOptionRows` (guards the UI label update loop).
 *   - `+0x1D74`: `int m_nDisplayModeIndex` (reset to `0` unless `bKeepDisplayMode != 0`).
 *   - `+0x1D78` / `+0x1D7C`: `m_nResolutionWidth = 640` (`0x280`), `m_nResolutionHeight = 480` (`0x1e0`).
 *   - `+0x1D80`: `m_nDetailLevel = 1`; `+0x1D84`: `m_nRefreshRate = 60` (`0x3c`).
 *   - `+0x1D8B` / `+0x1D8C`: `m_bVSync = 1`, `m_bShadows = 0`.
 *   - `+0x1D90`: `m_nAntiAliasingIndex = 0`.
 *   - `+0x1D94..+0x1D96`: `m_bLighting = 1`, `m_bBloom = 1`, `m_bEffects = 1`.
 * 
 * Algorithm & Side Effects:
 * 1. Resets all default video option fields (conditionally preserving `m_nDisplayModeIndex`).
 * 2. If `m_nNumOptionRows > 0`, initializes the 8-element stack table of default TLK StrRefs `{ 0x1fc9e, 0x1fc29, 0x1fe8a, 0x93, 0x94, 0x93, 0x93, 0x93 }` and iterates `i = 0..7`:
 *    - Fetches `pRow = GetOptionRow(i)` (`0x54d810`).
 *    - For `i == 4`, calls internal `UpdateAntiAliasingLabel(pRow, m_nAntiAliasingIndex)` (`0x54d2b0`).
 *    - For `i == 2`, calls internal `UpdateRefreshRateLabel(pRow, m_nRefreshRate)` (`0x54d380`).
 *    - Otherwise sets `pRow->m_label.SetStrRef(aDefaultStrRefs[i])` (`0x5292f0`).
 * 
 * Compiler Notes:
 * Defining `UpdateAntiAliasingLabel` and `UpdateRefreshRateLabel` as `static __declspec(noinline)` in the same TU causes MSVC 7.1 `/O2` to auto-generate their custom `ESI` + 1-stack-arg calling convention (`push arg; call; add esp, 4`), matching all 65 instructions byte-for-byte.
 */

#include <stdio.h>

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString(const char* sSource);
    ~CExoString();

    const char* CStr() const;
};

struct CGuiText {
    void SetStrRef(unsigned int nStrRef);
    void SetText(const CExoString& sText);
};

struct CGuiOptionRow {
    unsigned char m_pad00[0x28C];
    CGuiText m_label;
};

struct CAntiAliasingMode {
    unsigned char m_pad00[0x10];
    unsigned int m_nSamples;
};

struct CVideoConfig {
    CAntiAliasingMode* GetAntiAliasingMode(int nIndex);
};

struct CClientExoApp {
    unsigned char m_pad00[0x5E4];
    CVideoConfig* m_pVideoConfig;
};

struct CTlkTable {
    CExoString GetSimpleString(unsigned int nStrRef, int bFlag1, int bFlag2);
};

struct CExoBase {
    unsigned char m_pad00[0x10];
    CTlkTable* m_pTlkTable;
};

extern CClientExoApp* g_pClientExoApp;
extern CExoBase* g_pExoBase;

static __declspec(noinline) void UpdateAntiAliasingLabel(CGuiOptionRow* pRow, int nModeIndex) {
    if (!pRow) {
        return;
    }
    if (!g_pClientExoApp) {
        return;
    }
    CVideoConfig* pConfig = g_pClientExoApp->m_pVideoConfig;
    if (!pConfig) {
        return;
    }

    CAntiAliasingMode* pMode = pConfig->GetAntiAliasingMode(nModeIndex);
    unsigned int nSamples = pMode ? pMode->m_nSamples : 0;
    if (nSamples == 0) {
        pRow->m_label.SetStrRef(0x94);
    } else {
        char sBuf[32];
        sprintf(sBuf, "%ux", nSamples);
        pRow->m_label.SetText(sBuf);
    }
}

static __declspec(noinline) void UpdateRefreshRateLabel(CGuiOptionRow* pRow, unsigned int nRefreshRate) {
    if (pRow && g_pClientExoApp && g_pClientExoApp->m_pVideoConfig && g_pExoBase && g_pExoBase->m_pTlkTable) {
        CTlkTable* pTlk = g_pExoBase->m_pTlkTable;
        CExoString sSuffix = pTlk->GetSimpleString(0x1fe8b, 1, 0);
        char sBuf[32];
        sprintf(sBuf, "%u%s", nRefreshRate, sSuffix.CStr());
        pRow->m_label.SetText(sBuf);
    }
}

struct CGuiVideoOptionsPanel {
    unsigned char m_pad00[0xB18];
    int m_nNumOptionRows;
    unsigned char m_padB1C[0x1258];
    int m_nDisplayModeIndex;
    int m_nResolutionWidth;
    int m_nResolutionHeight;
    int m_nDetailLevel;
    unsigned int m_nRefreshRate;
    unsigned char m_pad1D88[0x3];
    unsigned char m_bVSync;
    unsigned char m_bShadows;
    unsigned char m_pad1D8D[0x3];
    int m_nAntiAliasingIndex;
    unsigned char m_bLighting;
    unsigned char m_bBloom;
    unsigned char m_bEffects;

    CGuiOptionRow* GetOptionRow(int nIndex);
    void ResetToDefaults(int bKeepDisplayMode);
};

void CGuiVideoOptionsPanel::ResetToDefaults(int bKeepDisplayMode) {
    if (!bKeepDisplayMode) {
        m_nDisplayModeIndex = 0;
    }
    m_nResolutionWidth = 640;
    m_nResolutionHeight = 480;
    m_nDetailLevel = 1;
    m_bVSync = 1;
    m_bShadows = 0;
    m_nAntiAliasingIndex = 0;
    m_bLighting = 1;
    m_bBloom = 1;
    m_bEffects = 1;
    m_nRefreshRate = 60;

    if (m_nNumOptionRows > 0) {
        unsigned int aDefaultStrRefs[8];
        aDefaultStrRefs[0] = 0x1fc9e;
        aDefaultStrRefs[1] = 0x1fc29;
        aDefaultStrRefs[2] = 0x1fe8a;
        aDefaultStrRefs[3] = 0x93;
        aDefaultStrRefs[4] = 0x94;
        aDefaultStrRefs[5] = 0x93;
        aDefaultStrRefs[6] = 0x93;
        aDefaultStrRefs[7] = 0x93;

        for (int i = 0; i < 8; ++i) {
            CGuiOptionRow* pRow = GetOptionRow(i);
            if (pRow) {
                if (i == 4) {
                    UpdateAntiAliasingLabel(pRow, m_nAntiAliasingIndex);
                } else if (i == 2) {
                    UpdateRefreshRateLabel(pRow, m_nRefreshRate);
                } else {
                    pRow->m_label.SetStrRef(aDefaultStrRefs[i]);
                }
            }
        }
    }
}

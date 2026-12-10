// Function: je_game_004acf30
// Address:  0x004acf30 (925 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:52:03.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004acf30
/*
 * Notes:
 * LoadAreaIniRenderSettings(CExoString* pAreaName) (0x004acf30, 925 bytes, cdecl) loads per-area renderer tuning overrides from the area configuration INI file (global path pointer at 0x0075b430) using the area name CExoString::CStr() as the INI section name.
 * 
 * Algorithm & INI Keys:
 * 1. Constructs a 12-byte CExoIni instance on the stack, calls CExoIni::Load(g_szAreaIniPath), and allocates a 512-byte stack buffer (szBuf[512]) protected by a /GS stack security cookie.
 * 2. Reads and applies nine optional per-area rendering parameters in order via CExoIni::ReadValue(szBuf, 0, szSection, szKey, 0, 0) == 1 followed by sscanf(szBuf, "%f"/"%d", &parsed) == 1:
 *    - "grassbinsize" (float): initializes from GetGrassBinSize() (0x005e79b0), applies via SetGrassBinSize() (0x005e79c0).
 *    - "use2passocean" (int): initializes from GetUse2PassOcean() (0x005a07e0), applies via SetUse2PassOcean() (0x005e57f0).
 *    - "shadowlodfar" (float): initializes from GetDefaultLodFar() (0x00602ac0), applies via SetShadowLodFar() (0x00602a70).
 *    - "animatehierarchylodfar" (float): initializes from GetDefaultLodFar(), applies via SetAnimateHierarchyLodFar() (0x00602a80).
 *    - "clothlodfar" (float): initializes from GetDefaultLodFar(), applies via SetClothLodFar() (0x00602a90).
 *    - "windupdatelodfar" (float): initializes from GetDefaultLodFar(), applies via SetWindUpdateLodFar() (0x00602aa0).
 *    - "danglybonelodfar" (float): initializes from GetDefaultLodFar(), applies via SetDanglyBoneLodFar() (0x00602ab0).
 *    - "characterfadefar" and "characterfadenear" (floats): initializes both from GetCharacterFade(&fNear, &fFar) (0x005a1450) and applies via SetCharacterFade(fNear, fFar) (0x005a1490).
 * 3. Destroys the CExoIni local under SEH state 0 -> -1 and validates the /GS security cookie before returning.
 * 
 * Codegen Notes:
 * - CExoIni is 12 bytes (three 32-bit words). Declaring float fParsed and int nParsed at function scope prevents slot sharing between the float and integer sscanf output variables and places fVal (0x00), fParsed (0x04), ini (0x08..0x13), fNear (0x14), fFar (0x18), nParsed (0x1c), and szBuf[512] (0x20..0x21f) in the exact MSVC 7.1 /O2 /GS stack frame layout.
 */

#include "je_common.h"

extern "C" int sscanf(const char* szSrc, const char* szFmt, ...);

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    const char* CStr() const;
};

class CExoIni {
public:
    int m_nData[3];

    CExoIni();
    ~CExoIni();
    void Load(const char* szPath);
    int ReadValue(char* szOutBuf, int bArg2, const char* szSection, const char* szKey, int nArg5, int nArg6);
};

extern const char* g_szAreaIniPath;

extern float GetGrassBinSize();
extern void SetGrassBinSize(float fVal);
extern int GetUse2PassOcean();
extern void SetUse2PassOcean(int nVal);
extern float GetDefaultLodFar();
extern void SetShadowLodFar(float fVal);
extern void SetAnimateHierarchyLodFar(float fVal);
extern void SetClothLodFar(float fVal);
extern void SetWindUpdateLodFar(float fVal);
extern void SetDanglyBoneLodFar(float fVal);
extern void GetCharacterFade(float* pNear, float* pFar);
extern void SetCharacterFade(float fNear, float fFar);

void LoadAreaIniRenderSettings(CExoStringLocal* pAreaName) {
    const char* szSection = pAreaName->CStr();
    CExoIni ini;
    char szBuf[512];
    float fVal;
    float fParsed;
    int nParsed;
    float fNear;
    float fFar;

    ini.Load(g_szAreaIniPath);

    fVal = GetGrassBinSize();
    if (ini.ReadValue(szBuf, 0, szSection, "grassbinsize", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetGrassBinSize(fVal);

    int nOcean = GetUse2PassOcean();
    if (ini.ReadValue(szBuf, 0, szSection, "use2passocean", 0, 0) == 1) {
        if (sscanf(szBuf, "%d", &nParsed) == 1) {
            nOcean = nParsed;
        }
    }
    SetUse2PassOcean(nOcean);

    fVal = GetDefaultLodFar();
    if (ini.ReadValue(szBuf, 0, szSection, "shadowlodfar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetShadowLodFar(fVal);

    fVal = GetDefaultLodFar();
    if (ini.ReadValue(szBuf, 0, szSection, "animatehierarchylodfar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetAnimateHierarchyLodFar(fVal);

    fVal = GetDefaultLodFar();
    if (ini.ReadValue(szBuf, 0, szSection, "clothlodfar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetClothLodFar(fVal);

    fVal = GetDefaultLodFar();
    if (ini.ReadValue(szBuf, 0, szSection, "windupdatelodfar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetWindUpdateLodFar(fVal);

    fVal = GetDefaultLodFar();
    if (ini.ReadValue(szBuf, 0, szSection, "danglybonelodfar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fVal = fParsed;
        }
    }
    SetDanglyBoneLodFar(fVal);

    GetCharacterFade(&fNear, &fFar);

    if (ini.ReadValue(szBuf, 0, szSection, "characterfadefar", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fFar = fParsed;
        }
    }

    if (ini.ReadValue(szBuf, 0, szSection, "characterfadenear", 0, 0) == 1) {
        if (sscanf(szBuf, "%f", &fParsed) == 1) {
            fNear = fParsed;
        }
    }

    SetCharacterFade(fNear, fFar);
}

// Function: je_game_004ad960
// Address:  0x004ad960 (1436 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T21:35:36.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad960
/*
 * Notes:
 * LoadParticlePresets parses a configuration INI file to populate and register a table of preset records. It resets the existing preset table via ClearPresets, looks up the header section, copies the optional 32-byte preset name into SPreset::m_szName using strncpy, and reads the integer entry count. For each index from 0 up to the count, it formats the numbered section name, queries the section from the INI reader, and extracts the preset ID plus eleven optional typed fields: two 3-float vectors parsed via sscanf into offsets 0x28 and 0x34, three standalone float parameters into offsets 0x24, 0x58, and 0x20, a 4-float color/parameter tuple parsed via sscanf into offset 0x40, a 2-float range pair parsed via sscanf whose components are squared and stored at offsets 0x50 and 0x54, and trailing float/int/float fields at offsets 0x5c, 0x60, and 0x64. Each populated SPreset is then registered under its parsed ID via RegisterPreset.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" {
    char* __cdecl strncpy(char* dst, const char* src, uint32_t n);
    int32_t __cdecl sscanf(const char* str, const char* fmt, ...);
}

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szStr);
    const char* CStr() const;
    int32_t AsINT() const;
    float AsFLOAT() const;
};

void __cdecl FormatString(CExoString* pStr, const char* fmt, ...);

struct CIniSection {};

struct CIniFile {
    CIniSection* GetSection(const char* szSection, int32_t bFlag);
    int32_t GetValue(const char* szVal, CIniSection* pSec, const char* szKey, int32_t bFlag);
};

struct SPreset {
    char m_szName[0x20];
    float m_f20;
    float m_f24;
    float m_v1[3];
    float m_v2[3];
    float m_c[4];
    float m_f50;
    float m_f54;
    float m_f58;
    float m_f5c;
    int32_t m_n60;
    float m_f64;
    int32_t m_pad68;
    SPreset();
};

void __cdecl ClearPresets();
void __cdecl RegisterPreset(int32_t nId, SPreset* pPreset);

void __cdecl LoadParticlePresets(CIniFile* pIni) {
    CExoString sVal;
    CExoString sSection;
    CExoString sKey;
    SPreset preset;
    int32_t nCount = 0;
    int32_t nId = 0;
    float f2, f1, f3, f4;

    sVal = "";
    sSection = "Header";
    ClearPresets();

    CIniSection* pSec = pIni->GetSection(sSection.CStr(), 1);
    sKey = "Name";
    if (pSec != 0 && pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
        strncpy(preset.m_szName, sVal.CStr(), 0x20);
    }

    sKey = "Count";
    if (pSec != 0 && pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
        nCount = sVal.AsINT();
    }

    for (int32_t i = 0; i < nCount; ++i) {
        FormatString(&sSection, "Preset%d", i);
        pSec = pIni->GetSection(sSection.CStr(), 1);
        if (pSec != 0) {
            sKey = "k0";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                nId = sVal.AsINT();
            }
            sKey = "k1";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                if (sscanf(sVal.CStr(), "%f %f %f", &f1, &f2, &f3) == 3) {
                    preset.m_v1[0] = f1;
                    preset.m_v1[1] = f2;
                    preset.m_v1[2] = f3;
                }
            }
            sKey = "k2";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                if (sscanf(sVal.CStr(), "%f %f %f", &f1, &f2, &f3) == 3) {
                    preset.m_v2[0] = f1;
                    preset.m_v2[1] = f2;
                    preset.m_v2[2] = f3;
                }
            }
            sKey = "k3";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_f24 = sVal.AsFLOAT();
            }
            sKey = "k4";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_f58 = sVal.AsFLOAT();
            }
            sKey = "k5";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_f20 = sVal.AsFLOAT();
            }
            sKey = "k6";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                if (sscanf(sVal.CStr(), "%f %f %f %f", &f1, &f2, &f3, &f4) == 4) {
                    preset.m_c[0] = f1;
                    preset.m_c[1] = f2;
                    preset.m_c[2] = f3;
                    preset.m_c[3] = f4;
                }
            }
            sKey = "k7";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                if (sscanf(sVal.CStr(), "%f %f", &f1, &f2) == 2) {
                    preset.m_f50 = f1 * f1;
                    preset.m_f54 = f2 * f2;
                }
            }
            sKey = "k8";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_f5c = sVal.AsFLOAT();
            }
            sKey = "k9";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_n60 = sVal.AsINT();
            }
            sKey = "k10";
            if (pIni->GetValue(sVal.CStr(), pSec, sKey.CStr(), 0) == 1) {
                preset.m_f64 = sVal.AsFLOAT();
            }
            RegisterPreset(nId, &preset);
        }
    }
}

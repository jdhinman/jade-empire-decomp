// Function: je_crt_00457610
// Address:  0x00457610 (648 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:37:39.026Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457610
/*
 * Notes:
 * Persists graphics and display configuration values from CConfigManager to the user configuration INI file. After checking two global skip-save guards, it resolves the target INI alias path via CResMan::GetAliasPath. If the current display mode at +0xB0 is mode 3 (temporary override), it temporarily restores the saved mode/submode from +0x24/+0x28 so the persisted settings reflect the underlying user choice. It then writes nine scalar integer settings (+0x90, +0x94, +0x98, +0x9C, +0xB0, +0xB8, +0xC4, +0xCC, +0xD0), conditionally writes +0xD4 when the renderer device sub-object at CDevice+0x04 is absent or its flag at +0x24 is zero, writes +0x194, and loops through two indexed integer arrays (3 entries at +0x198 and 10 entries at +0x1A4) formatting keys via sprintf into a 32-byte stack buffer. Finally, if mode 3 was active, it restores the override state at +0xB0/+0xB8 while preserving the backup fields. Useful for modders mapping graphics INI keys to in-memory CConfigManager offsets.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" {
    int32_t __cdecl sprintf(char* dst, const char* fmt, ...);
}

void __cdecl WriteIniInt(const char* szSection, const char* szKey, int32_t nVal, int32_t bFlag);

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
};

struct CResMan {
    CExoString GetAliasPath(const CExoString& sAlias, uint32_t nFlags, int32_t nArg);
};

struct CEngineHolder {
    uint32_t m_pad[3];
    CResMan* m_pResMan;
    CResMan* GetResMan() { return m_pResMan; }
};

struct CDeviceSub {
    uint8_t m_pad[0x24];
    int32_t m_b24;
};

struct CDevice {
    uint32_t m_n00;
    CDeviceSub* m_pSub4;
    CDeviceSub* GetSub4() { return m_pSub4; }
};

struct CRenderHolder {
    uint32_t m_pad[4];
    CDevice* m_pDevice;
};

extern int32_t g_bSkipSave1;
extern int32_t g_bSkipSave2;
extern CEngineHolder* g_pEngine;
extern CRenderHolder* g_pRender;

struct CConfigManager {
    CExoString m_sIniAlias;     // 0x00..0x0b
    uint8_t m_pad0[0x24 - 0x0c];
    int32_t m_nSavedMode24;     // 0x24
    int32_t m_nSavedSubMode28;  // 0x28
    uint8_t m_pad1[0x90 - 0x2c];
    int32_t m_n90;              // 0x90
    int32_t m_n94;              // 0x94
    int32_t m_n98;              // 0x98
    int32_t m_n9c;              // 0x9c
    uint8_t m_pad2[0xb0 - 0xa0];
    int32_t m_nModeB0;          // 0xb0
    uint32_t m_padb4;
    int32_t m_nSubModeB8;       // 0xb8
    uint8_t m_pad3[0xc4 - 0xbc];
    int32_t m_nc4;              // 0xc4
    uint32_t m_padc8;
    int32_t m_ncc;              // 0xcc
    int32_t m_nd0;              // 0xd0
    int32_t m_nd4;              // 0xd4
    uint8_t m_pad4[0x194 - 0xd8];
    int32_t m_n194;             // 0x194
    int32_t m_arr198[3];        // 0x198..0x1a3
    int32_t m_arr1a4[10];       // 0x1a4..0x1cb

    int32_t GetD4() { return m_nd4; }
    void SaveVideoSettings();
};

void CConfigManager::SaveVideoSettings() {
    if (g_bSkipSave1 != 0 || g_bSkipSave2 != 0) {
        return;
    }

    CExoString sPath = g_pEngine->GetResMan()->GetAliasPath(m_sIniAlias, 0xffff, 0);
    int32_t bWasMode3 = 0;
    if (m_nModeB0 == 3) {
        bWasMode3 = 1;
        m_nModeB0 = m_nSavedMode24;
        m_nSubModeB8 = m_nSavedSubMode28;
    }

    WriteIniInt("Graphics", "k0", m_n90, 0);
    WriteIniInt("Graphics", "k1", m_n94, 0);
    WriteIniInt("Graphics", "k2", m_n98, 0);
    WriteIniInt("Graphics", "k3", m_n9c, 0);
    WriteIniInt("Graphics", "k4", m_nModeB0, 0);
    WriteIniInt("Graphics", "k5", m_nSubModeB8, 0);
    WriteIniInt("Graphics", "k6", m_nc4, 0);
    WriteIniInt("Graphics", "k7", m_ncc, 0);
    WriteIniInt("Graphics", "k8", m_nd0, 0);

    CDeviceSub* pSub = g_pRender->m_pDevice->m_pSub4;
    if (pSub == 0 || pSub->m_b24 == 0) {
        WriteIniInt("Graphics", "k9", GetD4(), 0);
    }

    WriteIniInt("Graphics", "k10", m_n194, 0);

    char szKey[32];
    for (int32_t i = 0; i < 3; ++i) {
        sprintf(szKey, "Slot%d", i);
        WriteIniInt("Graphics", szKey, m_arr198[i], 0);
    }
    for (int32_t i = 0; i < 10; ++i) {
        sprintf(szKey, "Opt%d", i);
        WriteIniInt("Graphics", szKey, m_arr1a4[i], 0);
    }

    if (bWasMode3 != 0) {
        int32_t nSubVal = 3;
        if (m_nModeB0 != 3) {
            m_nSavedSubMode28 = m_nSubModeB8;
            nSubVal = 2;
        }
        m_nSubModeB8 = nSubVal;
        if (m_nModeB0 != 3) {
            m_nSavedMode24 = m_nModeB0;
            m_nModeB0 = 3;
        }
    }
}

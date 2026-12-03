// Function: je_game_00681b70
// Address:  0x00681b70 (557 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T04:38:58.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681b70
/*
 * Notes:
 * CModuleVerifier::VerifyResources (VA 0x00681b70, BioWare_GameLogic.cpp) probes the global resource manager for a module base path derived from the CResRef at +0x3ea, its suffixed variant, and each of the m_nCount330 (+0x330) CExoString entries stored starting at +0x1c.
 * 
 * Header probes: constructs a local CExoString prefix, appends m_resRef3EA.GetCStr() via implicit CExoString conversion and operator+, and calls g_pResManager->CheckExists(sPath). Next appends the file extension suffix via implicit conversion and calls CheckExists again.
 * 
 * Entry loop: iterates i from 2 while i < m_nCount330 + 2, copying each 12-byte CExoString entry from m_aNames[i - 2] (stepping by 0xc from +0x1c). Builds the full probe path with CExoString("a") + sItem + CExoString("b") under SEH unwinding (states 5..9), queries g_pResManager->CheckExists(), and assigns one of two status string literals to sPath based on the boolean result.
 * 
 * Modding relevance: documents the exact resource-existence probe order and object offsets (+0x1c name array, +0x330 entry count, +0x3ea module CResRef) used during module verification.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* szText);
    CExoString(const CExoString& rhs);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString& operator=(const char* szText);
    CExoString operator+(const CExoString& rhs) const;
};

class CResRef {
public:
    uint8_t m_data[0x10];
    const char* GetCStr() const;
};

class CResManager {
public:
    int32_t CheckExists(const CExoString& sPath);
};

extern CResManager* g_pResManager;

class CModuleVerifier {
public:
    uint8_t m_pad000[0x1c];
    CExoString m_aNames[64];    // 0x001c..0x031b
    uint8_t m_pad31C[0x14];
    int32_t m_nCount330;        // 0x0330
    uint8_t m_pad334[0xb6];
    CResRef m_resRef3EA;        // 0x03ea

    void VerifyResources();
};

void CModuleVerifier::VerifyResources() {
    CExoString sPath("prefix/");
    sPath = sPath + m_resRef3EA.GetCStr();
    g_pResManager->CheckExists(sPath);

    sPath = sPath + ".ext";
    g_pResManager->CheckExists(sPath);

    for (int32_t i = 2; i < m_nCount330 + 2; ++i) {
        CExoString sItem(m_aNames[i - 2]);
        if (g_pResManager->CheckExists(CExoString("a") + sItem + CExoString("b"))) {
            sPath = "yes";
        } else {
            sPath = "no";
        }
    }
}

// Function: je_crt_0067db20
// Address:  0x0067db20 (250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:51:36.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0067db20
/*
 * Notes:
 * Initializes a structured resource loader object (likely a GFF/2DA/table resource wrapper) on first demand when m_p0C (+0x0C) is still null. It sets m_n00 (+0x00) to 1 and requests the underlying resource from the global resource manager via Load(&m_sub10, 1). If loading fails, it logs an error using the resource name returned by m_sub10.GetName(), calls Cleanup(), and returns 0. Otherwise it sets a global boolean loading guard, constructs a scoped 12-byte root-key descriptor, invokes Parse(sTemp, 0), clears the global loading guard, and checks whether the parsed container m_p08 (+0x08) has a non-zero root/entry field at +0x2C, logging an error and returning 0 if empty or returning 1 on success. Modders debugging missing or malformed game tables and structured data files can hook the error logger or inspect +0x0C and m_p08+0x2C to diagnose load versus parse failures.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CSub10 {
    int32_t m_n00;
    const char* GetName();
};

struct CSub08 {
    char m_pad0[0x2c];
    int32_t m_n2C;
};

struct CResMgr {
    int32_t Load(CSub10* pSub, int32_t nFlag);
};

struct CTemp12 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CTemp12(const char* sz);
    ~CTemp12();
};

extern CResMgr* g_pResMgr;
extern bool g_bLoading;
extern void __cdecl LogError(const char* szFmt, ...);

struct CLoader {
    int32_t m_n00;
    int32_t m_n04;
    CSub08* m_p08;
    void* m_p0C;
    CSub10 m_sub10;

    void Cleanup();
    void Parse(const CTemp12& rTemp, int32_t nFlag);
    int32_t Initialize();
};

int32_t CLoader::Initialize() {
    if (m_p0C == 0) {
        m_n00 = 1;
        if (!g_pResMgr->Load(&m_sub10, 1)) {
            LogError("Failed to load %s", m_sub10.GetName());
            Cleanup();
            return 0;
        }
        g_bLoading = true;
        {
            CTemp12 sTemp("root");
            Parse(sTemp, 0);
        }
        if (m_p08->m_n2C == 0) {
            g_bLoading = false;
            LogError("Failed to parse %s", m_sub10.GetName());
            return 0;
        }
        g_bLoading = false;
    }
    return 1;
}

// Function: je_crt_0065d690
// Address:  0x0065d690 (1002 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:39:59.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065d690
/*
 * Notes:
 * CExoBaseLocal::InitializeDirectoryAliases (VA 0x0065D690, 1,002 bytes, Engine_Runtime_CRT.cpp) registers Jade Empire's standard filesystem directory aliases in the global CExoBase alias table (g_pExoBase->m_pAliasList at offset +0x0C) and verifies or creates each backing directory on disk during engine startup.
 * 
 * Parameters and key structures:
 * - __thiscall with one unused 4-byte stack argument (ret 0x4); operates through the global g_pExoBase pointer (0x0076C588) and its CExoAliasList* member at +0x0C.
 * - Uses 12-byte CExoStringLocal temporaries (m_sString, m_nBufferLength, m_nAllocTag) constructed from string literals (0x006534B0) and destroyed via ~CExoStringLocal (0x005A1A50).
 * 
 * Algorithm and side effects:
 * 1. Registers the root install alias "HD0" mapped to "" via CExoAliasList::AddAlias (0x0065BA70).
 * 2. For each of six subdirectories, calls the same-TU directory check/creation helper EnsureAliasDirectory (0x0065D4F0) with bIsFullPath=0 and then binds the corresponding uppercase alias:
 *    - "override" (bCreate=false) -> "OVERRIDE4"
 *    - "Logs" (bCreate=true) -> "LOGS"
 *    - "Save" (bCreate=true) -> "SAVE"
 *    - "Scratch" (bCreate=true) -> "SCRATCH"
 *    - "Sound" (bCreate=false) -> "SOUND"
 *    - "Persistent" (bCreate=true) -> "PERSISTENT"
 * 
 * Edge cases and compiler codegen details:
 * - Straight-line zero-branch function with 20 SEH unwind states (0x00..0x13) protecting pairs of CExoStringLocal temporaries across AddAlias and EnsureAliasDirectory calls.
 * - MSVC 7.1 /O2 assigns a custom internal register ABI to the static helper 0x0065D4F0, passing the leading byte flag in CL (xor cl, cl) and pushing sDir and bCreate on the stack with caller cleanup (add esp, 8). The final "PERSISTENT"/"Persistent" temporary pair is placed in distinct stack slots (esp+0x20 / esp+0x2C) rather than reusing esp+0x08 / esp+0x14.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoStringLocal(const char* szStr);
    ~CExoStringLocal();
    const char* CStr() const;
};

class CExoAliasList {
public:
    void AddAlias(const CExoStringLocal& sAlias, const CExoStringLocal& sPath);
};

class CExoBaseLocal {
public:
    int m_nPad00[3];
    CExoAliasList* m_pAliasList;

    void InitializeDirectoryAliases(int nFlags);
};

extern CExoBaseLocal* g_pExoBase;
extern bool ExternalCheckDirectory(const CExoStringLocal& sDir, bool bCreate, int nAccessFlags);
extern int g_nAliasAccessMask;

static __declspec(noinline) bool EnsureAliasDirectory(unsigned char bIsFullPath, const CExoStringLocal& sDir, bool bCreate) {
    int nAccessFlags = g_nAliasAccessMask << bIsFullPath;
    return ExternalCheckDirectory(sDir, bCreate, nAccessFlags);
}

void CExoBaseLocal::InitializeDirectoryAliases(int nFlags) {
    (void)nFlags;
    g_pExoBase->m_pAliasList->AddAlias("HD0", "");

    EnsureAliasDirectory(0, "override", false);
    g_pExoBase->m_pAliasList->AddAlias("OVERRIDE4", "override");

    EnsureAliasDirectory(0, "Logs", true);
    g_pExoBase->m_pAliasList->AddAlias("LOGS", "Logs");

    EnsureAliasDirectory(0, "Save", true);
    g_pExoBase->m_pAliasList->AddAlias("SAVE", "Save");

    EnsureAliasDirectory(0, "Scratch", true);
    g_pExoBase->m_pAliasList->AddAlias("SCRATCH", "Scratch");

    EnsureAliasDirectory(0, "Sound", false);
    g_pExoBase->m_pAliasList->AddAlias("SOUND", "Sound");

    EnsureAliasDirectory(0, "Persistent", true);
    g_pExoBase->m_pAliasList->AddAlias("PERSISTENT", "Persistent");
}

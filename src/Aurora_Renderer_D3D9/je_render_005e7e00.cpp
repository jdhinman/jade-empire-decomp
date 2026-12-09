// Function: je_render_005e7e00
// Address:  0x005e7e00 (200 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:29:47.662Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7e00
/*
 * Notes:
 * Member function CTextureManager::ResolveAlphaTexture(CTextureEntry* pEntry) in the texture/material loader subsystem (0x005e7e00, 200 bytes, __thiscall, 0x44-byte /GS-protected frame).
 * 
 * Role and Algorithm:
 * Automatically checks for a companion "-a" alpha-mask texture when loading a texture whose m_nAlphaState (offset 0xF0) is 0 and this->m_bAutoAlphaEnabled (offset 0x4AC) is non-zero.
 * 1. Takes pEntry->m_szName (64-byte string at offset 0xB0); returns early if null, case-insensitively equal to "NULL" (_stricmp at 0x006b56cc), or ending with an underscore '_' (0x5F).
 * 2. Formats "<name>-a" into a 64-byte stack buffer szAlphaName via sprintf (0x006b2f2b) and queries the global texture lookup callback g_pfnLookupAlphaTexture(szAlphaName, 1) (function pointer at 0x0075ed40).
 * 3. If the companion alpha texture does not exist, stores 0 into pEntry->m_nAlphaState and returns.
 * 4. Otherwise, marks pEntry->m_nAlphaState = 3 and, if pEntry->m_pfnAlphaCallback (member function pointer at offset 0xAC) is non-null, invokes (pEntry->*(pEntry->m_pfnAlphaCallback))(pEntry).
 * 
 * Compiler Codegen Notes:
 * The 64-byte char szAlphaName[64] buffer triggers the /GS security cookie (sub esp, 0x44; __security_check_cookie at 0x006b2a40). Indexing pEntry->m_szName[strlen(szName) - 1] emits cmp BYTE PTR [eax+esi+0xaf], 0x5f and keeps pEntry in esi and szName in edi.
 */

#include <stdio.h>
#include <string.h>

class CTextureEntry;
typedef void (CTextureEntry::*TextureAlphaCallback)(CTextureEntry*);

class CTextureEntry {
public:
    unsigned char m_pad00[0xac];
    TextureAlphaCallback m_pfnAlphaCallback;
    char m_szName[64];
    unsigned char m_nAlphaState;
};

extern int (*g_pfnLookupAlphaTexture)(const char* szName, int bLoad);

class CTextureManager {
public:
    unsigned char m_pad00[0x4ac];
    unsigned char m_bAutoAlphaEnabled;

    void ResolveAlphaTexture(CTextureEntry* pEntry);
};

void CTextureManager::ResolveAlphaTexture(CTextureEntry* pEntry) {
    if (pEntry->m_nAlphaState != 0 || !m_bAutoAlphaEnabled) {
        return;
    }

    char* szName = pEntry->m_szName;
    if (!szName) {
        return;
    }
    if (_stricmp(szName, "NULL") == 0) {
        return;
    }
    if (pEntry->m_szName[strlen(szName) - 1] == '_') {
        return;
    }

    char szAlphaName[64];
    sprintf(szAlphaName, "%s-a", szName);
    if (!g_pfnLookupAlphaTexture(szAlphaName, 1)) {
        pEntry->m_nAlphaState = 0;
        return;
    }

    pEntry->m_nAlphaState = 3;
    if (pEntry->m_pfnAlphaCallback) {
        (pEntry->*(pEntry->m_pfnAlphaCallback))(pEntry);
    }
}

// Function: je_res_0065b4c0
// Address:  0x0065b4c0 (422 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:26:59.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b4c0
/*
 * Notes:
 * CExoFile::ResolveFileName(const CExoString& sFileName, uint16_t nType, int32_t nUnused) resolves an Aurora engine aliased filename (e.g. `OVERRIDE:foo` or `DATA:\bar`) into a full filesystem path, appending the resource type's extension when non-empty.
 * 
 * Parameters & Key Struct Offsets:
 * - sFileName ([esp+0x30]): const CExoString& containing an `<ALIAS>:<name>` path.
 * - nType ([esp+0x34]): uint16_t resource type ID passed to CExoBase::GetResourceExtension(nType).
 * - nUnused ([esp+0x38]): unused third argument (ret 0x10 cleans hidden CExoString return slot + 3 args).
 * - Global g_pExoBase provides CExoDebugInternal* m_pExoDebug at +0x8 and CExoAliasList* m_pAliasList at +0xc.
 * 
 * Algorithm & Side Effects:
 * - Constructs local 12-byte CExoString sResolved and locates `':'` via `nColonPos = sFileName.Find(':')`.
 * - If `nColonPos == 1` (e.g. `C:\...`), asserts in `.\exofile.cpp` line 0x129 ("Remove the hardcoded pathname or suffer Dan Morris's wrath!! PL") and continues.
 * - Else if `nColonPos <= 0`, logs an error in `.\exofile.cpp` line 0x12d ("CExoFile::CExoFile() Filename passed does not contain an alias.") and returns `""`.
 * - Saves `nAliasLen = nColonPos`, and skips an optional leading `'\\'` immediately after `':'`.
 * - If `g_pExoBase->GetResourceExtension(nType).GetLength() != 0`, formats `sResolved` as `"%s%s.%s"` (alias path, filename stem, extension); otherwise formats as `"%s%s"`. Returns sResolved by value.
 * 
 * Codegen Details:
 * - Caching `CExoAliasList* pAliasList = g_pExoBase->m_pAliasList` in both branches places pAliasList in ebp and nAliasLen in ebx, matching all 120/120 instructions and C++ EH return-value destruction flags.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const CExoString& other);
    CExoString(const char* pszText);
    ~CExoString();
    int32_t Find(char cChar) const;
    int32_t GetLength() const;
    const char* CStr() const;
    void Format(const char* pszFormat, ...);
};

class CExoDebugInternal {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
    void LogError(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoAliasList {
public:
    const CExoString& GetAliasPath(const CExoString& sAlias, int32_t nAliasLen);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebugInternal* m_pExoDebug;
    CExoAliasList* m_pAliasList;

    const CExoString& GetResourceExtension(uint16_t nType);
};

extern CExoBase* g_pExoBase;

class CExoFile {
public:
    CExoString ResolveFileName(const CExoString& sFileName, uint16_t nType, int32_t nUnused);
};

CExoString CExoFile::ResolveFileName(const CExoString& sFileName, uint16_t nType, int32_t nUnused) {
    (void)nUnused;
    CExoString sResolved;

    int32_t nColonPos = sFileName.Find(':');
    if (nColonPos == 1) {
        g_pExoBase->m_pExoDebug->Assert(0x129, ".\\exofile.cpp", "Remove the hardcoded pathname or suffer Dan Morris's wrath!! PL");
    } else if (nColonPos <= 0) {
        g_pExoBase->m_pExoDebug->LogError(0x12d, ".\\exofile.cpp", "CExoFile::CExoFile() Filename passed does not contain an alias.");
        return "";
    }

    int32_t nAliasLen = nColonPos;
    if (sFileName.CStr()[nColonPos + 1] == '\\') {
        nColonPos++;
    }

    if (g_pExoBase->GetResourceExtension(nType).GetLength() != 0) {
        CExoAliasList* pAliasList = g_pExoBase->m_pAliasList;
        sResolved.Format("%s%s.%s",
            pAliasList->GetAliasPath(sFileName, nAliasLen).CStr(),
            &sFileName.CStr()[nColonPos + 1],
            g_pExoBase->GetResourceExtension(nType).CStr());
    } else {
        CExoAliasList* pAliasList = g_pExoBase->m_pAliasList;
        sResolved.Format("%s%s",
            pAliasList->GetAliasPath(sFileName, nAliasLen).CStr(),
            &sFileName.CStr()[nColonPos + 1]);
    }

    return sResolved;
}

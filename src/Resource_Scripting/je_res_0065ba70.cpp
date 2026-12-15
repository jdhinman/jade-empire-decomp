// Function: je_res_0065ba70
// Address:  0x0065ba70 (346 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:59:46.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065ba70
/*
 * Notes:
 * Inserts a directory alias entry into the sorted doubly linked list managed by CExoAliasListInternal::Add in the BioWare ExoBase resource/path subsystem.
 * 
 * Parameters & Key Structures:
 * - sAlias (CExoString&): alias name (e.g., "HD0:", "DATA:"), normalized via UpperCase().
 * - sDirectory (CExoString&): target filesystem directory path; ignored if empty ("").
 * - CExoAliasEntry (0x20 bytes): m_sAlias (+0x00, 12-byte CExoString), m_sDirectory (+0x0c, 12-byte CExoString), m_pNext (+0x18), m_pPrev (+0x1c).
 * - CExoAliasListInternal::m_pHead (+0x00): head pointer of the sorted doubly linked list.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if sDirectory == "".
 * 2. Uppercases sAlias into a stack CExoString and walks m_pHead with a boolean flag loop until finding the first entry where m_sAlias > sUpperAlias (or list end), tracking pPrev and pCurr.
 * 3. Allocates a 0x20-byte CExoAliasEntry via operator new, assigns m_sAlias, and ensures m_sDirectory ends with a trailing '\\' (appending a local CExoString("\\") if absent).
 * 4. Splices the new node between pPrev and pCurr, updating m_pHead when inserting at the front.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) uses an SEH frame with 4 unwind states (0: sUpperAlias, 1: operator new, 2: local sSlash, 3: operator+ temporary), keeps sDirectory in ebx, spills pPrev to the dead parameter slot [esp+0x48], and shrink-wraps push/pop ebp around the CStr/GetLength check.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nUnk;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    int operator==(const char* szOther) const;
    int operator>(const CExoString& sOther) const;
    CExoString& operator=(const CExoString& sOther);
    CExoString operator+(const CExoString& sOther) const;
    CExoString UpperCase() const;
    const char* CStr() const;
    int GetLength() const;
};

struct CExoAliasEntry {
    CExoString m_sAlias;
    CExoString m_sDirectory;
    CExoAliasEntry* m_pNext;
    CExoAliasEntry* m_pPrev;

    CExoAliasEntry();
};

class CExoAliasListInternal {
public:
    CExoAliasEntry* m_pHead;

    void Add(CExoString& sAlias, CExoString& sDirectory);
};

void CExoAliasListInternal::Add(CExoString& sAlias, CExoString& sDirectory) {
    if (sDirectory == "") {
        return;
    }

    CExoString sUpperAlias = sAlias.UpperCase();
    CExoAliasEntry* pCurr = m_pHead;
    CExoAliasEntry* pPrev = 0;

    int bFound = 0;
    while (!bFound && pCurr != 0) {
        if (pCurr->m_sAlias > sUpperAlias) {
            bFound = 1;
        } else {
            pPrev = pCurr;
            pCurr = pCurr->m_pNext;
        }
    }

    CExoAliasEntry* pNew = new CExoAliasEntry();
    pNew->m_sAlias = sUpperAlias;

    const char* szDir = sDirectory.CStr();
    if (szDir[sDirectory.GetLength() - 1] != '\\') {
        CExoString sSlash("\\");
        pNew->m_sDirectory = sDirectory + sSlash;
    } else {
        pNew->m_sDirectory = sDirectory;
    }

    if (m_pHead == pCurr) {
        m_pHead = pNew;
    }
    pNew->m_pPrev = pPrev;
    pNew->m_pNext = pCurr;
    if (pPrev != 0) {
        pPrev->m_pNext = pNew;
    }
    if (pCurr != 0) {
        pCurr->m_pPrev = pNew;
    }
}

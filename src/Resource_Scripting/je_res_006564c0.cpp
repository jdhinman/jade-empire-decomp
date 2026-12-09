// Function: je_res_006564c0
// Address:  0x006564c0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:49:01.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006564c0
/*
 * Notes:
 * Loads a resource's raw data and byte size from its matching key-table packed resource file (BIF/ERF) into a `CRes` object, marks it as serviced, and invokes its virtual `OnResourceServiced` callback.
 * 
 * Subsystem & Role:
 * Part of the Aurora Engine Resource Manager (`CExoResMan::ServiceFromResFile`, `.\\exoresman.cpp`). Resolves a resource's key-table ID bitfield against the manager's linked list of mounted key tables and populates the `CRes` payload fields.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CExoResMan*` with `CExoLinkedList<CKeyTableInfo> m_lstKeyTables` at `+0x34` (`GetAtPos` at `0x654b90`, `GetNext` at `0x654bc0`). Each `CKeyTableInfo` has a 28-bit `m_nTableId` bitfield at `+0x44` and `IPackedResFile** m_ppResFile` at `+0x4c`.
 * - `pRes`: `CResObject*` containing:
 *   - `+0x00`: vtable (`+0x14` virtual `OnResourceServiced()`)
 *   - `+0x08`: packed ID (`m_nResIndex : 14`, `m_nTableId : 6`)
 *   - `+0x0c`: `unsigned int m_nFlags` (bit `0x4` = already serviced/loaded)
 *   - `+0x10`: `unsigned int m_nSize`
 *   - `+0x18`: `void* m_pData`
 * - `nUnused`: unused second parameter (`ret 0x8`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` if `pRes` is NULL.
 * 2. If `pRes->m_nFlags & 4`, logs a warning via `g_pExoBase->m_pDebug->LogWarning(0x11f0, ".\\exoresman.cpp", 0)` (`0x5a3290`) and returns `0`.
 * 3. Walks `m_lstKeyTables` from `m_pHead`: upon finding a non-NULL `CKeyTableInfo` whose 28-bit `m_nTableId` equals `pRes->m_nTableId`, reads `pRes->m_pData` (vtable `+0x14`) and `pRes->m_nSize` (vtable `+0x3c`) for `pRes->m_nResIndex`, sets bit `0x4` in `m_nFlags`, and returns `pRes->OnResourceServiced()`.
 * 4. Returns `0` if the list is empty or no matching key table is found.
 * 
 * Edge Cases & Invariants:
 * - Guarding `m_nFlags & 4` prevents double-loading an already-serviced resource.
 * 
 * Compiler Codegen:
 * MSVC 7.1 compiles the 6-bit vs 28-bit bitfield equality test into `shr ecx, 0xe; and ecx, 0x3f; xor ecx, [edi+0x44]; test ecx, 0xfffffff; je`, and reuses the `pRes` argument stack slot (`[esp+0x10]`) for the list iterator `pPos`.
 */

struct CExoDebugLogger {
    void LogWarning(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoDebugLogger* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct IPackedResFile {
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual void* ReadResourceData(unsigned int nResIndex) = 0;
    virtual void V18() = 0; virtual void V1C() = 0; virtual void V20() = 0; virtual void V24() = 0;
    virtual void V28() = 0; virtual void V2C() = 0; virtual void V30() = 0; virtual void V34() = 0;
    virtual void V38() = 0;
    virtual unsigned int GetResourceSize(unsigned int nResIndex) = 0;
};

struct CKeyTableInfo {
    unsigned char m_pad00[0x44];
    unsigned int m_nTableId : 28;
    unsigned char m_pad48[0x4];
    IPackedResFile** m_ppResFile;
};

struct CExoLinkedListPos;

class CKeyTableLinkedList {
public:
    CExoLinkedListPos* m_pHead;

    CKeyTableInfo* GetAtPos(CExoLinkedListPos* pPos);
    CKeyTableInfo* GetNext(CExoLinkedListPos*& rpPos);
};

class CResObject {
public:
    virtual void V00() = 0;
    virtual void V04() = 0;
    virtual void V08() = 0;
    virtual void V0C() = 0;
    virtual void V10() = 0;
    virtual int OnResourceServiced() = 0;

    unsigned char m_pad04[0x4];
    unsigned int m_nResIndex : 14;
    unsigned int m_nTableId : 6;
    unsigned int m_nFlags;
    unsigned int m_nSize;
    unsigned char m_pad14[0x4];
    void* m_pData;
};

class CExoResMan {
public:
    unsigned char m_pad00[0x34];
    CKeyTableLinkedList m_lstKeyTables;

    int ServiceFromResFile(CResObject* pRes, int nUnused);
};

int CExoResMan::ServiceFromResFile(CResObject* pRes, int nUnused) {
    if (!pRes) {
        return 0;
    }

    if (pRes->m_nFlags & 4) {
        g_pExoBase->m_pDebug->LogWarning(0x11f0, ".\\exoresman.cpp", 0);
        return 0;
    }

    CExoLinkedListPos* pPos = m_lstKeyTables.m_pHead;
    if (pPos) {
        CKeyTableInfo* pKeyTable = m_lstKeyTables.GetAtPos(pPos);
        while (pPos) {
            if (pKeyTable && pKeyTable->m_nTableId == pRes->m_nTableId) {
                unsigned int nResIndex = pRes->m_nResIndex;
                pRes->m_pData = (*pKeyTable->m_ppResFile)->ReadResourceData(nResIndex);
                pRes->m_nSize = (*pKeyTable->m_ppResFile)->GetResourceSize(nResIndex);
                pRes->m_nFlags |= 4;
                return pRes->OnResourceServiced();
            }
            pKeyTable = m_lstKeyTables.GetNext(pPos);
        }
    }

    return 0;
}

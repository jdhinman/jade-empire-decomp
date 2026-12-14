// Function: je_crt_004a90c0
// Address:  0x004a90c0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:35:48.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a90c0
/*
 * Notes:
 * Subsystem & Role:
 * Secondary entry name accessor in Engine_Runtime_CRT.cpp. Sibling to the primary entry name getter on the same entity class, resolving the secondary entry index at offset +0x510 against the owner's embedded entry table, copying the C-string into the shared static/global CExoString buffer, and returning a const reference.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the entity object.
 *   - Offset +0x3cc (`COwnerObject* m_pOwner`): Pointer to the owning container/data object.
 *   - Offset +0x510 (`int m_nSecondaryEntryIndex`): Zero-based secondary table entry index.
 * - `COwnerObject` at offset +0xa0 (`CEntryTable m_EntryTable`): Embedded subobject storing a 24-byte-stride entry array with a bounds-checked lookup method returning `const char*` (or `NULL` when out of range).
 * - Global `CExoString g_sTempEntryName`: Shared temporary `CExoString` buffer reused across entry name queries to avoid per-call allocation.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_nSecondaryEntryIndex` (`[ecx+0x510]`) and `m_pOwner` (`[ecx+0x3cc]`).
 * 2. Calls `m_pOwner->m_EntryTable.GetEntryName(m_nSecondaryEntryIndex)` (`add ecx, 0xa0; call`).
 * 3. Assigns the returned `const char*` into `g_sTempEntryName` via `CExoString::operator=(const char*)`, which handles `NULL` safely.
 * 4. Returns a reference to `g_sTempEntryName`.
 * 
 * Edge Cases & Codegen Details:
 * - Callers must copy the returned `CExoString` if persistence across subsequent name lookups is required, since the returned reference aliases the shared global buffer.
 * - MSVC 7.1 (/O2) compiles this with zero stack frame and no callee-saved registers, loading both fields before overwriting `ecx` and returning `&g_sTempEntryName` in `eax`.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString& operator=(const char* pString);
};

struct CEntryTable {
    unsigned char m_pad00[0x18];
    const char* GetEntryName(int nIndex);
};

struct COwnerObject {
    unsigned char m_pad00[0xa0];
    CEntryTable m_EntryTable;
};

class CGameEntity {
public:
    unsigned char m_pad00[0x3cc];
    COwnerObject* m_pOwner;
    unsigned char m_pad3d0[0x140];
    int m_nSecondaryEntryIndex;

    const CExoString& GetSecondaryEntryName();
};

extern CExoString g_sTempEntryName;

const CExoString& CGameEntity::GetSecondaryEntryName() {
    g_sTempEntryName = m_pOwner->m_EntryTable.GetEntryName(m_nSecondaryEntryIndex);
    return g_sTempEntryName;
}

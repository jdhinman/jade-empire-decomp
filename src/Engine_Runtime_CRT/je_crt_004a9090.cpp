// Function: je_crt_004a9090
// Address:  0x004a9090 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:35:00.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004a9090
/*
 * Notes:
 * Subsystem & Role:
 * Entity/entry name accessor in Engine_Runtime_CRT.cpp. Resolves an entity's current entry index against a table embedded in its owning object, copies the resulting C-string into a shared static/global CExoString buffer, and returns a reference to that CExoString.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the entity object.
 *   - Offset +0x28c (`int m_nEntryIndex`): Current zero-based table entry index.
 *   - Offset +0x3cc (`COwnerObject* m_pOwner`): Pointer to the owning container/data object.
 * - `COwnerObject` at offset +0xa0 (`CEntryTable m_EntryTable`): Embedded subobject storing a 24-byte-stride entry array with a bounds-checked lookup method returning `const char*` (or `NULL` if out of range).
 * - Global `CExoString g_sTempEntryName`: Shared temporary `CExoString` used to return a reference without heap-allocating a new object per call.
 * 
 * Algorithm & Side Effects:
 * 1. Reads `m_nEntryIndex` (`[ecx+0x28c]`) and `m_pOwner` (`[ecx+0x3cc]`).
 * 2. Calls `m_pOwner->m_EntryTable.GetEntryName(m_nEntryIndex)` (`add ecx, 0xa0; call`).
 * 3. Assigns the returned `const char*` into `g_sTempEntryName` via `CExoString::operator=(const char*)` (which safely handles `NULL` pointers by clearing/preserving length 0).
 * 4. Returns a reference to `g_sTempEntryName`.
 * 
 * Edge Cases & Codegen Details:
 * - Because the returned reference aliases a shared global `CExoString`, callers must copy the value if it needs to outlive subsequent calls.
 * - MSVC 7.1 (/O2) requires zero stack frame or callee-saved registers, loading both members before clobbering `ecx` and reloading the global address into `eax` for the return value.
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
    unsigned char m_pad00[0x28c];
    int m_nEntryIndex;
    unsigned char m_pad290[0x13c];
    COwnerObject* m_pOwner;

    const CExoString& GetCurrentEntryName();
};

extern CExoString g_sTempEntryName;

const CExoString& CGameEntity::GetCurrentEntryName() {
    g_sTempEntryName = m_pOwner->m_EntryTable.GetEntryName(m_nEntryIndex);
    return g_sTempEntryName;
}

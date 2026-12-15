// Function: je_crt_00580a80
// Address:  0x00580a80 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:18:26.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580a80
/*
 * Notes:
 * Adds a removed journal entry to the removed-entries list box in the BioWare Aurora journal UI panel (CGuiJournalPanel::AddRemovedEntry, __thiscall, 1 stack arg, ret 0x4).
 * 
 * Parameters & key offsets:
 * - this (ECX): CGuiJournalPanel instance; m_removedListBox sits at offset 0x1400 (associated with the "LBRemoved" / "lRemoved" controls).
 * - nEntryIndex ([esp+0x38]): 0-based index into the entry 2DA table.
 * - g_pExoBase (0x76c924) -> m_pTlkTable (offset 0xbc): global talk-table singleton used for localized string lookup.
 * - CExoString (12 bytes: m_sString, m_nBufferLength, m_nAllocId) with non-trivial copy constructor and destructor.
 * 
 * Algorithm & side effects:
 * 1. Looks up the entry's STRREF_NAME integer via GetEntryNameStrRef(nEntryIndex).
 * 2. Fetches the entry's ICON string via GetEntryIcon(nEntryIndex) into local sIcon.
 * 3. Loads CTlkTable* pTlkTable = g_pExoBase->m_pTlkTable and resolves the localized name via GetSimpleString(nStrRef, 1, 0) into local sName.
 * 4. Copies sName and sIcon by value onto the stack and calls AddEntryToList(sName, sIcon, &m_removedListBox), then destroys sName and sIcon in reverse order.
 * 
 * Codegen: Local frame is 0x1c bytes under MSVC 7.1 /EHsc (SEH states 0 -> 1 -> 2 -> 1 -> 0 -> -1). Caching pTlkTable in a local pointer causes MSVC to load ECX before pushing GetSimpleString arguments, matching the exact register scheduling.
 */

class CExoString {
public:
    CExoString(const CExoString& other);
    ~CExoString();

    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;
};

class CTlkTable {
public:
    CExoString GetSimpleString(int nStrRef, int bGender, int bAllowEmpty);
};

class CExoBase {
public:
    unsigned char m_pad00[0xbc];
    CTlkTable* m_pTlkTable;
};

extern CExoBase* g_pExoBase;

class CGuiJournalPanel {
public:
    int GetEntryNameStrRef(int nEntryIndex);
    CExoString GetEntryIcon(int nEntryIndex);
    void AddEntryToList(CExoString sName, CExoString sIcon, void* pListControl);

    void AddRemovedEntry(int nEntryIndex);

    unsigned char m_pad00[0x1400];
    int m_removedListBox;
};

void CGuiJournalPanel::AddRemovedEntry(int nEntryIndex) {
    int nStrRef = GetEntryNameStrRef(nEntryIndex);
    CExoString sIcon = GetEntryIcon(nEntryIndex);
    CTlkTable* pTlkTable = g_pExoBase->m_pTlkTable;
    CExoString sName = pTlkTable->GetSimpleString(nStrRef, 1, 0);
    AddEntryToList(sName, sIcon, &m_removedListBox);
}

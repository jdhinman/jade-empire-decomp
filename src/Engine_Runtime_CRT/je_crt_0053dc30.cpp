// Function: je_crt_0053dc30
// Address:  0x0053dc30 (1024 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:02:49.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053dc30
/*
 * Notes:
 * Subsystem: Character Selection UI (cpanelcharselect.cpp — CPanelCharSelect::LoadPlayersTable).
 * Role: Parses the `players.2da` (or demo build `jdk_players.2da`) character roster table and populates `CPanelCharSelect::m_arrEntries` (offset +0x40e4) with newly allocated 0x78-byte `CCharSelectEntry` records for each playable protagonist.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPanelCharSelect*`, passed in ECX): stores the dynamic `CAuroraArray<CCharSelectEntry*>` list `m_arrEntries` at +0x40e4 (`m_nCount`, `m_nAllocated`, `m_pData`).
 * - Globals: `g_bDemoBuild` (0x76c590) selects `"jdk_players"` vs `"players"`; `g_bIncludeExtraPlayers` (0x76c598) enables rows with availability code `2` (e.g., Special Edition / bonus characters like Monk Zeng); `g_p2DAManager` (0x76c928) provides `appearances.2da` at table index 3; `g_pClientApp->m_pRules->m_pStyleTable` (0x76c924 -> +0xac -> +0xc) resolves martial style StrRefs from its 188-byte (`0xbc`) `CStyleEntry` array (`m_pStyles` at +0x4c, `m_nNumStyles` at +0x50).
 * - `CCharSelectEntry` (0x78 bytes): `m_sName` (+0x00), `m_sModel` (+0x0c), `m_nAppearanceId` (+0x18), `m_nGender` (+0x1c), `m_nCol2` (+0x20), `m_nCol11` (+0x24), `m_nStyle1NameStrRef` (+0x28), `m_nStyle1Id` (+0x2c), `m_nStyle2NameStrRef` (+0x30), `m_nStyle2Id` (+0x34), core attributes `m_nBody`..`m_nIntimidate` (+0x38..+0x4c), `m_nAvailability` (+0x50), `m_sPortrait` (+0x54), `m_sBioTag` (+0x60), `m_nBioStrRef` (+0x6c), `m_nExtraFlag` (+0x70), `m_nRowIndex` (+0x74).
 * 
 * Algorithm & Side Effects:
 * 1. Allocates and loads `C2DA` for `"jdk_players"` or `"players"` (0x84 bytes, SEH states 0 and 1).
 * 2. Fetches `appearances.2da` (`(*m_pTables)[3]`, asserting line 0x72b in `exobase.h`) and queries row count via `m_table.GetNumRows()`.
 * 3. For each row whose column 13 equals `1`, or equals `2` when `g_bIncludeExtraPlayers` is non-zero: allocates `CCharSelectEntry` (SEH state 2), records row index `i`, reads appearance ID (col 1) and resolves display name/model strings (cols 1 and 25 of `appearances.2da`), reads stats/portrait/bio columns, resolves primary and secondary starting styles (cols 3 and 4) against `CStyleTable` (defaulting to StrRef `0x8b54` and ID `-1` if missing), and appends the pointer via `m_arrEntries.Add` (asserting line 0x77c).
 * 4. Unloads and deletes the temporary `C2DA`.
 * 
 * Compiler Codegen Notes:
 * Compiled under `/G7` (shift-add `* 0xbc` sequence and `add ..., 1`). Defining `CAuroraArray::Allocate` as same-TU `__declspec(noinline)` unlocks intra-TU mod/ref optimization for `m_nCount++`, and checking `CStyleTable::GetStyle` with an `if`-based bounds test inside the ternary preserves the exact `ebp/edx/ecx` coloring and duplicate bounds guard.
 */

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;
};

struct CResRef
{
    unsigned int m_nData[4];
    CResRef(const char* pName);
};

struct CExoDebug
{
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

struct CAppGlobals
{
    int m_pad00[2];
    CExoDebug* m_pDebug;
};

extern CAppGlobals* g_pAppGlobals;

struct C2DATable
{
    virtual void DtorStub0();
    virtual void DtorStub1();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

struct C2DA
{
    int m_pad04[6];
    C2DATable m_table;
    int m_pad20[25];

    virtual ~C2DA();
    C2DA(CResRef resRef, int bFlag);
    void Load2DArray();
    void Unload2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

struct C2DATableList
{
    int m_nVtblOrPad;
    int m_nCount;
    int m_nAllocated;
    C2DA** m_pData;

    C2DA* operator[](int nIndex)
    {
        if (nIndex >= m_nCount)
        {
            g_pAppGlobals->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct C2DAManager
{
    C2DATableList* m_pTables;
};

extern C2DAManager* g_p2DAManager;
extern int g_bDemoBuild;
extern int g_bIncludeExtraPlayers;

struct CStyleEntry
{
    int m_nId;
    int m_nNameStrRef;
    int m_pad08[45];
};

struct CStyleTable
{
    int m_pad00[19];
    CStyleEntry* m_pStyles;
    unsigned int m_nNumStyles;

    CStyleEntry* GetStyle(unsigned int nStyleId)
    {
        if (nStyleId < m_nNumStyles)
        {
            return &m_pStyles[nStyleId];
        }
        return 0;
    }
};

struct CRules
{
    int m_pad00[3];
    CStyleTable* m_pStyleTable;
};

struct CClientApp
{
    int m_pad00[43];
    CRules* m_pRules;
};

extern CClientApp* g_pClientApp;

struct CCharSelectEntry
{
    CExoString m_sName;
    CExoString m_sModel;
    int m_nAppearanceId;
    unsigned char m_nGender;
    unsigned char m_pad1d[3];
    int m_nCol2;
    int m_nCol11;
    int m_nStyle1NameStrRef;
    int m_nStyle1Id;
    int m_nStyle2NameStrRef;
    int m_nStyle2Id;
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
    int m_nCharm;
    int m_nIntuition;
    int m_nIntimidate;
    int m_nAvailability;
    CExoString m_sPortrait;
    CExoString m_sBioTag;
    int m_nBioStrRef;
    int m_nExtraFlag;
    int m_nRowIndex;

    CCharSelectEntry();
};

template <typename T>
struct CAuroraArray
{
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    __declspec(noinline) void Allocate(int nNewSize)
    {
        if (nNewSize <= 0)
        {
            g_pAppGlobals->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
        }
        T* pNew = new T[nNewSize];
        for (int i = 0; i < m_nCount; ++i)
        {
            pNew[i] = m_pData[i];
        }
        delete[] m_pData;
        m_pData = pNew;
        m_nAllocated = nNewSize;
    }

    void Add(T item)
    {
        if (m_nCount > m_nAllocated)
        {
            g_pAppGlobals->m_pDebug->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nCount == m_nAllocated)
        {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pData[m_nCount] = item;
        m_nCount++;
    }
};

class CPanelCharSelect
{
public:
    int m_pad00[4153];
    CAuroraArray<CCharSelectEntry*> m_arrEntries;

    void LoadPlayersTable();
};

void CPanelCharSelect::LoadPlayersTable()
{
    C2DA* pPlayers2DA;
    if (g_bDemoBuild != 0)
    {
        pPlayers2DA = new C2DA("jdk_players", 0);
    }
    else
    {
        pPlayers2DA = new C2DA("players", 0);
    }

    pPlayers2DA->Load2DArray();

    C2DA* pAppearances2DA = (*g_p2DAManager->m_pTables)[3];
    int nNumRows = pPlayers2DA->m_table.GetNumRows();

    for (int i = 0; i < nNumRows; ++i)
    {
        int nAvailable;
        pPlayers2DA->GetINTEntry(i, 13, &nAvailable);
        if (nAvailable != 1 && (g_bIncludeExtraPlayers == 0 || nAvailable != 2))
        {
            continue;
        }

        CCharSelectEntry* pEntry = new CCharSelectEntry();
        pEntry->m_nRowIndex = i;

        int nAppearanceId;
        pEntry->m_nAppearanceId = pPlayers2DA->GetINTEntry(i, 1, &nAppearanceId) ? nAppearanceId : 0;

        pAppearances2DA->m_table.GetCExoStringEntry(pEntry->m_nAppearanceId, 1, &pEntry->m_sName);
        pAppearances2DA->m_table.GetCExoStringEntry(pEntry->m_nAppearanceId, 25, &pEntry->m_sModel);

        pPlayers2DA->GetINTEntry(i, 2, &pEntry->m_nCol2);
        pPlayers2DA->GetINTEntry(i, 11, &pEntry->m_nCol11);

        int nGender;
        pPlayers2DA->GetINTEntry(i, 12, &nGender);
        pEntry->m_nGender = (unsigned char)nGender;

        pPlayers2DA->GetINTEntry(i, 5, &pEntry->m_nBody);
        pPlayers2DA->GetINTEntry(i, 6, &pEntry->m_nSpirit);
        pPlayers2DA->GetINTEntry(i, 7, &pEntry->m_nMind);
        pPlayers2DA->GetINTEntry(i, 8, &pEntry->m_nCharm);
        pPlayers2DA->GetINTEntry(i, 9, &pEntry->m_nIntuition);
        pPlayers2DA->GetINTEntry(i, 10, &pEntry->m_nIntimidate);
        pPlayers2DA->GetINTEntry(i, 13, &pEntry->m_nAvailability);

        pPlayers2DA->m_table.GetCExoStringEntry(i, 14, &pEntry->m_sPortrait);
        pPlayers2DA->m_table.GetCExoStringEntry(i, 15, &pEntry->m_sBioTag);

        pPlayers2DA->GetINTEntry(i, 16, &pEntry->m_nBioStrRef);

        int nExtraFlag;
        pEntry->m_nExtraFlag = pPlayers2DA->GetINTEntry(i, 17, &nExtraFlag) ? nExtraFlag : 0;

        int nStyleId;
        if (pPlayers2DA->GetINTEntry(i, 3, &nStyleId))
        {
            CStyleTable* pStyleTable = g_pClientApp->m_pRules->m_pStyleTable;
            pEntry->m_nStyle1NameStrRef = pStyleTable->GetStyle(nStyleId) ? g_pClientApp->m_pRules->m_pStyleTable->GetStyle(nStyleId)->m_nNameStrRef : 0;
            pEntry->m_nStyle1Id = nStyleId;
        }
        else
        {
            pEntry->m_nStyle1NameStrRef = 0x8b54;
            pEntry->m_nStyle1Id = -1;
        }

        if (pPlayers2DA->GetINTEntry(i, 4, &nStyleId))
        {
            CStyleTable* pStyleTable = g_pClientApp->m_pRules->m_pStyleTable;
            pEntry->m_nStyle2NameStrRef = pStyleTable->GetStyle(nStyleId) ? g_pClientApp->m_pRules->m_pStyleTable->GetStyle(nStyleId)->m_nNameStrRef : 0;
            pEntry->m_nStyle2Id = nStyleId;
        }
        else
        {
            pEntry->m_nStyle2NameStrRef = 0x8b54;
            pEntry->m_nStyle2Id = -1;
        }

        m_arrEntries.Add(pEntry);
    }

    pPlayers2DA->Unload2DArray();
    if (pPlayers2DA != 0)
    {
        delete pPlayers2DA;
    }
}

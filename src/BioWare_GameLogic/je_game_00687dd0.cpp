// Function: je_game_00687dd0
// Address:  0x00687dd0 (345 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:56:42.539Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687dd0
/*
 * Notes:
 * CVectorTable::Load (VA 0x00687DD0, 345 bytes) loads a 3-column 2DA table of 12-byte entries (3 floats/values per row) into a dynamically allocated array on a CVectorTable object.
 * 
 * Parameters and object layout:
 * - this (ECX): CVectorTable:
 *   - +0x00: CResRef m_cResRef (16-byte resource reference of the loaded 2DA)
 *   - +0x10: CTableEntry* m_pEntries (heap array of 12-byte 3-component entries)
 *   - +0x14: int32_t m_nNumRows (number of rows allocated)
 * - Stack arg (ret 0x10): CResRef cResRef passed by value (16 bytes).
 * 
 * Algorithm and side effects:
 * 1. Allocates a 0x84-byte C2DA instance via operator new + C2DA::C2DA(cResRef, 0) (guarded by EH state 0). Returns false if allocation fails or C2DA::Load2DArray() returns 0 (note: p2DA is leaked on Load2DArray failure or m_pEntries allocation failure, matching original behavior).
 * 2. Queries row count via virtual slot 2 (+0x08) on p2DA->m_resHelper (at p2DA + 0x1C), stores it in m_nNumRows, and allocates new CTableEntry[nNumRows] (nNumRows * 12 bytes). Returns false if allocation fails.
 * 3. Assigns m_cResRef = cResRef (CResRef::operator= returns a 16-byte CResRef by value into [esp+0x18]).
 * 4. Iterates rows 0..GetNumRows()-1: caches CTableEntry* pEntry = &m_pEntries[i] and reads columns 0, 1, and 2 via C2DA::GetFloatEntry, short-circuiting if column 0 or 1 fails.
 * 5. Deletes p2DA via its virtual deleting destructor and returns true.
 * 
 * Codegen note: Splitting the p2DA null check and Load2DArray() check into separate if statements keeps the shared return-false epilogue inline at L58, and caching pEntry in ESI spills this to [esp+0x14] and the byte stride to [esp+0x10], yielding the exact 0x18-byte local frame and 124/124 match.
 */

class CResRef {
public:
    CResRef operator=(const CResRef& rhs);

    char m_resRef[16];
};

class CRes2DAHelper {
public:
    virtual ~CRes2DAHelper();
    virtual void Unused1();
    virtual int32_t GetNumRows();
};

class C2DA {
public:
    C2DA(CResRef cResRef, int32_t bAutoRequest);
    virtual ~C2DA();

    int32_t Load2DArray();
    int32_t GetFloatEntry(int32_t nRow, int32_t nCol, float* pValue);

    unsigned char m_pad04[0x18];
    CRes2DAHelper m_resHelper;
    unsigned char m_pad20[0x64];
};

struct CTableEntry {
    float x;
    float y;
    float z;
};

class CVectorTable {
public:
    bool Load(CResRef cResRef);

    CResRef m_cResRef;
    CTableEntry* m_pEntries;
    int32_t m_nNumRows;
};

bool CVectorTable::Load(CResRef cResRef) {
    C2DA* p2DA = new C2DA(cResRef, 0);
    if (!p2DA) {
        return false;
    }
    if (!p2DA->Load2DArray()) {
        return false;
    }

    int32_t nNumRows = p2DA->m_resHelper.GetNumRows();
    m_nNumRows = nNumRows;
    m_pEntries = new CTableEntry[nNumRows];
    if (!m_pEntries) {
        return false;
    }

    m_cResRef = cResRef;

    for (int32_t i = 0; i < p2DA->m_resHelper.GetNumRows(); ++i) {
        CTableEntry* pEntry = &m_pEntries[i];
        if (p2DA->GetFloatEntry(i, 0, &pEntry->x) &&
            p2DA->GetFloatEntry(i, 1, &pEntry->y)) {
            p2DA->GetFloatEntry(i, 2, &pEntry->z);
        }
    }

    delete p2DA;
    return true;
}

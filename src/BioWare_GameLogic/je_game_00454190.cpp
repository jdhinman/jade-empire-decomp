// Function: je_game_00454190
// Address:  0x00454190 (381 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:40:21.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00454190
/*
 * Notes:
 * CDyingTypeTable::Load() loads the `dyingType.2da` 2D array resource into memory and populates a heap-allocated array of 24-byte `SDyingTypeEntry` records used by Jade Empire's combat/death-handling game logic.
 * 
 * Struct Layout:
 * - `CDyingTypeTable` (`this` in ECX/EDI): `int m_nNumEntries` at +0x00 and `SDyingTypeEntry* m_pEntries` at +0x04.
 * - `SDyingTypeEntry` (0x18 = 24 bytes): six consecutive 32-bit integer columns (`m_nField0`..`m_nField5`, corresponding to 2DA columns 1..6).
 * - `C2DA` (0x84 bytes): virtual destructor at vtable +0x00, embedded `C2DARowTable` at +0x1c with `GetNumRows()` at vtable +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates a temporary `C2DA` object (`new C2DA()`), constructs a 16-byte `CResRef("dyingType")`, binds it via `SetResRef(resRef, 0)`, and loads the table via `Load2DArray()`.
 * 2. Queries row count via `m_RowTable.GetNumRows()`, stores it in `m_nNumEntries`, and allocates `new SDyingTypeEntry[m_nNumEntries]` (size `m_nNumEntries * 24`).
 * 3. For each row `0 .. m_nNumEntries - 1`, reads columns 1 through 6 via `C2DA::GetINTEntry(i, col, &val)`, storing `val` on success or `0` on failure (`bOk ? val : 0`).
 * 4. Destroys the temporary `C2DA` via `delete p2DA` (virtual scalar deleting destructor with flag 1).
 * 
 * Codegen Notes:
 * Storing each `GetINTEntry` result in a local `int bOk` before the ternary (`neg eax; sbb eax, eax; and eax, [esp+0x10..0x24]`) resolves the MSVC 7.1 `/O2 /G7` callee-saved register tie between `ebx` (zero / row byte offset) and `ebp` (`p2DA`), matching all 133 instructions and the 0x28-byte SEH frame with zero diffs.
 */

struct CResRef {
    unsigned int m_nData[4];
    CResRef(const char* szName);
};

class C2DARowTable {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual int GetNumRows();
};

class C2DA {
public:
    virtual ~C2DA();
    C2DA();

    void SetResRef(const CResRef& resRef, int bFlag);
    void Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pValue);

    unsigned char m_pad04[0x18];
    C2DARowTable m_RowTable;       // +0x1c
    unsigned char m_pad20[0x64];   // total size = 0x84
};

struct SDyingTypeEntry {
    int m_nField0;
    int m_nField1;
    int m_nField2;
    int m_nField3;
    int m_nField4;
    int m_nField5;
};

class CDyingTypeTable {
public:
    int m_nNumEntries;             // +0x00
    SDyingTypeEntry* m_pEntries;   // +0x04

    void Load();
};

void CDyingTypeTable::Load() {
    C2DA* p2DA = new C2DA();
    CResRef resRef("dyingType");
    p2DA->SetResRef(resRef, 0);
    p2DA->Load2DArray();

    m_nNumEntries = p2DA->m_RowTable.GetNumRows();
    m_pEntries = new SDyingTypeEntry[m_nNumEntries];

    for (int i = 0; i < m_nNumEntries; ++i) {
        int nVal0, nVal1, nVal2, nVal3, nVal4, nVal5;
        int bOk0 = p2DA->GetINTEntry(i, 1, &nVal0);
        m_pEntries[i].m_nField0 = bOk0 ? nVal0 : 0;
        int bOk1 = p2DA->GetINTEntry(i, 2, &nVal1);
        m_pEntries[i].m_nField1 = bOk1 ? nVal1 : 0;
        int bOk2 = p2DA->GetINTEntry(i, 3, &nVal2);
        m_pEntries[i].m_nField2 = bOk2 ? nVal2 : 0;
        int bOk3 = p2DA->GetINTEntry(i, 4, &nVal3);
        m_pEntries[i].m_nField3 = bOk3 ? nVal3 : 0;
        int bOk4 = p2DA->GetINTEntry(i, 5, &nVal4);
        m_pEntries[i].m_nField4 = bOk4 ? nVal4 : 0;
        int bOk5 = p2DA->GetINTEntry(i, 6, &nVal5);
        m_pEntries[i].m_nField5 = bOk5 ? nVal5 : 0;
    }

    delete p2DA;
}

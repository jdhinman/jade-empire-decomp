// Function: je_game_00668d90
// Address:  0x00668d90 (1250 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:48.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668d90
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall 2DA table loader (VA 0x00668D90, 1250 bytes, 0 stack args, local frame 0xA0) that populates a dynamically allocated array of 48-byte (0x30) records stored on the owner object at +0x440 (m_pTable), with row count at +0x444 (m_nTableCount) and a status/index field cleared to 0 at +0x448. If m_pTable is already non-null, it frees the existing buffer via operator delete[] and zeroes m_nTableCount. It then allocates a 0x84-byte C2DA instance via operator new, passing a 16-byte BioResRef constructed in-place by value via implicit const char* conversion and flag 0 (protected by SEH tryLevel 0). If allocation succeeds and Load2DArray() returns non-zero, it reads the row count via virtual slot +0x08 on the embedded sub-object at C2DA+0x1C; when non-zero, it allocates m_nTableCount * 0x30 bytes for m_pTable. For each row, it reads 12 columns (4 integers at record offsets +0x00, +0x04, +0x14, +0x1C via GetINTEntry, and 8 floats at +0x08, +0x0C, +0x10, +0x18, +0x20, +0x24, +0x28, +0x2C via GetFLOATEntry using x87 fld/fstp), constructing and destroying a temporary 12-byte BioString per lookup (SEH tryLevels 1..12). Finally it zeroes +0x448, calls Unload2DArray(), and deletes the C2DA via virtual destructor slot +0x00. Edge case: if Load2DArray() fails (returns 0), the function returns immediately without calling Unload2DArray() or deleting the allocated C2DA.
 */

#include "je_common.h"

struct BioString {
    char *m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    BioString(const char *sz);
    ~BioString();
};

struct BioResRef {
    char m_szResRef[16];
    BioResRef(const char *sz);
};

struct C2DARowInterface {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual int32_t GetNumRows();
};

struct C2DA {
    virtual ~C2DA();
    uint8_t m_pad04[0x18];
    C2DARowInterface m_rows;
    uint8_t m_pad20[0x64];

    C2DA(BioResRef resRef, int32_t bThreadSafe);
    int32_t Load2DArray();
    void Unload2DArray();
    int32_t GetINTEntry(int32_t nRow, const BioString &sCol, int32_t *pVal);
    int32_t GetFLOATEntry(int32_t nRow, const BioString &sCol, float *pVal);
};

struct TableEntry {
    int32_t m_nField00;
    int32_t m_nField04;
    float m_fField08;
    float m_fField0C;
    float m_fField10;
    int32_t m_nField14;
    float m_fField18;
    int32_t m_nField1C;
    float m_fField20;
    float m_fField24;
    float m_fField28;
    float m_fField2C;
};

struct GameLogicManager {
    uint8_t m_pad000[0x440];
    TableEntry *m_pTable;
    int32_t m_nTableCount;
    int32_t m_nField448;

    void sub_00668d90();
};

void GameLogicManager::sub_00668d90() {
    int32_t nVal = 0;
    float fVal = 0.0f;

    if (m_pTable != 0) {
        delete[] m_pTable;
        m_nTableCount = 0;
    }

    C2DA *p2DA = new C2DA("table", 0);
    if (p2DA != 0 && p2DA->Load2DArray()) {
        m_nTableCount = p2DA->m_rows.GetNumRows();
        if (m_nTableCount != 0) {
            m_pTable = new TableEntry[m_nTableCount];
        }
        for (int32_t i = 0; i < m_nTableCount; ++i) {
            p2DA->GetINTEntry(i, "c0", &nVal);
            m_pTable[i].m_nField00 = nVal;
            p2DA->GetINTEntry(i, "c1", &nVal);
            m_pTable[i].m_nField04 = nVal;
            p2DA->GetFLOATEntry(i, "c2", &fVal);
            m_pTable[i].m_fField08 = fVal;
            p2DA->GetFLOATEntry(i, "c3", &fVal);
            m_pTable[i].m_fField0C = fVal;
            p2DA->GetFLOATEntry(i, "c4", &fVal);
            m_pTable[i].m_fField10 = fVal;
            p2DA->GetINTEntry(i, "c5", &nVal);
            m_pTable[i].m_nField14 = nVal;
            p2DA->GetFLOATEntry(i, "c6", &fVal);
            m_pTable[i].m_fField18 = fVal;
            p2DA->GetINTEntry(i, "c7", &nVal);
            m_pTable[i].m_nField1C = nVal;
            p2DA->GetFLOATEntry(i, "c8", &fVal);
            m_pTable[i].m_fField20 = fVal;
            p2DA->GetFLOATEntry(i, "c9", &fVal);
            m_pTable[i].m_fField24 = fVal;
            p2DA->GetFLOATEntry(i, "c10", &fVal);
            m_pTable[i].m_fField28 = fVal;
            p2DA->GetFLOATEntry(i, "c11", &fVal);
            m_pTable[i].m_fField2C = fVal;
        }
        m_nField448 = 0;
        p2DA->Unload2DArray();
        delete p2DA;
    }
}

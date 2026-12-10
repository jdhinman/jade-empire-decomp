// Function: je_crt_0058b950
// Address:  0x0058b950 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:46:22.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b950
/*
 * Notes:
 * CKeyedRecordTable::AddRecord (0x0058b950, 115 B) in Engine_Runtime_CRT.cpp allocates a 12-byte keyed record, optionally checks whether its 16-bit key already exists in the table, and either deletes the duplicate or inserts the record pointer into the underlying container.
 * 
 * Parameters & Key Struct Layout:
 * - this (ECX -> EBX): CKeyedRecordTable* container (FindByKey at 0x0058b5c0, InsertRecord at 0x0058b8b0).
 * - nKey (unsigned short, [esp+4]): 16-bit lookup key stored at CKeyedRecord +0x00.
 * - nValueA (int, [esp+8]), nValueB (int, [esp+0xc]): 32-bit payload fields stored at +0x04 and +0x08.
 * - bCheckUnique (int, [esp+0x10] -> EDI): when non-zero, enforces key uniqueness before insertion.
 * 
 * Algorithm & Side Effects:
 * - Allocates 12 bytes via operator new (0x006b27aa) and initializes m_nKey, m_nValueA, and m_nValueB if allocation succeeds.
 * - Reads wKey = pRecord->m_nKey. If bCheckUnique != 0, calls FindByKey(wKey) (0x0058b5c0); if the key already exists (result != -1, evaluated via sete dl + test edi, edx), frees the newly allocated CKeyedRecord via operator delete (0x006b2306) and returns without inserting.
 * - Otherwise passes a void* const& reference to InsertRecord (0x0058b8b0).
 * 
 * Compiler Codegen & Modding Notes:
 * - Reading wKey = pRecord->m_nKey before binding pRecord to a void* const& parameter of an inline AddEntry helper makes MSVC 7.1 keep pRecord in ESI, reuse the dead nKey argument slot ([esp+0x10]) for the const& temporary without allocating stack space, and schedule mov ax, [esi] immediately before mov [esp+0x10], esi across all 46 instructions.
 * - Modders inspecting table deduplication or duplicate-key handling can hook FindByKey or override bCheckUnique at call sites.
 */

struct CKeyedRecord {
    unsigned short m_nKey;
    unsigned short m_pad02;
    int m_nValueA;
    int m_nValueB;

    CKeyedRecord(unsigned short nKey, int nValueA, int nValueB) {
        m_nKey = nKey;
        m_nValueA = nValueA;
        m_nValueB = nValueB;
    }
};

class CKeyedRecordTable {
public:
    int FindByKey(unsigned short nKey);
    void InsertRecord(void* const& rpRecord);

    void AddEntry(void* const& rpRecord, int bCheckUnique, unsigned short wKey) {
        CKeyedRecord* pRec = (CKeyedRecord*)rpRecord;
        if (bCheckUnique != 0) {
            int bNotFound = (FindByKey(wKey) == -1);
            if ((bCheckUnique & bNotFound) == 0) {
                delete pRec;
                return;
            }
        }
        InsertRecord(rpRecord);
    }

    void AddRecord(unsigned short nKey, int nValueA, int nValueB, int bCheckUnique);
};

void CKeyedRecordTable::AddRecord(unsigned short nKey, int nValueA, int nValueB, int bCheckUnique) {
    CKeyedRecord* pRecord = new CKeyedRecord(nKey, nValueA, nValueB);
    unsigned short wKey = pRecord->m_nKey;
    AddEntry(pRecord, bCheckUnique, wKey);
}

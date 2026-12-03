// Function: je_crt_0054c710
// Address:  0x0054c710 (568 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:11.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c710
/*
 * Notes:
 * CLoader::sub_0054c710 (je_crt_0054c710, __thiscall, 0 stack args, 568 B) clears existing state via Reset (je_crt_0054c550), fetches 2DA table index 0x12 (18) from the global rules table array (g_pRules->m_pTables, bounds-checked with debug assert at line 0x72b), iterates every row returned by C2DATable::GetNumRows (embedded subobject at C2DA+0x1c, vtable+0x08), and builds 36-byte (0x24) CEntry records for rows whose column 0xb (11) integer value is non-zero. Struct layout: CLoader::m_entries (CExoArrayList<CEntry*>: m_nNum +0x00, m_nArraySize +0x04, m_pElement +0x08) sits at this+0x2dc; CEntry stores two 12-byte ExoStr strings at +0x00 and +0x0c (formed by concatenating column 3 from vtable+0x0c with two string literals), m_row at +0x18, m_flag (col11 == 2) at +0x1c, and m_val2 (column 1 int if GetINTEntry succeeds, else 0 via branchless neg/sbb/and) at +0x20. C2DAListHolder has m_nNum at +0x04 and m_pElement at +0x0c (element 0x12 at +0x48); CExoBase holds the assert logger at +0x08. ABI/codegen: MSVC 2003 /EHsc generates a 0x54 local frame and 7-state fs:0x0 unwind table covering baseName (state 0), operator new(0x24) with two ExoStr member ctors (states 1-2), and both operator+ temporary pairs (states 3-6); inlining GetTable(0x12) aligns p2DA at [esp+0x1c] and numRows at [esp+0x20]. Edge cases: numRows <= 0 skips directly to Finalize (je_crt_0054c070); col11 == 0 skips allocation; missing column 1 defaults m_val2 to 0; CExoArrayList::Add asserts if m_nNum > m_nArraySize (line 0x77c) and grows capacity 0 -> 16 -> 2x via je_crt_00514680.
 */

#include "je_common.h"

struct ExoStr {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nLength;

    ExoStr();
    ExoStr(const char* s);
    ~ExoStr();
    ExoStr& operator=(const ExoStr& rhs);
    ExoStr operator+(const ExoStr& rhs) const;
};

struct CDebugLog {
    void Assert(int32_t line, const char* msg, int32_t flag);
};

struct CExoBase {
    uint8_t pad[8];
    CDebugLog* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct C2DATable {
    virtual void V0();
    virtual void V1();
    virtual int32_t GetNumRows();
    virtual int32_t GetStringEntry(int32_t row, int32_t col, ExoStr* out);
};

struct C2DA {
    uint8_t pad[0x1c];
    C2DATable m_table;
    int32_t GetINTEntry(int32_t row, int32_t col, int32_t* out);
};

struct C2DAListHolder {
    uint32_t unk0;
    int32_t m_nNum;
    int32_t m_nArraySize;
    C2DA** m_pElement;
    C2DA* GetTable(int32_t idx) {
        if (m_nNum <= idx) {
            g_pExoBase->m_pDebug->Assert(0x72b, "assert1", 0);
        }
        return m_pElement[idx];
    }
};

struct CRulesHolder {
    C2DAListHolder* m_pTables;
};

extern CRulesHolder* g_pRules;

struct CEntry {
    ExoStr m_str0;
    ExoStr m_str1;
    int32_t m_row;
    int32_t m_flag;
    int32_t m_val2;
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElement;

    void Allocate(int32_t size);
    void Add(T elem) {
        if (m_nNum > m_nArraySize) {
            g_pExoBase->m_pDebug->Assert(0x77c, "assert2", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
        }
        m_pElement[m_nNum] = elem;
        m_nNum++;
    }
};

class CLoader {
public:
    uint8_t pad[0x2dc];
    CExoArrayList<CEntry*> m_entries;

    void Reset();
    void Finalize();
    void sub_0054c710();
};

void CLoader::sub_0054c710() {
    Reset();
    ExoStr baseName;
    C2DA* p2DA = g_pRules->m_pTables->GetTable(0x12);
    int32_t numRows = p2DA->m_table.GetNumRows();
    for (int32_t row = 0; row < numRows; ++row) {
        int32_t col11;
        p2DA->GetINTEntry(row, 0xb, &col11);
        if (col11 != 0) {
            int32_t col1;
            int32_t val2 = p2DA->GetINTEntry(row, 1, &col1) ? col1 : 0;
            p2DA->m_table.GetStringEntry(row, 3, &baseName);
            CEntry* entry = new CEntry;
            entry->m_row = row;
            entry->m_str0 = baseName + "_a";
            entry->m_str1 = baseName + "_b";
            entry->m_flag = (col11 == 2);
            entry->m_val2 = val2;
            m_entries.Add(entry);
        }
    }
    Finalize();
}

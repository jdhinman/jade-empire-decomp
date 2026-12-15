// Function: je_crt_00407160
// Address:  0x00407160 (548 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:17:43.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00407160
/*
 * Notes:
 * CAnimPriorityManager::CAnimPriorityManager initializes the animation priority lookup tables from the "animpriority.2da" resource in the BioWare Aurora Engine animation subsystem.
 * 
 * Class layout & key fields:
 * - vftable at +0x00, m_nState (+0x04) and m_nFlags (+0x08) zero-initialized in the constructor body.
 * - Four CExoArrayList<int32_t> members starting at +0x0C: m_aTypeIds (+0x0C), m_aBlockedBy (+0x18), m_aReserved0 (+0x24), and m_aReserved1 (+0x30), each storing { int32_t num; int32_t array_size; int32_t* element; } with non-trivial destructors tracked by SEH unwind states 0..3.
 * - Local C2DA table (size 0x84, SEH state 4) constructed with resref "animpriority" and bAutoRequest = 0.
 * 
 * Algorithm & side effects:
 * 1. Zero-initializes all four CExoArrayList members and m_nState/m_nFlags, then calls Init() to populate base animation state.
 * 2. Constructs C2DA("animpriority", 0) and calls Load2DArray().
 * 3. Iterates i from 0 to table.m_nNumRows - 1:
 *    - Reads integer column "TypeID" into val1 and "BlockedBy" into val2 via C2DA::GetINTEntry (constructing temporary ExoString objects for each column name under SEH states 5 and 6).
 *    - Appends val1 to m_aTypeIds and val2 to m_aBlockedBy via inlined CExoArrayList<int32_t>::Add(), which checks num > array_size (asserting via g_pExoBase->GetDebug()->AssertFail(0x77C, "../commoninclude\\exobase.h", 0)), doubles capacity (or allocates 16 if empty) via Allocate(), stores element[num], and increments num.
 * 4. Destroys the local C2DA table, validates the /GS stack security cookie, and returns this.
 * 
 * Codegen notes: Compiled with MSVC 7.1 /O2 /G7 /GS /EHsc. Accessing g_pExoBase->m_pDebug through the inline ExoBase::GetDebug() getter aligns /G7 register allocation and instruction selection (add DWORD PTR [esi], 1; add DWORD PTR [ebp], 1; add eax, 1) to match all 150 instructions verbatim.
 */

#include "je_common.h"

struct ExoDebug {
    void AssertFail(int32_t line, const char* file, const char* msg);
};

struct ExoBase {
    uint32_t m_nPad0;
    uint32_t m_nPad1;
    ExoDebug* m_pDebug;
    ExoDebug* GetDebug() { return m_pDebug; }
};

extern ExoBase* g_pExoBase;

struct ExoResRef {
    char m_resRef[16];
    ExoResRef(const char* name);
};

struct ExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nLength;
    ExoString(const char* str);
    ~ExoString();
};

struct C2DA {
    ExoResRef m_resRef;
    uint8_t m_aPad0[0x1c];
    int32_t m_nNumRows;
    uint8_t m_aPad1[0x54];

    C2DA(ExoResRef resRef, int32_t bAutoRequest);
    ~C2DA();
    int32_t Load2DArray();
    int32_t GetINTEntry(int32_t row, const ExoString& col, int32_t* outVal);
};

template <typename T>
class CExoArrayList {
public:
    int32_t num;
    int32_t array_size;
    T* element;

    CExoArrayList() : num(0), array_size(0), element(0) {}
    ~CExoArrayList();
    void Allocate(int32_t size);
    void Add(const T& value) {
        if (num > array_size) {
            g_pExoBase->GetDebug()->AssertFail(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (num == array_size) {
            Allocate(array_size != 0 ? array_size * 2 : 16);
        }
        element[num] = value;
        num++;
    }
};

class CAnimPriorityManager {
public:
    uint32_t m_nState;
    uint32_t m_nFlags;
    CExoArrayList<int32_t> m_aTypeIds;
    CExoArrayList<int32_t> m_aBlockedBy;
    CExoArrayList<int32_t> m_aReserved0;
    CExoArrayList<int32_t> m_aReserved1;

    CAnimPriorityManager();
    virtual ~CAnimPriorityManager();
    void Init();
};

CAnimPriorityManager::CAnimPriorityManager() {
    m_nState = 0;
    m_nFlags = 0;
    Init();
    C2DA table("animpriority", 0);
    table.Load2DArray();
    int32_t val1;
    int32_t val2;
    for (int32_t i = 0; i < table.m_nNumRows; ++i) {
        table.GetINTEntry(i, "TypeID", &val1);
        table.GetINTEntry(i, "BlockedBy", &val2);
        m_aTypeIds.Add(val1);
        m_aBlockedBy.Add(val2);
    }
}

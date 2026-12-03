// Function: je_res_00661820
// Address:  0x00661820 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:26:49.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661820
/*
 * Notes:
 * CResTable::AllocEntries allocates and default-initializes a contiguous array of nCount 0x1c-byte (28-byte) resource table entries. If nCount is zero, it returns null immediately. Otherwise, it allocates nCount * 28 bytes via operator new and runs vector_constructor_iterator under an EH guard (state 0) to default-construct each element's embedded 16-byte CResRef. It then iterates over every element, assigning an empty string to m_res00 (+0x00) via by-value CResRef::operator=(const char*), zeroing +0x10 and the 16-bit field at +0x18, and setting sentinels -1 at +0x14 and 0xffff at +0x1a before returning the array pointer. Modders parsing Aurora resource tables in memory can rely on this 28-byte record layout and -1/0xffff invalid-entry sentinels.
 */

typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef int int32_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef();
    CResRef operator=(const char* sz);
};

struct CEntry1C {
    CResRef m_res00;
    uint32_t m_f10;
    int32_t m_f14;
    uint16_t m_w18;
    uint16_t m_w1A;
};

class CResTable {
public:
    CEntry1C* AllocEntries(uint32_t nCount);
};

CEntry1C* CResTable::AllocEntries(uint32_t nCount) {
    if (nCount == 0) {
        return 0;
    }
    CEntry1C* pArr = new CEntry1C[nCount];
    for (uint32_t i = 0; i < nCount; ++i) {
        CEntry1C* p = &pArr[i];
        if (p != 0) {
            p->m_res00 = "";
            p->m_f10 = 0;
            p->m_f14 = -1;
            p->m_w18 = 0;
            p->m_w1A = 0xffff;
        }
    }
    return pArr;
}

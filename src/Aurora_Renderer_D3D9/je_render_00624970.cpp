// Function: je_render_00624970
// Address:  0x00624970 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:26:23.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00624970
/*
 * Notes:
 * ProcessEntries iterates over a CExoArrayList of 0x1c-byte renderer entries (pList) and accumulates an integer total by invoking ProcessOne(&pList->m_pData[i], a2, a3, &temp) on each element. A scratch 12-byte CExoArrayList<uint32_t> is constructed on the stack under an EH guard (state 0) and reused across all iterations to avoid repeated heap allocations; if pList->m_nNum is non-positive, the loop and cleanup are bypassed directly. When the loop finishes, the inline destructor checks temp.m_pData and releases it via C free() if non-null, omitting an EH -1 transition because extern C free is non-throwing. Modders profiling or extending batch geometry/material processing can hook ProcessOne or inspect the 0x1c-byte entry stride passed by pList.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

extern "C" void free(void* p);

struct CEntry1C {
    uint8_t m_pad[0x1c];
};

template <class T>
class CExoArrayList {
public:
    T* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CExoArrayList() {
        if (m_pData) {
            free(m_pData);
        }
    }
};

extern int32_t ProcessOne(CEntry1C* pEntry, uint32_t a2, uint32_t a3, CExoArrayList<uint32_t>* pTemp);

int32_t ProcessEntries(CExoArrayList<CEntry1C>* pList, uint32_t a2, uint32_t a3) {
    CExoArrayList<uint32_t> temp;
    int32_t nTotal = 0;
    for (int32_t i = 0; i < pList->m_nNum; ++i) {
        nTotal += ProcessOne(&pList->m_pData[i], a2, a3, &temp);
    }
    return nTotal;
}

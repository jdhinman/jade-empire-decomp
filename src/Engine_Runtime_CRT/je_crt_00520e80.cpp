// Function: je_crt_00520e80
// Address:  0x00520e80 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:44:27.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00520e80
/*
 * Notes:
 * CGuiScrollList::ClearRow (0x00520E80, 298 bytes, Engine_Runtime_CRT.cpp) clears or resets a single row in a GUI scroll list widget according to the list's ownership and pooling mode flags.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiScrollList*, ecx -> edi): scroll list widget instance.
 *   - +0x04F0 m_aRows (CExoArrayList<CGuiListItem*>: +0x4F0 m_nLength, +0x4F4 m_nCapacity, +0x4F8 m_pElements).
 *   - +0x04FC m_aRowData (CExoArrayList<SGuiScrollRowData>: +0x4FC m_nLength, +0x500 m_nCapacity, +0x504 m_pElements; 16-byte elements indexed via shl 4).
 *   - +0x0514 m_nListFlags (uint32_t: bit 0 = destroy/null row widget on clear, bit 1 = reset pooled row widget from backing data).
 * - nRow (int32_t, [esp+0x8] -> esi): zero-based row index validated via CExoArrayList::operator[] (exobase.h line 0x72B assert through g_pExoBase at 0x0076C588 -> m_pDebug at +0x8 -> Assert at 0x006531F0).
 * 
 * Algorithm & Side Effects:
 * 1. If bit 0 of m_nListFlags is set, invokes the virtual deleting destructor (vtable +0x0, arg 1) on m_aRows[nRow] when non-null, clears m_aRows[nRow] to null, and returns immediately.
 * 2. Otherwise, if bit 1 of m_nListFlags is set, invokes m_aRows[nRow]->ResetFromData(&m_aRowData[nRow]) via vtable +0x4.
 * 3. Finally resets m_aRows[nRow]->m_nRowState (+0x28) to 0.
 * 
 * Codegen Details:
 * - Inlining CExoArrayList::operator[] emits four identical bounds-checked assertion guards (two in the bit-0 branch, two in the bit-1 branch, and one in the tail state-reset), with ebx shrink-wrapped around the virtual ResetFromData call.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SGuiScrollRowData {
    int32_t m_aData[4];
};

class CGuiListItem {
public:
    unsigned char m_pad04[0x24];
    int32_t m_nRowState;

    virtual ~CGuiListItem();
    virtual void ResetFromData(SGuiScrollRowData* pData);
};

class CGuiScrollList {
public:
    unsigned char m_pad00[0x4F0];
    CExoArrayList<CGuiListItem*> m_aRows;
    CExoArrayList<SGuiScrollRowData> m_aRowData;
    unsigned char m_pad508[0x0C];
    uint32_t m_nListFlags;

    void ClearRow(int32_t nRow);
};

void CGuiScrollList::ClearRow(int32_t nRow) {
    if (m_nListFlags & 1) {
        delete m_aRows[nRow];
        m_aRows[nRow] = 0;
        return;
    }

    if (m_nListFlags & 2) {
        m_aRows[nRow]->ResetFromData(&m_aRowData[nRow]);
    }
    m_aRows[nRow]->m_nRowState = 0;
}

// Function: je_crt_004e1710
// Address:  0x004e1710 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:20:13.019Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e1710
/*
 * Notes:
 * Member function CItemSlotList::Allocate(int nNewSize) in the BioWare Aurora container template instantiation (0x004e1710, 205 bytes, __thiscall, 0-byte local frame, exobase.h lines 0x742 and 0x747).
 * 
 * Role and Algorithm:
 * Reallocates the backing array of 8-byte SItemSlotEntry elements (layout: m_nCount at +0x00, m_nCapacity at +0x04, m_pData at +0x08) to hold nNewSize elements.
 * 1. Asserts nNewSize > 0 via g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) (0x006531f0).
 * 2. Saves the existing buffer pointer pOld, updates m_nCapacity = nNewSize, and allocates new SItemSlotEntry[nNewSize] via operator new[] (0x006b27aa), running the inline default constructor on each element (m_bField02 = 0, m_bField03 = 0, m_wField00 = 0, m_nField04 = -1).
 * 3. Stores the allocated pointer into m_pData and asserts m_pData != NULL (line 0x747).
 * 4. Copies min(m_nCapacity, m_nCount) 8-byte elements from pOld into m_pData, then frees pOld via operator delete[] (0x006b2306) if non-null.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 keeps zero in ebx across the entire function for NULL checks, zero-initialization stores, and assert arguments, and lowers the new[] constructor loop with a pointer offset +3 (writing [ecx-1], [ecx], [ecx-3], [ecx+1] with stride +8).
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SItemSlotEntry {
    unsigned short m_wField00;
    unsigned char m_bField02;
    unsigned char m_bField03;
    int m_nField04;

    SItemSlotEntry() {
        m_bField02 = 0;
        m_bField03 = 0;
        m_wField00 = 0;
        m_nField04 = -1;
    }
};

class CItemSlotList {
public:
    int m_nCount;
    int m_nCapacity;
    SItemSlotEntry* m_pData;

    void Allocate(int nNewSize);
};

void CItemSlotList::Allocate(int nNewSize) {
    if (nNewSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    SItemSlotEntry* pOld = m_pData;
    m_nCapacity = nNewSize;
    m_pData = new SItemSlotEntry[nNewSize];
    if (m_pData == 0) {
        g_pExoBase->m_pDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nCapacity < m_nCount) ? m_nCapacity : m_nCount;
    for (int i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }

    if (pOld != 0) {
        delete[] pOld;
    }
}

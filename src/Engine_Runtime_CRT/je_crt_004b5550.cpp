// Function: je_crt_004b5550
// Address:  0x004b5550 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:53:54.910Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b5550
/*
 * Notes:
 * CStateController::InitializeActiveState allocates and populates the active state record (offset +0x1AC) from the currently selected 0x1B4-byte entry slot in the controller's entry table.
 * 
 * Parameters & Key Offsets:
 * - this (CStateController*, ECX): m_nCurrentIndex (int32_t) at +0x38, m_pActiveState (CActiveState*) at +0x1AC, m_pEntries (CEntrySlot*, stride 0x1B4 = 436 bytes) at +0x1C4, m_nNumEntries (int32_t) at +0x20C.
 * - CEntrySlot (+0x1B4 bytes): m_pData (CEntryData*) at +0x30.
 * - CEntryData: m_pFirstArray (uint32_t*) at +0x64, m_nFirstCount (int32_t) at +0x68, m_pSecondArray (uint32_t*) at +0x6C, m_nSecondCount (int32_t) at +0x70.
 * - CActiveState (0x1C bytes): two 12-byte CExoArrayList<uint32_t> containers at +0x00 and +0x0C (layout: m_nNum, m_nAllocated, m_pElements), plus m_nEntryIndex at +0x18.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_pActiveState is already non-null.
 * 2. Bounds-checks m_nCurrentIndex against [0, m_nNumEntries) via GetEntry() and returns 0 if the slot or slot->m_pData is null.
 * 3. Allocates a new 0x1C-byte CActiveState (ctor 0x4B4C40 under SEH state 0), stores it in m_pActiveState, and records m_nEntryIndex = m_nCurrentIndex.
 * 4. Copies all m_nFirstCount elements from m_pFirstArray into m_aFirstList via out-of-line CExoArrayList::Add (0x49FF40), then copies all m_nSecondCount elements from m_pSecondArray into m_aSecondList via inlined CExoArrayList::Add (with exobase.h:0x77C capacity assertion and doubling Allocate at 0x459C50, initial capacity 16).
 * 5. Returns 1 on success.
 * 
 * Compiler Codegen Notes:
 * - Passing const uint32_t& to inlined CExoArrayList::Add reproduces the exact [esp+0x10] reference spill across the assertion and Allocate calls.
 * - MSVC 7.1 emits the 436-byte (109*4) index multiply as a shift-and-subtract sequence and keeps the null-active-state early return inline before pushing ebp/esi.
 */

#include "je_common.h"

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoAssertManager {
public:
    unsigned char m_pad00[0x8];
    CExoAssertHandler* m_pHandler;
};

extern CExoAssertManager* g_pAssertManager;

class CExoArrayListOutOfLine {
public:
    int32_t m_nNum;
    int32_t m_nAllocated;
    uint32_t* m_pElements;

    void Add(const uint32_t& nElement);
};

class CExoArrayListInline {
public:
    int32_t m_nNum;
    int32_t m_nAllocated;
    uint32_t* m_pElements;

    void Allocate(int32_t nSize);
    void Add(const uint32_t& nElement) {
        if (m_nNum > m_nAllocated) {
            g_pAssertManager->m_pHandler->Assert(
                0x77c,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0
            );
        }
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nNum] = nElement;
        m_nNum++;
    }
};

class CActiveState {
public:
    CExoArrayListOutOfLine m_aFirstList;
    CExoArrayListInline m_aSecondList;
    int32_t m_nEntryIndex;

    CActiveState();
};

class CEntryData {
public:
    unsigned char m_pad00[0x64];
    uint32_t* m_pFirstArray;
    int32_t m_nFirstCount;
    uint32_t* m_pSecondArray;
    int32_t m_nSecondCount;
};

class CEntrySlot {
public:
    unsigned char m_pad00[0x30];
    CEntryData* m_pData;
    unsigned char m_pad34[0x180];
};

class CStateController {
public:
    unsigned char m_pad00[0x38];
    int32_t m_nCurrentIndex;
    unsigned char m_pad3c[0x170];
    CActiveState* m_pActiveState;
    unsigned char m_pad1b0[0x14];
    CEntrySlot* m_pEntries;
    unsigned char m_pad1c8[0x44];
    int32_t m_nNumEntries;

    CEntrySlot* GetEntry(int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumEntries) {
            return 0;
        }
        return &m_pEntries[nIndex];
    }

    int InitializeActiveState();
};

int CStateController::InitializeActiveState() {
    if (m_pActiveState != 0) {
        return 0;
    }

    CEntrySlot* pEntry = GetEntry(m_nCurrentIndex);
    if (pEntry == 0 || pEntry->m_pData == 0) {
        return 0;
    }

    CActiveState* pState = new CActiveState();
    m_pActiveState = pState;
    pState->m_nEntryIndex = m_nCurrentIndex;

    for (int32_t i = 0; i < pEntry->m_pData->m_nFirstCount; ++i) {
        m_pActiveState->m_aFirstList.Add(pEntry->m_pData->m_pFirstArray[i]);
    }

    for (int32_t j = 0; j < pEntry->m_pData->m_nSecondCount; ++j) {
        m_pActiveState->m_aSecondList.Add(pEntry->m_pData->m_pSecondArray[j]);
    }

    return 1;
}

// Function: je_crt_00549e90
// Address:  0x00549e90 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:11:54.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00549e90
/*
 * Notes:
 * CGuiEntryPanel::UpdateEntryPresence(uint32_t nEntryId, int32_t bAdd) synchronizes a GUI list panel's backing entry ID array by either appending a missing entry ID (when bAdd != 0) or removing an existing entry ID (when bAdd == 0), then rebuilding the panel via SetEntries.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiEntryPanel* with embedded CGuiListBox m_entryList at +0xafc and active entry count m_nEntryCount (int32_t) at +0xfec.
 * - nEntryId ([esp+0x34]): 32-bit entry identifier to insert or remove.
 * - bAdd ([esp+0x38]): non-zero to add nEntryId if absent; zero to delete nEntryId if present.
 * - CGuiListItem::GetEntryData() (vtable +0x40) returns CGuiEntryData* whose entry ID m_nEntryId sits at +0x1c4 (accessed via inline GetId()).
 * 
 * Algorithm & Side Effects:
 * - Constructs a local 12-byte CExoArrayList<uint32_t> (m_nNum at +0x0, m_nArraySize at +0x4, m_pElements at +0x8) and resizes it to nCount = m_nEntryCount via SetSize(nCount).
 * - Iterates i = 0..nCount-1, copying each list item's entry ID via m_entryList.GetItem(i)->GetEntryData()->GetId() into aEntries[i] (with bounds-check assert at ../commoninclude\exobase.h line 0x72b) and recording the last matching index in nFoundIndex (initialized to -1).
 * - If bAdd != 0: returns early if nFoundIndex >= 0, otherwise appends nEntryId via inline Add() (capacity assert at line 0x77c, doubling capacity or initializing to 16 via Allocate).
 * - If bAdd == 0: returns early if nFoundIndex < 0, otherwise removes nFoundIndex via DelIndex(nFoundIndex).
 * - Calls SetEntries(&aEntries) and frees aEntries.m_pElements in the inlined destructor under C++ EH (fs:0x0).
 * 
 * Codegen Details:
 * - Same-TU noinline definitions of SetSize, Allocate, DelIndex, and SetEntries allow MSVC 7.1 to prove aEntries never escapes, hoisting m_pElements into ebp across the loop and SetEntries and preserving m_nNum/m_nArraySize across Assert in Add(). Inline CGuiEntryData::GetId() aligns the /G7 pass to 119/119 exact instructions.
 */

class CExoDebugInternal {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoDebug {
public:
    uint8_t m_pad00[0x8];
    CExoDebugInternal* m_pInternal;
};

extern CExoDebug* g_pExoDebug;
extern void ExternalSideEffect(uint32_t nVal);

class CExoArrayListUInt32 {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    uint32_t* m_pElements;

    CExoArrayListUInt32() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElements = 0;
    }

    ~CExoArrayListUInt32() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void SetSize(int32_t nSize) {
        m_nNum = nSize;
        m_nArraySize = nSize;
        m_pElements = new uint32_t[nSize];
    }

    __declspec(noinline) void Allocate(int32_t nSize) {
        m_nArraySize = nSize;
        m_pElements = new uint32_t[nSize];
    }

    __declspec(noinline) void DelIndex(int32_t nIndex) {
        m_nNum--;
        if (m_nNum == 0) {
            m_pElements = 0;
        }
        (void)nIndex;
    }

    __forceinline uint32_t& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoDebug->m_pInternal->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    __forceinline void Add(uint32_t nValue) {
        if (m_nNum > m_nArraySize) {
            g_pExoDebug->m_pInternal->Assert(0x77c, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 0x10);
        }
        m_pElements[m_nNum] = nValue;
        m_nNum++;
    }
};

class CGuiEntryData {
public:
    uint8_t m_pad00[0x1c4];
    uint32_t m_nEntryId;
    uint32_t GetId() const { return m_nEntryId; }
};

class CGuiListItem {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual CGuiEntryData* GetEntryData();
};

class CGuiListBox {
public:
    uint8_t m_pad00[0x4f0];
    CGuiListItem* GetItem(int32_t nIndex);
};

class CGuiEntryPanel {
public:
    uint8_t m_pad00[0xafc];
    CGuiListBox m_entryList;
    int32_t m_nEntryCount;

    __declspec(noinline) void SetEntries(const CExoArrayListUInt32* pEntries) {
        ExternalSideEffect(pEntries->m_nNum);
    }

    void UpdateEntryPresence(uint32_t nEntryId, int32_t bAdd);
};

void CGuiEntryPanel::UpdateEntryPresence(uint32_t nEntryId, int32_t bAdd) {
    CExoArrayListUInt32 aEntries;
    int32_t nCount = m_nEntryCount;
    aEntries.SetSize(nCount);

    int32_t nFoundIndex = -1;
    for (int32_t i = 0; i < nCount; ++i) {
        aEntries[i] = m_entryList.GetItem(i)->GetEntryData()->GetId();
        if (aEntries[i] == nEntryId) {
            nFoundIndex = i;
        }
    }

    if (bAdd != 0) {
        if (nFoundIndex >= 0) {
            return;
        }
        aEntries.Add(nEntryId);
    } else {
        if (nFoundIndex < 0) {
            return;
        }
        aEntries.DelIndex(nFoundIndex);
    }

    SetEntries(&aEntries);
}

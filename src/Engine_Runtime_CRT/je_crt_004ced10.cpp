// Function: je_crt_004ced10
// Address:  0x004ced10 (1336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:39.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ced10
/*
 * Notes:
 * Purpose: Iterates through the manager element list (at this+0x464, count at +0x464, array pointer at +0x46c) and refreshes every valid (high bit of m_nId clear) and dirty (m_bDirty != 0 at +0xbc) entry using 2DA table lookups (tables 0x12 and 0x4d). For each dirty entry, it selects an override integer from this+0x4cc when non-negative or falls back to this->m_pOwner->m_nDefaultVal (this+0x1c -> +0xe8, asserting at line 0x40d if m_pOwner is null), configures the entry with its id (+0x00), flags (+0x05, +0x04), and resolved value, then resolves a row index from 2DA 0x12 column 4 and queries a flag column in 2DA 0x4d. It allocates a 0x84-byte polymorphic ResourceObj (virtual destructor at vtable slot 0) and, when both the global config flag (+0x10) and 2DA flag are non-zero, attempts a two-string pair load; if skipped or if pair loading returns 0, it falls back to constructing a 16-byte BioResRef from a third 2DA string column, calling LoadRes(resRef, 0) and Finalize(). Finally, it binds the element into a 0xC8-byte stack LocalWorkBuf, clears the 8-byte PairState at element+0x10, invokes ProcessElement(elem, &workBuf, pObj, 0), resets m_bDirty to 0, and deletes pObj.
 * 
 * ABI & Codegen Rationale: Standard MSVC .NET 2003 __thiscall member function with 0x138-byte local frame and full /EHsc SEH frame (9 unwind states covering LocalWorkBuf, operator new(0x84), named BioString locals, and temporary BioString column-name arguments). Avoiding local char[] >= 5 bytes suppresses the /GS security cookie so the frame stays at 0x138 bytes. Returning ElementEntry*& from inlined ElementList::operator[] (assert line 0x72b) batches the four bounds checks prior to Configure() without spilling. Inline GetInner()->IsEnabled() with a nested if aligns the scratch register round-robin (eax/ecx/edx) from L176 through the epilogue.
 * 
 * Edge Cases: Empty or non-positive element lists (m_nCount <= 0) skip the loop and register saves entirely; invalid entries (bit 31 set) or clean entries (m_bDirty == 0) are skipped without clearing flags or allocating ResourceObj; operator new returning null skips the constructor and virtual delete safely; out-of-range indices and null m_pOwner trigger the engine assert handler before dereferencing.
 */

#include "je_common.h"

struct AssertHandler {
    void Report(int line, const char* file, const char* msg);
};

struct AssertSystem {
    uint32_t m_pad0;
    uint32_t m_pad4;
    AssertHandler* m_pHandler;
};

extern AssertSystem* g_pAssertSys;

struct BioString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    BioString();
    BioString(const char* str);
    ~BioString();
};

struct BioResRef {
    uint32_t m_resRef[4];

    BioResRef(const BioString& str);
};

struct Table2DA {
    void GetIntByCol(uint32_t row, int col, int* outVal);
    void GetIntByName(int row, const BioString& colName, int* outVal);
    void GetStrByName(int row, const BioString& colName, BioString* outStr);
};

struct Table2DAMgr {
    Table2DA* GetTable(int tableId);
};

struct Table2DAHolder {
    Table2DAMgr* m_pMgr;
};

extern Table2DAHolder* g_pTable2DA;

struct ConfigInner {
    uint32_t m_pad[4];
    int m_nEnabled;
    inline int IsEnabled() const { return m_nEnabled; }
};

struct ConfigHolder {
    ConfigInner* m_pInner;
    inline ConfigInner* GetInner() const { return m_pInner; }
};

extern ConfigHolder* g_pConfig;

struct ResourceObj {
    uint32_t m_data[0x20];

    ResourceObj();
    virtual ~ResourceObj();
    int LoadPair(const BioString& a, const BioString& b);
    void LoadRes(const BioResRef& res, int flags);
    void Finalize();
};

struct PairState {
    uint32_t m_a;
    uint32_t m_b;
    inline void Clear() { m_a = 0; m_b = 0; }
};

struct ElementEntry {
    uint32_t m_nId;
    uint8_t m_nByte4;
    uint8_t m_nByte5;
    uint8_t m_pad6[0x0a];
    PairState m_pair;
    uint8_t m_pad18[0xa4];
    int32_t m_bDirty;

    void Configure(uint32_t id, uint8_t b5, uint8_t b4, int32_t val);
};

struct LocalWorkBuf {
    uint32_t m_data[0x32];

    LocalWorkBuf();
    ~LocalWorkBuf();
    void BindElement(ElementEntry* elem);
};

struct ElementList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    ElementEntry** m_pData;

    inline ElementEntry*& operator[](int32_t idx) {
        if (idx < 0 || idx >= m_nCount) {
            g_pAssertSys->m_pHandler->Report(0x72b, "list.h", 0);
        }
        return m_pData[idx];
    }
};

struct OwnerContext {
    uint8_t m_pad[0xe8];
    int32_t m_nDefaultVal;
};

struct RuntimeManager {
    uint8_t m_pad0[0x1c];
    OwnerContext* m_pOwner;
    uint8_t m_pad20[0x444];
    ElementList m_elements;
    uint8_t m_pad470[0x5c];
    int32_t m_nOverrideVal;

    void ProcessElement(ElementEntry* elem, LocalWorkBuf* buf, ResourceObj* obj, int flags);
    void sub_004ced10();
};

void RuntimeManager::sub_004ced10() {
    LocalWorkBuf workBuf;
    for (int32_t i = 0; i < m_elements.m_nCount; ++i) {
        if ((~(m_elements[i]->m_nId >> 31)) & 1) {
            if (m_elements[i]->m_bDirty) {
                int32_t val;
                if (m_nOverrideVal >= 0) {
                    val = m_nOverrideVal;
                } else {
                    if (m_pOwner == 0) {
                        g_pAssertSys->m_pHandler->Report(0x40d, "mgr.cpp", "m_pOwner != NULL");
                    }
                    val = m_pOwner->m_nDefaultVal;
                }

                m_elements[i]->Configure(
                    m_elements[i]->m_nId,
                    m_elements[i]->m_nByte5,
                    m_elements[i]->m_nByte4,
                    val);

                Table2DA* pTable12 = g_pTable2DA->m_pMgr->GetTable(0x12);
                int32_t rowId;
                pTable12->GetIntByCol(m_elements[i]->m_nId, 4, &rowId);

                Table2DA* pTable4D = g_pTable2DA->m_pMgr->GetTable(0x4d);
                int32_t nUsePair = 0;
                pTable4D->GetIntByName(rowId, "ColFlag", &nUsePair);

                ResourceObj* pObj = new ResourceObj();

                int bNeedFallback = 1;
                if (g_pConfig->GetInner()->IsEnabled()) {
                    if (nUsePair) {
                        BioString sFirst;
                        BioString sSecond;
                        pTable4D->GetStrByName(rowId, "ColFirst", &sFirst);
                        pTable4D->GetStrByName(rowId, "ColSecond", &sSecond);
                        bNeedFallback = !pObj->LoadPair(sFirst, sSecond);
                    }
                }
                if (bNeedFallback) {
                    BioString sRes;
                    pTable4D->GetStrByName(rowId, "ColRes", &sRes);
                    BioResRef resRef(sRes);
                    pObj->LoadRes(resRef, 0);
                    pObj->Finalize();
                }

                workBuf.BindElement(m_elements[i]);
                m_elements[i]->m_pair.Clear();
                ProcessElement(m_elements[i], &workBuf, pObj, 0);
                m_elements[i]->m_bDirty = 0;
                delete pObj;
            }
        }
    }
}

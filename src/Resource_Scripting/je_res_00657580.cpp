// Function: je_res_00657580
// Address:  0x00657580 (184 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:31:48.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00657580
/*
 * Notes:
 * CExoResManInternal::Free releases a cached resource's backing data if it is present in the active resource linked list, unlinks its list node, optionally removes it from the resource table, and clears its loaded/resident flags.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, saved in `ebx`): `CExoResManInternal*` containing `CResLinkedList m_listActive` at `+0x40` (head node pointer at `+0x40`, node `CExoRes* m_pRes` at `+0x8`) and `RemoveFromTable(CExoRes*)` (`0x655710`).
 * - `pRes` (`[esp+0x4]`, saved in `edi`): `CExoRes*` exposing virtual `ReleaseData()` at vtable slot 4 (`+0x10`), `unsigned short m_nDemandCount` at `+0x4`, `unsigned int m_nFlags` at `+0xC`, and `void* m_pData` at `+0x10`.
 * - `bRemoveFromTable` (`[esp+0x8]`): when non-zero, also invokes `RemoveFromTable(pRes)`.
 * 
 * Algorithm and Side Effects:
 * 1. Returns `0` immediately if `pRes` or `pRes->m_pData` is null.
 * 2. Asserts via `.\exoresman.cpp` line `0xA66` if `pRes->m_nDemandCount > 0`.
 * 3. Walks `m_listActive` starting from `pPos = m_listActive.GetHeadPos()` and `pCur = m_listActive.GetHead()`, advancing with `m_listActive.GetNext(pPos)` (`0x654bc0`).
 * 4. On matching `pCur == pRes`, calls `pRes->ReleaseData()`. If bit `0x10` of `pRes->m_nFlags` remains set, returns `0`. Otherwise removes `pPos` (`0x654c40`), conditionally calls `RemoveFromTable(pRes)`, masks `pRes->m_nFlags &= ~0x114` (`0xfffffeeb`), and returns `1`.
 * 
 * Edge Cases and Compiler Details:
 * - Calling both `GetHeadPos()` and `GetHead()` reproduces MSVC 7.1's `mov ecx, [ebx+0x40]; mov eax, ecx; test eax, eax` CSE sequence and shifts the scratch register phase cleanly across the entire loop and release path.
 */

struct CDebugService {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CDebugService* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoRes {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void ReleaseData(); // +0x10

    unsigned short m_nDemandCount;
    unsigned short m_pad06;
    unsigned int m_pad08;
    unsigned int m_nFlags;
    void* m_pData;
};

struct CResListNode {
    CResListNode* m_pNext;
    CResListNode* m_pPrev;
    CExoRes* m_pRes;
};

struct CResLinkedList {
    CResListNode* m_pHead;

    CResListNode* GetHeadPos() { return m_pHead; }
    CExoRes* GetHead() { return m_pHead ? m_pHead->m_pRes : 0; }
    CExoRes* GetNext(CResListNode*& pPos);
    void Remove(CResListNode* pNode);
};

class CExoResManInternal {
public:
    unsigned char m_pad00[0x40];
    CResLinkedList m_listActive;

    void RemoveFromTable(CExoRes* pRes);
    int Free(CExoRes* pRes, int bRemoveFromTable);
};

int CExoResManInternal::Free(CExoRes* pRes, int bRemoveFromTable) {
    if (!pRes || !pRes->m_pData) {
        return 0;
    }

    if (pRes->m_nDemandCount > 0) {
        g_pExoBase->m_pDebug->AssertFail(0xa66, ".\\exoresman.cpp", "CExoResManInternal::Free(): An object is demanding this resource");
    }

    CResListNode* pPos = m_listActive.GetHeadPos();
    CExoRes* pCur = m_listActive.GetHead();
    while (pCur) {
        if (pCur == pRes) {
            pRes->ReleaseData();
            if (pRes->m_nFlags & 0x10) {
                return 0;
            }
            m_listActive.Remove(pPos);
            if (bRemoveFromTable) {
                RemoveFromTable(pRes);
            }
            pRes->m_nFlags &= ~0x114;
            return 1;
        }
        pCur = m_listActive.GetNext(pPos);
    }

    return 0;
}

// Function: je_game_0068e3f0
// Address:  0x0068e3f0 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:16:41.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e3f0
/*
 * Notes:
 * sub_0068e3f0 is the shared 125-byte stdcall pool allocator used by the spawn/effect managers around 0x0068FB40. Arguments are pPool, nPoolSize, pHint, and pNextSlot, with ret 0x10. It starts at slot index *pNextSlot and walks up to nPoolSize entries. Each entry is a polymorphic object: used/free lives at +4, and the next entry is obtained from virtual slot +0x18 except when the index wraps to zero, in which case the walk resets to pPool. The first free slot stores its index back through pNextSlot and returns that index. If the pool is empty or every slot is occupied, the function logs through g_pExoBase->m_pDebug at line 0x513 and returns -1. Callers treat -1 as pool exhaustion and otherwise index m_aPool[nSlot]. Modders changing pool capacity must keep the wrap-to-zero path and the +4 free test; changing entry layout without updating GetNext will skip or repeat slots.
 */

struct CPoolSlot {
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual CPoolSlot* GetNext();
    int m_nUsed;
};

struct CExoDebugLog {
    void Write(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBasePtr {
    char m_pad[8];
    CExoDebugLog* m_pDebug;
};

extern CExoBasePtr* g_pExoBase;
extern const char kLogFile[];
extern const char kLogMsg[];

extern "C" int __stdcall sub_0068e3f0(CPoolSlot* pPool, int nPoolSize, CPoolSlot* pHint, int* pNextSlot) {
    int* pNext = pNextSlot;
    CPoolSlot* pCur = pHint;
    CPoolSlot* pBase = pPool;
    int nSize = nPoolSize;
    int nSlot = *pNext;
    int nTried = 0;
    if (nSize > 0) {
        do {
            if (pCur->m_nUsed == 0) {
                goto found;
            }
            nSlot++;
            nTried++;
            if (nSlot == nSize) {
                nSlot = 0;
                pCur = pBase;
            } else {
                pCur = pCur->GetNext();
            }
        } while (nTried < nSize);
    }
fail:
    nSlot = -1;
    g_pExoBase->m_pDebug->Write(0x513, kLogFile, kLogMsg);
    goto done;
found:
    if (nTried >= nSize) {
        goto fail;
    }
    *pNext = nSlot;
done:
    return nSlot;
}

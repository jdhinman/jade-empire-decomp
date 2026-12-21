// Function: je_ui_0056feb0
// Address:  0x0056feb0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:57:43.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056feb0
/*
 * Notes:
 * __thiscall method returning int with two unused stack arguments (ret 8). It reads the interface pointer at this+0x28, calls virtual slot 0 twice (a getter returning the interface itself), sends the first result to a range-checked handler F1(1), and sends the second to index getter F2(0x6a) which returns a container pointer. The container holds an inner object at offset +0x80 whose Init receives (1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1). Next the code loads a global pointer, dereferences the manager pointer at its +0xb4 field, calls DoState(13) and DoState(7), and tests the manager flag at +0x88. If nonzero it returns the DoState(7) result; otherwise it tail-calls DoOther(8,0) reusing the caller argument slots. The named local for the second virtual getter is needed so MSVC evaluates the virtual call before pushing F2's stack argument; without it the push is hoisted before the virtual dispatch.
 */

struct CInnerObj {
    int Init(float f1, float f2, float f3, float f4, float f5, int n6);
};

struct CContainer {
    char m_pad00[0x80];
    CInnerObj m_inner;
};

struct CBase {
    virtual CBase* V0();
    char F1(int n);
    CContainer* F2(int nIndex);
};

struct CInner {
    char m_pad00[0x88];
    int m_nFlag;
    int DoState(int nState);
    int DoOther(int nA, int nB);
};

struct COuter {
    char m_pad00[0xb4];
    CInner* m_pInner;
};

extern COuter* g_pOuter;

struct CClient {
    char m_pad00[0x28];
    CBase* m_pBase;
    int Update(int nA, int nB);
};

int CClient::Update(int nA, int nB) {
    m_pBase->V0()->F1(1);
    CBase* pThing = m_pBase->V0();
    CContainer* pObj = pThing->F2(0x6a);
    pObj->m_inner.Init(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1);

    g_pOuter->m_pInner->DoState(0xd);
    int nResult = g_pOuter->m_pInner->DoState(7);
    if (g_pOuter->m_pInner->m_nFlag != 0) {
        return nResult;
    }
    return g_pOuter->m_pInner->DoOther(8, 0);
}

// Function: je_crt_00401840
// Address:  0x00401840 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:54:53.426Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00401840
/*
 * Notes:
 * Advances a ring cursor over an array of 4-byte object ids and returns a live game object. this in ECX, no stack args, result in EAX. Layout: count at +0, unused/alloc at +4, element pointer at +8, cursor at +0xc. Empty lists return 0 immediately. The cursor preincrements and wraps to 0 when it reaches count. Get asserts with exobase.h line 0x72b through g_pExoBase+8 when the index is out of range, matching CExoArrayList bounds checks. The id is copied into a stack local with a self-assignment guard, then looked up by the manager at g_pExoBase+0xa0. The object is returned only when virtual Query at vtable+0xa8 equals 1; otherwise the function returns 0. Caller 0x004026a0 uses this as a scan step. Mods that change the ring layout or the Query slot will break party/AI iteration. The two prior giveups misread the [esp+8] compare as a hidden argument; it is the address of the local id during the inlined assignment.
 */

class ObjectId {
public:
    unsigned int v;
    ObjectId& operator=(const ObjectId& o) {
        if (this != &o) {
            v = o.v;
        }
        return *this;
    }
};
struct CAssertHandler {
    void AssertFail(int nLine, const char* szFile, const char* szMsg);
};
struct CGameObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual int Query();
};
struct CGameMgr {
    char pad[0xa0];
    CGameObj* Find(ObjectId* pId);
};
struct CExoBase {
    char pad[8];
    CAssertHandler* m_pAssert;
    char pad2[0xa0 - 12];
    CGameMgr* m_pGame;
};
extern CExoBase* g_pExoBase;
struct Obj401840 {
    int m_nCount;
    int m_nAlloc;
    ObjectId* m_pElements;
    int m_nIndex;
    ObjectId& Get(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pAssert->AssertFail(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
    CGameObj* Next();
};
CGameObj* Obj401840::Next() {
    if (m_nCount == 0) {
        return 0;
    }
    m_nIndex++;
    if (m_nIndex >= m_nCount) {
        m_nIndex = 0;
    }
    ObjectId id;
    id = Get(m_nIndex);
    CExoBase* pBase = g_pExoBase;
    CGameMgr* pGame = pBase->m_pGame;
    ObjectId* pId = &id;
    CGameObj* p = pGame->Find(pId);
    if (p) {
        if (p->Query() == 1) {
            return p;
        }
    }
    return 0;
}

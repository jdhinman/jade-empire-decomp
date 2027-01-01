// Function: je_anim_004fe7c0
// Address:  0x004fe7c0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:36.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe7c0
/*
 * Notes:
 * Animation holder release at 0x004FE7C0. this is ECX, no stack arguments, plain ret. The holder keeps an owned object pointer at +0 and a helper pointer at +0x1C. If both are non-null it calls BindHelper at 0x006174A0 with helper then object, reloads the object pointer, and if it is still non-null invokes virtual Release(1) through the object's first vtable slot. Regardless of those guards it stores null at +0. Callers 0x004FD620 and 0x004FD670 use this during teardown. The helper is allowed to clear or replace the object; that is why the pointer is reloaded before the virtual call. Modders must not skip the final null store, or later teardown will double-release.
 */

void BindHelper(void* pHelper, void* pObj);
struct CAnimObj {
    virtual void Release(int nFlag);
};
struct CAnimHolder {
    CAnimObj* m_pObj;
    char m_pad[0x18];
    void* m_pHelper;
    void ReleaseOwned();
};
void CAnimHolder::ReleaseOwned() {
    if (m_pHelper != 0 && m_pObj != 0) {
        BindHelper(m_pHelper, m_pObj);
        if (m_pObj)
            m_pObj->Release(1);
    }
    m_pObj = 0;
}

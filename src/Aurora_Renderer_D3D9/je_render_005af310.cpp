// Function: je_render_005af310
// Address:  0x005af310 (288 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:19:43.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af310
/*
 * Notes:
 * Renderer model method that attaches or clears a supermodel / animation / override resource at CModel+0x22C. If szName is null, empty, or fails the name check (0x006B56CC), it clears m_p22C; otherwise it loads the resource via 0x0059CD00, rejects it (returning 0 and releasing via 0x00599690) if vtable+0x2C returns true, releases any previous m_p22C, and assigns the new handle. When a non-null resource is installed, it gathers all mesh nodes under root m_p6C (+0x6C) into a temporary CExoArrayList via 0x005ADFB0 and invokes vtable+0x08(1) on each mesh +0x3C subobject to invalidate cached state before returning 1. Modders swapping character supermodels or animations can trace attachment failures through vtable+0x2C and 0x0059CD00.
 */

typedef int int32_t;

template <class T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nCount = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct CAnim {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual bool IsInvalid();
};

struct CSub3C {
    virtual void V00();
    virtual void V04();
    virtual void SetDirty(int32_t nFlag);
};

struct CMesh {
    char m_pad0[0x3c];
    CSub3C* m_p3C;
};

extern int32_t __cdecl CheckName(const char* szName, const char* szNull);
extern CAnim* __cdecl LoadAnim(const char* szName);
extern void __cdecl ReleaseAnim(CAnim* pAnim);
extern void __cdecl CollectMeshes(void* pRoot, CExoArrayList<CMesh*>* pOut);

struct CModel {
    char m_pad0[0x6c];
    void* m_p6C;
    char m_pad70[0x1bc];
    CAnim* m_p22C;

    int32_t SetAnim(const char* szName);
};

int32_t CModel::SetAnim(const char* szName) {
    bool bClear = false;
    if (szName == 0 || szName[0] == '\0' || CheckName(szName, "NULL") != 0) {
        bClear = true;
    }
    CAnim* pAnim = 0;
    if (!bClear) {
        pAnim = LoadAnim(szName);
        if (pAnim == 0) {
            return 0;
        }
        if (pAnim->IsInvalid()) {
            ReleaseAnim(pAnim);
            return 0;
        }
    }
    if (m_p22C != 0) {
        ReleaseAnim(m_p22C);
        m_p22C = 0;
    }
    m_p22C = pAnim;
    if (pAnim != 0) {
        CExoArrayList<CMesh*> meshes;
        CollectMeshes(m_p6C, &meshes);
        for (int32_t i = 0; i < meshes.m_nCount; i++) {
            meshes.m_pData[i]->m_p3C->SetDirty(1);
        }
    }
    return 1;
}

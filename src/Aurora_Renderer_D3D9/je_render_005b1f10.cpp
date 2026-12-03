// Function: je_render_005b1f10
// Address:  0x005b1f10 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:29:39.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1f10
/*
 * Notes:
 * Non-virtual destructor for an Aurora D3D9 render mesh object inheriting from CBaseRenderObj. On entry (SEH state 1), it checks the primary handle pointer at this+0x00 and calls ReleaseHandle() if non-null, then unconditionally clears this+0x00 to null. Next, if the owned subobject pointer at this+0xa8 is non-null, it invokes its non-virtual destructor and frees it with operator delete. If the resource handle ID at this+0xa0 is not -1 (0xffffffff), it calls the cdecl resource free helper and resets this+0xa0 to -1. It then releases the texture reference stored at this+0xf4 through the global texture cache. Finally, the compiler-generated unwind sequence transitions to SEH state 0 to invoke delete[] on the dynamic array of 0x1c-byte elements at this+0x3c (via __ehvec_dtor), then transitions to SEH state -1 and runs the base CBaseRenderObj destructor.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CSubObj1C {
public:
    ~CSubObj1C();
    uint8_t m_pad00[0x1c];
};

class CSubObjArray {
public:
    CSubObj1C* m_pData;
    ~CSubObjArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CSubA8 {
public:
    ~CSubA8();
    uint32_t m_pad00;
};

class CTextureCache {
public:
    void Release(void* pTex);
};

extern CTextureCache* g_pTextureCache;
extern void __cdecl FreeResourceId(int32_t nResId);

class CBaseRenderObj {
public:
    ~CBaseRenderObj();
    void* m_pHandle00;
    uint8_t m_pad04[0x38];
};

class CRenderMesh : public CBaseRenderObj {
public:
    CSubObjArray m_arr3C;
    uint8_t m_pad40[0x60];
    int32_t m_nResourceA0;
    uint32_t m_padA4;
    CSubA8* m_pSubA8;
    uint8_t m_padAC[0x48];
    void* m_pTexF4;

    void ReleaseHandle();
    ~CRenderMesh();
};

CRenderMesh::~CRenderMesh() {
    if (m_pHandle00 != 0) {
        ReleaseHandle();
    }
    m_pHandle00 = 0;
    if (m_pSubA8 != 0) {
        delete m_pSubA8;
    }
    if (m_nResourceA0 != -1) {
        FreeResourceId(m_nResourceA0);
        m_nResourceA0 = -1;
    }
    g_pTextureCache->Release(m_pTexF4);
}

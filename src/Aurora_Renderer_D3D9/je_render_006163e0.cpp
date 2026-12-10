// Function: je_render_006163e0
// Address:  0x006163e0 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:37:37.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006163e0
/*
 * Notes:
 * CSceneRenderCollector::CollectRenderableNode (0x006163e0, 403 B) in Aurora_Renderer_D3D9.cpp performs frustum visibility classification on a scene mesh node, selects its render pass bucket (0..4), and enqueues its embedded renderable interface into g_aRenderBuckets.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CSceneRenderCollector* (+0x04 CRenderOwner* m_pOwner, whose root mesh node sits at +0x84).
 * - pNode (CRenderMeshNode*, [esp+4] -> EDI): candidate mesh node (+0x10 embedded CRenderableSubObject vtable/interface, +0x24 char m_szEffectName[], +0x44 CMaterialFlags* m_pMaterial with 16-bit flag word at +0x50, +0x140 float m_fAlpha).
 * - nBucket (int, [esp+8] -> ESI): initial render bucket index.
 * - pCullContext (void*, [esp+0xc]): frustum/occlusion context passed to TestNodeFrustumVisibility (0x00614070).
 * - g_bForceBucket1Enabled (0x007062c4), g_bBucket4OverrideEnabled (0x0076f8e0), g_aRenderBuckets[5] (0x0079e8c4, 12-byte CExoArrayList<void*> entries).
 * 
 * Algorithm & Side Effects:
 * - Marks the node for queuing if it is the owner's root node, has material flag bit 6 set, or IsForceRender() (vtable +0x264) returns true.
 * - For non-root nodes, runs TestNodeFrustumVisibility: result 1 calls OnVisible() (+0x248); result 2 calls OnVisible(), invokes OnPartialVisible() (+0x244) unless HasRenderFlag(0x80000) (+0x60) is set, and marks the node for queuing.
 * - When queued: if nBucket == 1, checks IsTransparentPass() (+0x1c on embedded +0x10 subobject); non-transparent moves to bucket 2, while transparent picks bucket 4 if m_fAlpha < 0.7f, material bit 15 is set, or m_szEffectName matches "CrustEffect" (via _strnicmp, 0x006c165e), else bucket 3.
 * - Applies global/material overrides: bucket 1 if g_bForceBucket1Enabled && IsSpecialBucketNode() (0x005a1810), bucket 0 if material bit 13 is set, bucket 4 if material bit 2 && g_bBucket4OverrideEnabled.
 * - Appends &pNode->m_pRenderableVtbl into g_aRenderBuckets[nBucket] (auto-growing via 0x0059a2d0) and calls OnQueuedForRender() (+0x254).
 * 
 * Compiler Codegen & Modding Notes:
 * - Explicit shift-mask testing ((m_wFlags >> nBit) & 1), m_fAlpha < 0.7f (test ah, 0x5; jnp), and binding void* pRenderable before Add() reproduce all 131 instructions byte-for-byte.
 * - Modders tuning transparency sorting thresholds (0.7f), CrustEffect special-casing, or custom render buckets can patch this routing logic directly.
 */

extern "C" int __cdecl _strnicmp(const char* s1, const char* s2, unsigned int count);

struct CMaterialFlags {
    unsigned char m_pad00[0x50];
    unsigned short m_wFlags;

    bool HasFlagBit(int nBit) { return ((m_wFlags >> nBit) & 1) != 0; }
};

class CRenderableSubObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0;
    virtual bool IsTransparentPass() = 0;
};

class CRenderMeshNode {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0a() = 0; virtual void Pad0b() = 0;
    virtual void Pad0c() = 0; virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual bool HasRenderFlag(unsigned int nFlag) = 0;
    virtual void Pad19() = 0; virtual void Pad1a() = 0; virtual void Pad1b() = 0; virtual void Pad1c() = 0;
    virtual void Pad1d() = 0; virtual void Pad1e() = 0; virtual void Pad1f() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0; virtual void Pad24() = 0;
    virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0; virtual void Pad28() = 0;
    virtual void Pad29() = 0; virtual void Pad2a() = 0; virtual void Pad2b() = 0; virtual void Pad2c() = 0;
    virtual void Pad2d() = 0; virtual void Pad2e() = 0; virtual void Pad2f() = 0; virtual void Pad30() = 0;
    virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0; virtual void Pad34() = 0;
    virtual void Pad35() = 0; virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0;
    virtual void Pad39() = 0; virtual void Pad3a() = 0; virtual void Pad3b() = 0; virtual void Pad3c() = 0;
    virtual void Pad3d() = 0; virtual void Pad3e() = 0; virtual void Pad3f() = 0; virtual void Pad40() = 0;
    virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0; virtual void Pad44() = 0;
    virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0; virtual void Pad48() = 0;
    virtual void Pad49() = 0; virtual void Pad4a() = 0; virtual void Pad4b() = 0; virtual void Pad4c() = 0;
    virtual void Pad4d() = 0; virtual void Pad4e() = 0; virtual void Pad4f() = 0; virtual void Pad50() = 0;
    virtual void Pad51() = 0; virtual void Pad52() = 0; virtual void Pad53() = 0; virtual void Pad54() = 0;
    virtual void Pad55() = 0; virtual void Pad56() = 0; virtual void Pad57() = 0; virtual void Pad58() = 0;
    virtual void Pad59() = 0; virtual void Pad5a() = 0; virtual void Pad5b() = 0; virtual void Pad5c() = 0;
    virtual void Pad5d() = 0; virtual void Pad5e() = 0; virtual void Pad5f() = 0; virtual void Pad60() = 0;
    virtual void Pad61() = 0; virtual void Pad62() = 0; virtual void Pad63() = 0; virtual void Pad64() = 0;
    virtual void Pad65() = 0; virtual void Pad66() = 0; virtual void Pad67() = 0; virtual void Pad68() = 0;
    virtual void Pad69() = 0; virtual void Pad6a() = 0; virtual void Pad6b() = 0; virtual void Pad6c() = 0;
    virtual void Pad6d() = 0; virtual void Pad6e() = 0; virtual void Pad6f() = 0; virtual void Pad70() = 0;
    virtual void Pad71() = 0; virtual void Pad72() = 0; virtual void Pad73() = 0; virtual void Pad74() = 0;
    virtual void Pad75() = 0; virtual void Pad76() = 0; virtual void Pad77() = 0; virtual void Pad78() = 0;
    virtual void Pad79() = 0; virtual void Pad7a() = 0; virtual void Pad7b() = 0; virtual void Pad7c() = 0;
    virtual void Pad7d() = 0; virtual void Pad7e() = 0; virtual void Pad7f() = 0; virtual void Pad80() = 0;
    virtual void Pad81() = 0; virtual void Pad82() = 0; virtual void Pad83() = 0; virtual void Pad84() = 0;
    virtual void Pad85() = 0; virtual void Pad86() = 0; virtual void Pad87() = 0; virtual void Pad88() = 0;
    virtual void Pad89() = 0; virtual void Pad8a() = 0; virtual void Pad8b() = 0; virtual void Pad8c() = 0;
    virtual void Pad8d() = 0; virtual void Pad8e() = 0; virtual void Pad8f() = 0; virtual void Pad90() = 0;
    virtual void OnPartialVisible() = 0;
    virtual void OnVisible() = 0;
    virtual void Pad93() = 0;
    virtual void Pad94() = 0;
    virtual void OnQueuedForRender() = 0;
    virtual void Pad96() = 0; virtual void Pad97() = 0; virtual void Pad98() = 0;
    virtual bool IsForceRender() = 0;

    unsigned char m_pad04[0xc];
    CRenderableSubObject* m_pRenderableVtbl;
    unsigned char m_pad14[0x10];
    char m_szEffectName[0x20];
    CMaterialFlags* m_pMaterial;
    unsigned char m_pad48[0xf8];
    float m_fAlpha;

    bool IsSpecialBucketNode();
};

struct CRenderOwner {
    unsigned char m_pad00[0x84];
    unsigned char m_rootNodeStorage[4];
};

struct CRenderablePtrArray {
    void** m_pElements;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);

    void Add(void* pItem) {
        if (m_nNum == m_nArraySize) {
            Allocate((m_nArraySize != 0) ? (m_nArraySize * 2) : 8);
        }
        m_pElements[m_nNum] = pItem;
        m_nNum++;
    }
};

extern "C" int __cdecl TestNodeFrustumVisibility(CRenderMeshNode* pNode, void* pCullContext);
extern int g_bForceBucket1Enabled;
extern unsigned char g_bBucket4OverrideEnabled;
extern CRenderablePtrArray g_aRenderBuckets[5];

class CSceneRenderCollector {
public:
    unsigned char m_pad00[0x4];
    CRenderOwner* m_pOwner;

    void CollectRenderableNode(CRenderMeshNode* pNode, int nBucket, void* pCullContext, int nUnusedArg);
};

void CSceneRenderCollector::CollectRenderableNode(CRenderMeshNode* pNode, int nBucket, void* pCullContext, int nUnusedArg) {
    bool bShouldQueue = false;
    bool bIsRoot = false;

    if ((void*)pNode == (void*)m_pOwner->m_rootNodeStorage) {
        bShouldQueue = true;
        bIsRoot = true;
    }

    if (pNode->m_pMaterial->HasFlagBit(6) || pNode->IsForceRender()) {
        bShouldQueue = true;
    }

    if (!bIsRoot) {
        int nVis = TestNodeFrustumVisibility(pNode, pCullContext);
        if (nVis == 1) {
            pNode->OnVisible();
        } else if (nVis == 2) {
            pNode->OnVisible();
            if (!pNode->HasRenderFlag(0x80000)) {
                pNode->OnPartialVisible();
            }
            bShouldQueue = true;
        }
    }

    if (bShouldQueue) {
        if (nBucket == 1) {
            if (((CRenderableSubObject*)&pNode->m_pRenderableVtbl)->IsTransparentPass()) {
                if (pNode->m_fAlpha < 0.7f || pNode->m_pMaterial->HasFlagBit(15)) {
                    nBucket = 4;
                } else {
                    nBucket = (_strnicmp(pNode->m_szEffectName, "CrustEffect", 11) != 0) ? 3 : 4;
                }
            } else {
                nBucket = 2;
            }
        }

        if (g_bForceBucket1Enabled != 0 && pNode->IsSpecialBucketNode()) {
            nBucket = 1;
        }

        if (pNode->m_pMaterial->HasFlagBit(13)) {
            nBucket = 0;
        }

        if (pNode->m_pMaterial->HasFlagBit(2) && g_bBucket4OverrideEnabled != 0) {
            nBucket = 4;
        }

        void* pRenderable = &pNode->m_pRenderableVtbl;
        g_aRenderBuckets[nBucket].Add(pRenderable);
        pNode->OnQueuedForRender();
    }
}

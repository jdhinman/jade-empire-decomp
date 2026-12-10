// Function: je_render_005e84a0
// Address:  0x005e84a0 (382 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:53:48.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e84a0
/*
 * Notes:
 * FlushSortedRenderQueues drains three categories of queued Aurora D3D9 render items (special per-item shader queue, shader-bucketed queues, and default bucket 0). Parameters: none (__cdecl). First, it iterates over g_pSpecialRenderItems[0..g_nSpecialRenderCount-1] (0x7ad370/0x7ad374), resolving each item's shader from m_pShaderOverride (+0x70) or fallback m_pModelRef->GetModelContext()->m_pDefaultShader (+0xf4), invoking PreparePass/BeginPass if non-null, executing virtual PreDraw (+0x98), Draw(0) (+0xa0), and PostDraw (+0x9c), and closing with EndPass. Next, it calls GetActiveShaderBuckets() and iterates active bucket indices into g_aShaderRenderQueues (base 0x79e910, 12-byte stride); for each non-empty bucket whose leading item resolves a valid shader, it draws every queued item in that bucket. Finally, it iterates g_aShaderRenderQueues[0], calling PreparePass on the first item's resolved shader when j == 0 and drawing every item via PreDraw, Draw(0), and PostDraw.
 */

struct CAurShader {
    void PreparePass();
    void BeginPass();
    void EndPass();
};

struct CAurModelContext {
    unsigned int m_pad00[61];
    CAurShader* m_pDefaultShader;
};

struct CAurModelRef {
    CAurModelContext* GetModelContext();
};

struct CAurRenderItem {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void PreDraw() = 0;
    virtual void PostDraw() = 0;
    virtual void Draw(int nPassFlags) = 0;

    CAurModelRef* m_pModelRef;
    unsigned int m_pad08[26];
    CAurShader* m_pShaderOverride;
};

struct CAurRenderQueue {
    CAurRenderItem** m_pItems;
    int m_nCount;
    int m_nCapacity;
};

struct CBucketIdList {
    int* m_pIds;
    int m_nCount;
};

extern CAurRenderItem** g_pSpecialRenderItems;
extern int g_nSpecialRenderCount;
extern CAurRenderQueue g_aShaderRenderQueues[64];

CBucketIdList* __cdecl GetActiveShaderBuckets();

void __cdecl FlushSortedRenderQueues() {
    for (int i = 0; i < g_nSpecialRenderCount; ++i) {
        CAurRenderItem* pItem = g_pSpecialRenderItems[i];
        CAurModelContext* pCtx = pItem->m_pModelRef->GetModelContext();
        CAurShader* pShader = pItem->m_pShaderOverride;
        if (pShader == 0) {
            pShader = pCtx->m_pDefaultShader;
        }
        if (pShader != 0) {
            pShader->PreparePass();
            pShader->BeginPass();
        }
        pItem->PreDraw();
        pItem->Draw(0);
        pItem->PostDraw();
        if (pShader != 0) {
            pShader->EndPass();
        }
    }
    CBucketIdList* pBuckets = GetActiveShaderBuckets();
    for (int b = 0; b < pBuckets->m_nCount; ++b) {
        int nBucketId = pBuckets->m_pIds[b];
        if (g_aShaderRenderQueues[nBucketId].m_nCount != 0) {
            CAurRenderItem* pFirst = g_aShaderRenderQueues[nBucketId].m_pItems[0];
            CAurModelContext* pCtx = pFirst->m_pModelRef->GetModelContext();
            CAurShader* pShader = pFirst->m_pShaderOverride ? pFirst->m_pShaderOverride : pCtx->m_pDefaultShader;
            if (pShader != 0) {
                for (int k = 0; k < g_aShaderRenderQueues[nBucketId].m_nCount; ++k) {
                    CAurRenderItem* pItem = g_aShaderRenderQueues[nBucketId].m_pItems[k];
                    pItem->PreDraw();
                    pItem->Draw(0);
                    pItem->PostDraw();
                }
            }
        }
    }
    for (int j = 0; j < g_aShaderRenderQueues[0].m_nCount; ++j) {
        CAurRenderItem* pItem = g_aShaderRenderQueues[0].m_pItems[j];
        CAurModelContext* pCtx = pItem->m_pModelRef->GetModelContext();
        CAurShader* pShader = pItem->m_pShaderOverride;
        if (pShader == 0) {
            pShader = pCtx->m_pDefaultShader;
        }
        if (pShader != 0 && j == 0) {
            pShader->PreparePass();
        }
        pItem->PreDraw();
        pItem->Draw(0);
        pItem->PostDraw();
    }
}

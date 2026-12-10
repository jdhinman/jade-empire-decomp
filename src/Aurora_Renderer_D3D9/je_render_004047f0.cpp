// Function: je_render_004047f0
// Address:  0x004047f0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:45.033Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004047f0
/*
 * Notes:
 * CRenderContextHolder::Shutdown decrements the global renderer context reference count (g_nContextRefCount) and destroys the owned CRenderContext pointer stored at offset +0x00 of the holder object. When the decremented reference count reaches zero, it restores g_nActiveRenderMode from g_nSavedRenderMode, invokes ResetRendererSubsystems() to tear down shared D3D9 renderer state, destroys and deletes m_pContext if non-null (calling ~CRenderContext followed by operator delete), calls NotifyRendererRelease(1) to finalize device teardown, and nulls m_pContext. When other references remain active (g_nContextRefCount != 0), it simply destroys m_pContext if non-null and clears the member pointer to zero. Writing the teardown across both branches matches MSVC 7.1's exact duplicated delete and epilogue layout.
 */

extern int g_nContextRefCount;
extern int g_nSavedRenderMode;
extern int g_nActiveRenderMode;

void ResetRendererSubsystems();
void NotifyRendererRelease(int bFinal);

struct CRenderContext {
    ~CRenderContext();
};

struct CRenderContextHolder {
    CRenderContext* m_pContext;

    void Shutdown();
};

void CRenderContextHolder::Shutdown() {
    --g_nContextRefCount;
    if (g_nContextRefCount == 0) {
        g_nActiveRenderMode = g_nSavedRenderMode;
        ResetRendererSubsystems();
        if (m_pContext != 0) {
            delete m_pContext;
        }
        NotifyRendererRelease(1);
        m_pContext = 0;
    } else {
        if (m_pContext != 0) {
            delete m_pContext;
        }
        m_pContext = 0;
    }
}

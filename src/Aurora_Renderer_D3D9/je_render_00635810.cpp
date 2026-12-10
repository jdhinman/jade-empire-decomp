// Function: je_render_00635810
// Address:  0x00635810 (308 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:46.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00635810
/*
 * Notes:
 * RecycleRenderObject (0x00635810, 308 bytes, Aurora_Renderer_D3D9.cpp) returns a render object to either the active-recycling pool or the free object pool based on its active status, trims excess pooled free objects against a dynamic high-water limit, and shrinks the free pool's backing array when over-allocated.
 * 
 * Parameters & Key Offsets:
 * - pObj (CRenderObject*, [esp+0x8] -> esi, __stdcall ret 0x4): render object with virtual destructor (vtable +0x0) and IsActive() predicate (vtable +0x4).
 * - Global pools (CRenderObjectPool: +0x00 m_pElements, +0x04 m_nLength, +0x08 m_nCapacity; SetCapacity at 0x0059A2D0):
 *   - g_aActiveRenderPool (0x007EE1CC): pool for objects where pObj->IsActive() != 0.
 *   - g_aFreeRenderPool (0x007EE110): pool for inactive objects.
 *   - g_nActiveRenderCount (int32_t, 0x007EE0F4): current active render object count used to size the free pool cap.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pObj is null.
 * 2. Appends pObj to g_aActiveRenderPool if pObj->IsActive() is non-zero, otherwise appends it to g_aFreeRenderPool (each pool doubles capacity from an initial 8 via SetCapacity when full).
 * 3. Computes nLimit = g_nActiveRenderCount * 50 clamped to [100, 1000]. If g_aFreeRenderPool.m_nLength > nLimit, deletes excess elements [nLimit .. m_nLength - 1] via virtual deleting destructor and truncates m_nLength = nLimit.
 * 4. If g_aFreeRenderPool.m_nCapacity >= 500 and m_nCapacity >= m_nLength * 4, shrinks the pool via Resize(m_nLength * 2).
 * 
 * Codegen Details:
 * - MSVC 7.1 computes * 50 using two lea instructions plus add edi, edi, inlines both Add and Resize, and optimizes the final Resize call into a sibling tail-jump to SetCapacity (0x0059A2D0).
 */

typedef signed int int32_t;

class CRenderObject {
public:
    virtual ~CRenderObject();
    virtual int32_t IsActive();
};

class CRenderObjectPool {
public:
    CRenderObject** m_pElements;
    int32_t m_nLength;
    int32_t m_nCapacity;

    void SetCapacity(int32_t nCapacity);

    void Add(CRenderObject* pObj) {
        if (m_nLength == m_nCapacity) {
            int32_t nNewCap = m_nCapacity ? (m_nCapacity * 2) : 8;
            SetCapacity(nNewCap);
        }
        m_pElements[m_nLength++] = pObj;
    }

    void Resize(int32_t nNewCap) {
        if (nNewCap < 0) {
            nNewCap = 0;
        }
        if (m_nLength > nNewCap) {
            m_nLength = nNewCap;
        }
        SetCapacity(nNewCap);
    }
};

extern int32_t g_nActiveRenderCount;
extern CRenderObjectPool g_aFreeRenderPool;
extern CRenderObjectPool g_aActiveRenderPool;

void __stdcall RecycleRenderObject(CRenderObject* pObj) {
    if (!pObj) {
        return;
    }

    if (pObj->IsActive()) {
        g_aActiveRenderPool.Add(pObj);
    } else {
        g_aFreeRenderPool.Add(pObj);
    }

    int32_t nLimit = g_nActiveRenderCount * 50;
    if (nLimit < 100) {
        nLimit = 100;
    } else if (nLimit > 1000) {
        nLimit = 1000;
    }

    if (nLimit < g_aFreeRenderPool.m_nLength) {
        for (int32_t i = nLimit; i < g_aFreeRenderPool.m_nLength; i++) {
            delete g_aFreeRenderPool.m_pElements[i];
        }
        g_aFreeRenderPool.m_nLength = nLimit;
    }

    if (g_aFreeRenderPool.m_nCapacity >= 500 &&
        g_aFreeRenderPool.m_nCapacity >= g_aFreeRenderPool.m_nLength * 4) {
        g_aFreeRenderPool.Resize(g_aFreeRenderPool.m_nLength * 2);
    }
}

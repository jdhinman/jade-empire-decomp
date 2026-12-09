// Function: je_render_00616650
// Address:  0x00616650 (1176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:45:59.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00616650
/*
 * Notes:
 * CAuroraRenderScene::~CAuroraRenderScene() tears down an Aurora D3D9 render scene object derived from CAuroraSceneBase (size 0x10 bytes), releasing scene-owned dynamic arrays and clearing all global render-queue / bucket pools before unwinding the five member CAuroraArray<void*> subobjects and restoring the base class vtable.
 * 
 * Class layout and C++ EH unwind states:
 * - Base CAuroraSceneBase (+0x00, size 0x10, EH state 0): inline virtual destructor restores base vtable pointer (0x70c538).
 * - m_array10 (+0x10, size 0xc, EH state 1): CAuroraArray<void*> (m_pData, m_nNum, m_nAllocated).
 * - m_array1C (+0x1c, size 0xc, EH state 2): CAuroraArray<void*>.
 * - m_array28 (+0x28, size 0xc, EH state 3): CAuroraArray<void*>.
 * - m_array34 (+0x34, size 0xc, EH state 4): CAuroraArray<void*>.
 * - m_array40 (+0x40, size 0xc, EH state 5): CAuroraArray<void*>.
 * 
 * Algorithm and side effects:
 * 1. Sets the derived vtable pointer (0x70c588), activates EH state 5, and calls ReleaseSceneResources() to release active scene handles.
 * 2. Explicitly clears the five member arrays via SetSize(0) in order: m_array28, m_array34, m_array40, m_array10, m_array1C.
 * 3. Explicitly clears global renderer pools via SetSize(0):
 *    - g_renderPoolMain (0x7ad370),
 *    - all 5,000 buckets in g_renderBucketTable[5000] (0x79e910..0x7ad370, 12 bytes each),
 *    - g_renderPoolA (0x79e8ac), g_renderPoolB (0x79e87c), g_renderPoolC (0x79e894), g_renderPoolD (0x79e8a0),
 *    - all 5 stage arrays in g_renderStagePools[5] (0x79e8c4..0x79e900),
 *    - g_renderPoolE (0x79e8b8).
 * 4. Runs the member destructors ~CAuroraArray() in reverse declaration order (m_array40 down to m_array10, decrementing EH states 4..0) and restores the base class vtable before tearing down the SEH frame.
 * 
 * Compiler codegen details (MSVC 7.1 /O2 /G7 /EHsc):
 * Inlining BioWare's CAuroraArray<T>::Allocate(0) (which saves pOld = m_pData before computing nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum and branches on nNewSize == 0) produces the characteristic branchless min(0, m_nNum) sequence (`cmp; setg cl; sub ecx, 1; and ecx, reg`) with a residual guarded copy loop and `if (pOld) delete[] pOld;`, matching the exact register coloring (edi/edx/eax) across all 13 array clears.
 */

template <typename T>
struct CAuroraArray {
    T* m_pData;
    int m_nNum;
    int m_nAllocated;

    ~CAuroraArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }

    void Allocate(int nNewSize) {
        T* pOld = m_pData;
        int nCopy = (nNewSize < m_nNum) ? nNewSize : m_nNum;
        if (nNewSize == 0) {
            m_nAllocated = 0;
            m_pData = 0;
        } else {
            m_pData = new T[nNewSize];
            if (!m_pData) {
                m_pData = pOld;
                return;
            }
            m_nAllocated = nNewSize;
        }
        for (int i = 0; i < nCopy; ++i) {
            m_pData[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int nNewSize) {
        Allocate(nNewSize);
        m_nNum = nNewSize;
    }
};

extern CAuroraArray<void*> g_renderPoolMain;
extern CAuroraArray<void*> g_renderBucketTable[5000];
extern CAuroraArray<void*> g_renderPoolA;
extern CAuroraArray<void*> g_renderPoolB;
extern CAuroraArray<void*> g_renderPoolC;
extern CAuroraArray<void*> g_renderPoolD;
extern CAuroraArray<void*> g_renderStagePools[5];
extern CAuroraArray<void*> g_renderPoolE;

struct CAuroraSceneBase {
    unsigned char m_pad04[0x0c];

    virtual ~CAuroraSceneBase() {}
};

struct CAuroraRenderScene : public CAuroraSceneBase {
    CAuroraArray<void*> m_array10;
    CAuroraArray<void*> m_array1C;
    CAuroraArray<void*> m_array28;
    CAuroraArray<void*> m_array34;
    CAuroraArray<void*> m_array40;

    void ReleaseSceneResources();
    virtual ~CAuroraRenderScene();
};

CAuroraRenderScene::~CAuroraRenderScene() {
    ReleaseSceneResources();

    m_array28.SetSize(0);
    m_array34.SetSize(0);
    m_array40.SetSize(0);
    m_array10.SetSize(0);
    m_array1C.SetSize(0);

    g_renderPoolMain.SetSize(0);
    for (int i = 0; i < 5000; ++i) {
        g_renderBucketTable[i].SetSize(0);
    }

    g_renderPoolA.SetSize(0);
    g_renderPoolB.SetSize(0);
    g_renderPoolC.SetSize(0);
    g_renderPoolD.SetSize(0);
    for (int j = 0; j < 5; ++j) {
        g_renderStagePools[j].SetSize(0);
    }
    g_renderPoolE.SetSize(0);
}

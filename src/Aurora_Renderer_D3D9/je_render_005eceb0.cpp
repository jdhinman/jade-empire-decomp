// Function: je_render_005eceb0
// Address:  0x005eceb0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:14:32.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eceb0
/*
 * Notes:
 * CRenderScene::PrewarmEmitters pre-simulates all particle emitters in the current scene graph by advancing each one 10 seconds (100 fixed steps of 0.1f seconds). It allocates an empty 12-byte CExoArrayList<CParticleSystem*> on the stack under an EH guard (state 0), dereferences the scene graph pointer at offset +0x448, and invokes virtual slot +0x2c (CollectEmitters) to populate the list. For each collected emitter pointer, it runs a tight inner loop of 100 iterations calling CParticleSystem::Update(0.1f) (IEEE-754 float 0x3dcccccd). On exit, the inline CExoArrayList destructor resets the EH state to -1 and frees m_pData via delete[] if non-null. Modders optimizing area load times or adjusting particle warm-up behavior can tune either the iteration count (100) or the step delta (0.1f) here to change how mature particle effects appear immediately upon entering a scene.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CParticleSystem {
public:
    void Update(float fDelta);
};

template <class T>
class CExoArrayList {
public:
    T* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    CExoArrayList() {
        m_nNum = 0;
        m_nAlloc = 0;
        m_pData = 0;
    }
    ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CSceneGraph {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void CollectEmitters(CExoArrayList<CParticleSystem*>* pOut);
};

class CRenderScene {
public:
    uint8_t m_pad00[0x448];
    CSceneGraph* m_pGraph;

    void PrewarmEmitters();
};

void CRenderScene::PrewarmEmitters() {
    CExoArrayList<CParticleSystem*> list;
    m_pGraph->CollectEmitters(&list);
    for (int32_t i = 0; i < list.m_nNum; ++i) {
        CParticleSystem* pSys = list.m_pData[i];
        for (int32_t step = 0; step < 100; ++step) {
            pSys->Update(0.1f);
        }
    }
}

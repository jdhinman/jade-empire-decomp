// Function: je_render_005b5840
// Address:  0x005b5840 (1379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:40:55.827Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5840
/*
 * Notes:
 * CAurObject::~CAurObject (0x005b5840) is the primary destructor for Aurora Engine renderable scene objects, tearing down animations, parent-child links, reference-counted geometry parts (`CAurPart`), render buffers, shader/light/physics subobjects, the global active object registry (`g_aAllAurObjects`), and all 14 SEH-guarded member and multiple-inheritance base subobjects.
 * 
 * Class Hierarchy & Key Offsets:
 * - Multiple inheritance: inherits from `CAurSceneNode` at +0x00 (primary vtable 0x00706a00 / derived 0x00707078, embedding `CAurBaseSubObject` at +0x04 with non-inlined dtor 0x005b1b10) and `CAurRenderInterface` at +0x10 (secondary vtable 0x0070630c / derived 0x00707050).
 * - Embedded `CAurEmbeddedState` at +0x19C (virtual dtor vtable 0x00706308).
 * - 10 `CAurArray<T>` members (`T* m_pElements` +0x00, `int32_t m_nCount` +0x04, `int32_t m_nAllocated` +0x08): `m_aAnimRefs` (+0x50, 8-byte `SAurAnimRef`), `m_aExtraRefs` (+0x5C), `m_aParts` (+0x158), `m_aTransforms` (+0x164), `m_aMeshGroups` (+0x170), `m_aSkinNodes` (+0x17C), `m_aEmitterRefs` (+0x188), `m_aBuffersA` (+0x214), `m_aBuffersB` (+0x220), `m_aMaterialRefs` (+0x240), `m_aEffectRefs` (+0x268).
 * - Direct pointers/flags: `m_pMainPart` (+0x44), `m_pHeadPart` (+0x48), `m_pShadowPart` (+0x4C), `m_pParent` (+0x68), `m_pAttachment` (+0x6C), `m_bOwnsModel` (+0x129), `m_pPhysicsProxy` (+0x208), `m_pModel` (+0x20C), `m_pRenderData` (+0x22C), `m_pLightData` (+0x274), `m_pShader` (+0x280).
 * 
 * Algorithm & Side Effects:
 * 1. Decrements global `g_nAurObjectCount` (0x0076ed2c), calls `FlushAnimations(10, 0)` (0x006036b0) and `SetBlendParameters(0, 1.0f, 0, 0, -1.0f, 0)` (0x0060d2f0).
 * 2. If `m_pParent` is non-null, calls `m_pParent->RemoveChild(this)` (vtable +0x114), clears `m_pParent`, and fires `OnObjectEvent(7, &nDetachEvent)` (vtable +0x230, `nDetachEvent = 3`).
 * 3. Deletes `m_pModel` if `m_bOwnsModel && m_pModel`, resets both, and deletes `m_pAttachment`.
 * 4. Releases reference counts (`--pPart->m_nRefCount == 0` -> `FreeAurPart` 0x005b4f70) for all entries in `m_aParts`, clears `m_aParts` and `m_aTransforms`, and releases `m_pMainPart`, `m_pHeadPart`, and `m_pShadowPart`.
 * 5. Frees and nulls element buffers in `m_aBuffersA` and `m_aBuffersB`, clears both arrays, releases `m_pRenderData` (0x00599690), unregisters `this` from global `g_aAllAurObjects` (0x0076ed50), releases `m_pShader` via `g_pAurShaderManager->ReleaseShader` (0x0062f850), deletes `m_pLightData` and `m_pPhysicsProxy`, and releases and clears `m_aAnimRefs`.
 * 6. Unwinds all 14 EH states (states 13 down to -1), destroying the 11 array members, embedded virtual subobject (+0x19C), secondary base (+0x10), and primary base (+0x00/+0x04).
 * 
 * Compiler / Codegen Notes:
 * - Marking `CAurArray::Allocate`, `Clear`, `Find`, and `Remove` `__forceinline` matches MSVC 7.1 `/G7` inlining of all six `Allocate(0)` calls (with `(m_nCount <= nSize) ? m_nCount : nSize` producing `setg cl; sub ecx, 1; and ecx, eax`), global `ebp = -1` / `ebx = 0` coloring, and shrink-wrapped `edi`.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

template <typename T>
class CAurArray {
public:
    T* m_pElements;
    int32_t m_nCount;
    int32_t m_nAllocated;

    ~CAurArray() {
        if (m_pElements) {
            delete[] m_pElements;
        }
    }

    __forceinline void Allocate(int32_t nSize) {
        T* pOld = m_pElements;
        m_nAllocated = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int32_t nCopy = (m_nCount <= nSize) ? m_nCount : nSize;
        for (int32_t i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    __forceinline void Clear() {
        Allocate(0);
        m_nCount = 0;
    }

    __forceinline int32_t Find(const T& rVal) const {
        for (int32_t i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == rVal) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(const T& rVal) {
        int32_t nIndex = Find(rVal);
        m_nCount--;
        for (int32_t i = nIndex; i < m_nCount; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
        if (m_nCount == 0) {
            Clear();
        }
    }
};

class CAurPart {
public:
    uint8_t m_pad00[0x54];
    int32_t m_nRefCount;
};

extern "C" void __cdecl FreeAurPart(CAurPart* pPart);
static inline void ReleaseAurPart(CAurPart* pPart) {
    if (pPart) {
        if (--pPart->m_nRefCount == 0) {
            FreeAurPart(pPart);
        }
    }
}
extern "C" void __cdecl ReleaseAurRenderData(void* pRenderData);

struct SAurAnimRef {
    CAurPart* m_pPart;
    uint32_t m_nFlags;
};

class CAurModel {
public:
    virtual ~CAurModel();
};

class CAurAttachment {
public:
    virtual ~CAurAttachment();
};

class CAurLightData {
public:
    virtual ~CAurLightData();
};

class CAurPhysicsProxy {
public:
    virtual ~CAurPhysicsProxy();
};

class CAurEmbeddedState {
public:
    virtual ~CAurEmbeddedState() {}
};

class CAurShaderManager {
public:
    void ReleaseShader(void* pShader);
};

extern CAurShaderManager* g_pAurShaderManager;

class CAurObject;

class CAurParentNode {
public:
    virtual void ParentMethod_0();
    virtual void ParentMethod_1();
    virtual void ParentMethod_2();
    virtual void ParentMethod_3();
    virtual void ParentMethod_4();
    virtual void ParentMethod_5();
    virtual void ParentMethod_6();
    virtual void ParentMethod_7();
    virtual void ParentMethod_8();
    virtual void ParentMethod_9();
    virtual void ParentMethod_10();
    virtual void ParentMethod_11();
    virtual void ParentMethod_12();
    virtual void ParentMethod_13();
    virtual void ParentMethod_14();
    virtual void ParentMethod_15();
    virtual void ParentMethod_16();
    virtual void ParentMethod_17();
    virtual void ParentMethod_18();
    virtual void ParentMethod_19();
    virtual void ParentMethod_20();
    virtual void ParentMethod_21();
    virtual void ParentMethod_22();
    virtual void ParentMethod_23();
    virtual void ParentMethod_24();
    virtual void ParentMethod_25();
    virtual void ParentMethod_26();
    virtual void ParentMethod_27();
    virtual void ParentMethod_28();
    virtual void ParentMethod_29();
    virtual void ParentMethod_30();
    virtual void ParentMethod_31();
    virtual void ParentMethod_32();
    virtual void ParentMethod_33();
    virtual void ParentMethod_34();
    virtual void ParentMethod_35();
    virtual void ParentMethod_36();
    virtual void ParentMethod_37();
    virtual void ParentMethod_38();
    virtual void ParentMethod_39();
    virtual void ParentMethod_40();
    virtual void ParentMethod_41();
    virtual void ParentMethod_42();
    virtual void ParentMethod_43();
    virtual void ParentMethod_44();
    virtual void ParentMethod_45();
    virtual void ParentMethod_46();
    virtual void ParentMethod_47();
    virtual void ParentMethod_48();
    virtual void ParentMethod_49();
    virtual void ParentMethod_50();
    virtual void ParentMethod_51();
    virtual void ParentMethod_52();
    virtual void ParentMethod_53();
    virtual void ParentMethod_54();
    virtual void ParentMethod_55();
    virtual void ParentMethod_56();
    virtual void ParentMethod_57();
    virtual void ParentMethod_58();
    virtual void ParentMethod_59();
    virtual void ParentMethod_60();
    virtual void ParentMethod_61();
    virtual void ParentMethod_62();
    virtual void ParentMethod_63();
    virtual void ParentMethod_64();
    virtual void ParentMethod_65();
    virtual void ParentMethod_66();
    virtual void ParentMethod_67();
    virtual void ParentMethod_68();
    virtual void RemoveChild(CAurObject* pChild);
};

class CAurBaseSubObject {
public:
    uint8_t m_pad00[0x0C];
    ~CAurBaseSubObject();
};

class CAurSceneNode {
public:
    virtual ~CAurSceneNode() {}
    virtual void BaseVirtualOp_1();
    virtual void BaseVirtualOp_2();
    virtual void BaseVirtualOp_3();
    virtual void BaseVirtualOp_4();
    virtual void BaseVirtualOp_5();
    virtual void BaseVirtualOp_6();
    virtual void BaseVirtualOp_7();
    virtual void BaseVirtualOp_8();
    virtual void BaseVirtualOp_9();
    virtual void BaseVirtualOp_10();
    virtual void BaseVirtualOp_11();
    virtual void BaseVirtualOp_12();
    virtual void BaseVirtualOp_13();
    virtual void BaseVirtualOp_14();
    virtual void BaseVirtualOp_15();
    virtual void BaseVirtualOp_16();
    virtual void BaseVirtualOp_17();
    virtual void BaseVirtualOp_18();
    virtual void BaseVirtualOp_19();
    virtual void BaseVirtualOp_20();
    virtual void BaseVirtualOp_21();
    virtual void BaseVirtualOp_22();
    virtual void BaseVirtualOp_23();
    virtual void BaseVirtualOp_24();
    virtual void BaseVirtualOp_25();
    virtual void BaseVirtualOp_26();
    virtual void BaseVirtualOp_27();
    virtual void BaseVirtualOp_28();
    virtual void BaseVirtualOp_29();
    virtual void BaseVirtualOp_30();
    virtual void BaseVirtualOp_31();
    virtual void BaseVirtualOp_32();
    virtual void BaseVirtualOp_33();
    virtual void BaseVirtualOp_34();
    virtual void BaseVirtualOp_35();
    virtual void BaseVirtualOp_36();
    virtual void BaseVirtualOp_37();
    virtual void BaseVirtualOp_38();
    virtual void BaseVirtualOp_39();
    virtual void BaseVirtualOp_40();
    virtual void BaseVirtualOp_41();
    virtual void BaseVirtualOp_42();
    virtual void BaseVirtualOp_43();
    virtual void BaseVirtualOp_44();
    virtual void BaseVirtualOp_45();
    virtual void BaseVirtualOp_46();
    virtual void BaseVirtualOp_47();
    virtual void BaseVirtualOp_48();
    virtual void BaseVirtualOp_49();
    virtual void BaseVirtualOp_50();
    virtual void BaseVirtualOp_51();
    virtual void BaseVirtualOp_52();
    virtual void BaseVirtualOp_53();
    virtual void BaseVirtualOp_54();
    virtual void BaseVirtualOp_55();
    virtual void BaseVirtualOp_56();
    virtual void BaseVirtualOp_57();
    virtual void BaseVirtualOp_58();
    virtual void BaseVirtualOp_59();
    virtual void BaseVirtualOp_60();
    virtual void BaseVirtualOp_61();
    virtual void BaseVirtualOp_62();
    virtual void BaseVirtualOp_63();
    virtual void BaseVirtualOp_64();
    virtual void BaseVirtualOp_65();
    virtual void BaseVirtualOp_66();
    virtual void BaseVirtualOp_67();
    virtual void BaseVirtualOp_68();
    virtual void BaseVirtualOp_69();
    virtual void BaseVirtualOp_70();
    virtual void BaseVirtualOp_71();
    virtual void BaseVirtualOp_72();
    virtual void BaseVirtualOp_73();
    virtual void BaseVirtualOp_74();
    virtual void BaseVirtualOp_75();
    virtual void BaseVirtualOp_76();
    virtual void BaseVirtualOp_77();
    virtual void BaseVirtualOp_78();
    virtual void BaseVirtualOp_79();
    virtual void BaseVirtualOp_80();
    virtual void BaseVirtualOp_81();
    virtual void BaseVirtualOp_82();
    virtual void BaseVirtualOp_83();
    virtual void BaseVirtualOp_84();
    virtual void BaseVirtualOp_85();
    virtual void BaseVirtualOp_86();
    virtual void BaseVirtualOp_87();
    virtual void BaseVirtualOp_88();
    virtual void BaseVirtualOp_89();
    virtual void BaseVirtualOp_90();
    virtual void BaseVirtualOp_91();
    virtual void BaseVirtualOp_92();
    virtual void BaseVirtualOp_93();
    virtual void BaseVirtualOp_94();
    virtual void BaseVirtualOp_95();
    virtual void BaseVirtualOp_96();
    virtual void BaseVirtualOp_97();
    virtual void BaseVirtualOp_98();
    virtual void BaseVirtualOp_99();
    virtual void BaseVirtualOp_100();
    virtual void BaseVirtualOp_101();
    virtual void BaseVirtualOp_102();
    virtual void BaseVirtualOp_103();
    virtual void BaseVirtualOp_104();
    virtual void BaseVirtualOp_105();
    virtual void BaseVirtualOp_106();
    virtual void BaseVirtualOp_107();
    virtual void BaseVirtualOp_108();
    virtual void BaseVirtualOp_109();
    virtual void BaseVirtualOp_110();
    virtual void BaseVirtualOp_111();
    virtual void BaseVirtualOp_112();
    virtual void BaseVirtualOp_113();
    virtual void BaseVirtualOp_114();
    virtual void BaseVirtualOp_115();
    virtual void BaseVirtualOp_116();
    virtual void BaseVirtualOp_117();
    virtual void BaseVirtualOp_118();
    virtual void BaseVirtualOp_119();
    virtual void BaseVirtualOp_120();
    virtual void BaseVirtualOp_121();
    virtual void BaseVirtualOp_122();
    virtual void BaseVirtualOp_123();
    virtual void BaseVirtualOp_124();
    virtual void BaseVirtualOp_125();
    virtual void BaseVirtualOp_126();
    virtual void BaseVirtualOp_127();
    virtual void BaseVirtualOp_128();
    virtual void BaseVirtualOp_129();
    virtual void BaseVirtualOp_130();
    virtual void BaseVirtualOp_131();
    virtual void BaseVirtualOp_132();
    virtual void BaseVirtualOp_133();
    virtual void BaseVirtualOp_134();
    virtual void BaseVirtualOp_135();
    virtual void BaseVirtualOp_136();
    virtual void BaseVirtualOp_137();
    virtual void BaseVirtualOp_138();
    virtual void BaseVirtualOp_139();
    virtual void OnObjectEvent(int32_t nEventType, void* pEventData);

    CAurBaseSubObject m_oNodeSubObject;
};

class CAurRenderInterface {
public:
    virtual ~CAurRenderInterface() {}
};

extern int32_t g_nAurObjectCount;
extern CAurArray<CAurObject*> g_aAllAurObjects;

class CAurObject : public CAurSceneNode, public CAurRenderInterface {
public:
    uint8_t m_pad14[0x44 - 0x14];
    CAurPart* m_pMainPart;
    CAurPart* m_pHeadPart;
    CAurPart* m_pShadowPart;
    CAurArray<SAurAnimRef> m_aAnimRefs;
    CAurArray<void*> m_aExtraRefs;
    CAurParentNode* m_pParent;
    CAurAttachment* m_pAttachment;
    uint8_t m_pad70[0x129 - 0x70];
    uint8_t m_bOwnsModel;
    uint8_t m_pad12A[0x158 - 0x12A];
    CAurArray<CAurPart*> m_aParts;
    CAurArray<void*> m_aTransforms;
    CAurArray<void*> m_aMeshGroups;
    CAurArray<void*> m_aSkinNodes;
    CAurArray<void*> m_aEmitterRefs;
    uint8_t m_pad194[0x19C - 0x194];
    CAurEmbeddedState m_oEmbeddedState;
    uint8_t m_pad1A0[0x208 - 0x1A0];
    CAurPhysicsProxy* m_pPhysicsProxy;
    CAurModel* m_pModel;
    uint8_t m_pad210[0x04];
    CAurArray<char*> m_aBuffersA;
    CAurArray<char*> m_aBuffersB;
    void* m_pRenderData;
    uint8_t m_pad230[0x240 - 0x230];
    CAurArray<void*> m_aMaterialRefs;
    uint8_t m_pad24C[0x268 - 0x24C];
    CAurArray<void*> m_aEffectRefs;
    CAurLightData* m_pLightData;
    uint8_t m_pad278[0x280 - 0x278];
    void* m_pShader;

    void FlushAnimations(int32_t nPriority, int32_t bForce);
    void SetBlendParameters(int32_t nArg0, float fBlendIn, int32_t nArg2, int32_t nArg3, float fBlendOut, int32_t nArg5);

    virtual ~CAurObject();
};

CAurObject::~CAurObject() {
    g_nAurObjectCount--;
    FlushAnimations(10, 0);
    SetBlendParameters(0, 1.0f, 0, 0, -1.0f, 0);

    int32_t nDetachEvent = 3;
    if (m_pParent) {
        m_pParent->RemoveChild(this);
        m_pParent = 0;
        CAurSceneNode* pSelf = this;
        pSelf->OnObjectEvent(7, &nDetachEvent);
    }

    if (m_bOwnsModel && m_pModel) {
        delete m_pModel;
    }
    m_pModel = 0;
    m_bOwnsModel = 0;

    if (m_pAttachment) {
        delete m_pAttachment;
        m_pAttachment = 0;
    }

    for (int32_t i = 0; i < m_aParts.m_nCount; i++) {
        CAurPart* pPart = m_aParts.m_pElements[i];
        if (--pPart->m_nRefCount == 0) {
            FreeAurPart(pPart);
        }
    }
    m_aParts.Clear();
    m_aTransforms.Clear();

    ReleaseAurPart(m_pMainPart);
    ReleaseAurPart(m_pHeadPart);
    ReleaseAurPart(m_pShadowPart);

    for (int32_t i = 0; i < m_aBuffersA.m_nCount; i++) {
        delete[] m_aBuffersA.m_pElements[i];
        m_aBuffersA.m_pElements[i] = 0;
    }
    m_aBuffersA.Clear();

    for (int32_t i = 0; i < m_aBuffersB.m_nCount; i++) {
        delete[] m_aBuffersB.m_pElements[i];
        m_aBuffersB.m_pElements[i] = 0;
    }
    m_aBuffersB.Clear();

    if (m_pRenderData) {
        ReleaseAurRenderData(m_pRenderData);
        m_pRenderData = 0;
    }

    g_aAllAurObjects.Remove(this);

    if (m_pShader) {
        g_pAurShaderManager->ReleaseShader(m_pShader);
        m_pShader = 0;
    }

    if (m_pLightData) {
        delete m_pLightData;
        m_pLightData = 0;
    }

    if (m_pPhysicsProxy) {
        delete m_pPhysicsProxy;
        m_pPhysicsProxy = 0;
    }

    for (int32_t i = 0; i < m_aAnimRefs.m_nCount; i++) {
        CAurPart* pPart = m_aAnimRefs.m_pElements[i].m_pPart;
        if (--pPart->m_nRefCount == 0) {
            FreeAurPart(pPart);
        }
    }
    m_aAnimRefs.Clear();
}

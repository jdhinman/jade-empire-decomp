// Function: je_render_005b3800
// Address:  0x005b3800 (670 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:00:06.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b3800
/*
 * Notes:
 * CAurNode::~CAurNode (0x005b3800, 670 bytes) is the base scene-graph node destructor in Jade Empire's Aurora D3D9 renderer, performing manual bitmask-RTTI polymorphic destruction of child nodes and releasing the node's child array.
 * 
 * Parameters and key structures:
 * - this (ECX): CAurNode containing uint32_t m_nNodeType (+0x00, non-virtual bitmask type header) and CAurArray<CAurNode*> m_aChildren (+0x2c: T* m_pElements at +0x2c, int32_t m_nCount at +0x30).
 * - g_nAurNodeCount (0x76ed20): global live CAurNode instance counter decremented on destruction.
 * 
 * Algorithm and side effects:
 * 1. If m_nNodeType is non-zero, invokes CleanupNodeResources (0x5ab830) to detach renderer resources for the node, then clears m_nNodeType to 0.
 * 2. Iterates m_aChildren in reverse (while (i) { --i; ... }), reading m_aChildren.m_pElements[i]->m_nNodeType and dispatching across 14 subtype bitmasks (Light 0x3, Reference 0x9, Emitter 0x5, Camera 0x11, SkinMesh 0x221, DanglyMesh 0x61, AABB 0x401, AnimMesh 0x821, TriMesh 0x21, WalkMesh 0x1001, 0x6001, 0xa001, 0x22001, Sound 0x40001) via typed AsXxx() downcast helpers and operator delete, falling back to deleting the base CAurNode pointer. Subtypes without custom destructors share the recursive ~CAurNode tail; specialized subtypes invoke their respective non-virtual destructors before operator delete.
 * 3. Calls m_aChildren.Allocate(0) to clear the child buffer, decrements g_nAurNodeCount, and unwinds m_aChildren's destructor under a single-state SEH frame.
 * 
 * Compiler details:
 * Compiled with MSVC 7.1 (/O2 /EHsc /G7). Indexing m_aChildren.m_pElements[i] directly in each branch (rather than caching a local CAurNode* pointer) causes MSVC to CSE the pointer into ESI once while still reloading [esi] inside AsXxx() on branches 2..14 and retaining the null-check before recursive delete in the else branch. Marking CAurArray::Allocate __forceinline keeps it inlined under /G7.
 */

extern int32_t g_nAurNodeCount;

template <typename T>
struct CAurArray {
    T* m_pElements;   // +0x00
    int32_t m_nCount; // +0x04

    ~CAurArray() {
        delete[] m_pElements;
    }

    __forceinline void Allocate(int32_t nSize) {
        T* pOld = m_pElements;
        int32_t nOldCount = m_nCount;
        m_nCount = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int32_t nCopy = (nOldCount <= nSize) ? nOldCount : nSize;
        for (int32_t i = 0; i < nCopy; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }
};

class CAurNodeLight;
class CAurNodeReference;
class CAurNodeEmitter;
class CAurNodeCamera;
class CAurNodeSkinMesh;
class CAurNodeDanglyMesh;
class CAurNodeAabb;
class CAurNodeAnimMesh;
class CAurNodeTriMesh;
class CAurNodeWalkMesh;
class CAurNodeFlag6001;
class CAurNodeFlagA001;
class CAurNodeFlag22001;
class CAurNodeSound;

class CAurNode {
public:
    uint32_t m_nNodeType;              // +0x00
    unsigned char m_pad04[0x28];
    CAurArray<CAurNode*> m_aChildren;  // +0x2c

    ~CAurNode();
    void CleanupNodeResources();

    CAurNodeLight* AsLight() { if ((m_nNodeType & 0x3) == 0x3) return (CAurNodeLight*)this; return 0; }
    CAurNodeReference* AsReference() { if ((m_nNodeType & 0x9) == 0x9) return (CAurNodeReference*)this; return 0; }
    CAurNodeEmitter* AsEmitter() { if ((m_nNodeType & 0x5) == 0x5) return (CAurNodeEmitter*)this; return 0; }
    CAurNodeCamera* AsCamera() { if ((m_nNodeType & 0x11) == 0x11) return (CAurNodeCamera*)this; return 0; }
    CAurNodeSkinMesh* AsSkinMesh() { if ((m_nNodeType & 0x221) == 0x221) return (CAurNodeSkinMesh*)this; return 0; }
    CAurNodeDanglyMesh* AsDanglyMesh() { if ((m_nNodeType & 0x61) == 0x61) return (CAurNodeDanglyMesh*)this; return 0; }
    CAurNodeAabb* AsAabb() { if ((m_nNodeType & 0x401) == 0x401) return (CAurNodeAabb*)this; return 0; }
    CAurNodeAnimMesh* AsAnimMesh() { if ((m_nNodeType & 0x821) == 0x821) return (CAurNodeAnimMesh*)this; return 0; }
    CAurNodeTriMesh* AsTriMesh() { if ((m_nNodeType & 0x21) == 0x21) return (CAurNodeTriMesh*)this; return 0; }
    CAurNodeWalkMesh* AsWalkMesh() { if ((m_nNodeType & 0x1001) == 0x1001) return (CAurNodeWalkMesh*)this; return 0; }
    CAurNodeFlag6001* AsFlag6001() { if ((m_nNodeType & 0x6001) == 0x6001) return (CAurNodeFlag6001*)this; return 0; }
    CAurNodeFlagA001* AsFlagA001() { if ((m_nNodeType & 0xa001) == 0xa001) return (CAurNodeFlagA001*)this; return 0; }
    CAurNodeFlag22001* AsFlag22001() { if ((m_nNodeType & 0x22001) == 0x22001) return (CAurNodeFlag22001*)this; return 0; }
    CAurNodeSound* AsSound() { if ((m_nNodeType & 0x40001) == 0x40001) return (CAurNodeSound*)this; return 0; }
};

class CAurNodeLight : public CAurNode { public: ~CAurNodeLight(); };
class CAurNodeReference : public CAurNode {};
class CAurNodeEmitter : public CAurNode { public: ~CAurNodeEmitter(); };
class CAurNodeCamera : public CAurNode {};
class CAurNodeSkinMesh : public CAurNode { public: ~CAurNodeSkinMesh(); };
class CAurNodeDanglyMesh : public CAurNode { public: ~CAurNodeDanglyMesh(); };
class CAurNodeAabb : public CAurNode {};
class CAurNodeAnimMesh : public CAurNode { public: ~CAurNodeAnimMesh(); };
class CAurNodeTriMesh : public CAurNode { public: ~CAurNodeTriMesh(); };
class CAurNodeWalkMesh : public CAurNode {};
class CAurNodeFlag6001 : public CAurNode {};
class CAurNodeFlagA001 : public CAurNode {};
class CAurNodeFlag22001 : public CAurNode {};
class CAurNodeSound : public CAurNode { public: ~CAurNodeSound(); };

CAurNode::~CAurNode() {
    if (m_nNodeType != 0) {
        CleanupNodeResources();
    }
    m_nNodeType = 0;

    int32_t i = m_aChildren.m_nCount;
    while (i) {
        --i;
        uint32_t nType = m_aChildren.m_pElements[i]->m_nNodeType;
        if ((nType & 0x3) == 0x3) {
            delete m_aChildren.m_pElements[i]->AsLight();
        } else if ((nType & 0x9) == 0x9) {
            delete m_aChildren.m_pElements[i]->AsReference();
        } else if ((nType & 0x5) == 0x5) {
            delete m_aChildren.m_pElements[i]->AsEmitter();
        } else if ((nType & 0x11) == 0x11) {
            delete m_aChildren.m_pElements[i]->AsCamera();
        } else if ((nType & 0x221) == 0x221) {
            delete m_aChildren.m_pElements[i]->AsSkinMesh();
        } else if ((nType & 0x61) == 0x61) {
            delete m_aChildren.m_pElements[i]->AsDanglyMesh();
        } else if ((nType & 0x401) == 0x401) {
            delete m_aChildren.m_pElements[i]->AsAabb();
        } else if ((nType & 0x821) == 0x821) {
            delete m_aChildren.m_pElements[i]->AsAnimMesh();
        } else if ((nType & 0x21) == 0x21) {
            delete m_aChildren.m_pElements[i]->AsTriMesh();
        } else if ((nType & 0x1001) == 0x1001) {
            delete m_aChildren.m_pElements[i]->AsWalkMesh();
        } else if ((nType & 0x6001) == 0x6001) {
            delete m_aChildren.m_pElements[i]->AsFlag6001();
        } else if ((nType & 0xa001) == 0xa001) {
            delete m_aChildren.m_pElements[i]->AsFlagA001();
        } else if ((nType & 0x22001) == 0x22001) {
            delete m_aChildren.m_pElements[i]->AsFlag22001();
        } else if ((nType & 0x40001) == 0x40001) {
            delete m_aChildren.m_pElements[i]->AsSound();
        } else {
            delete m_aChildren.m_pElements[i];
        }
    }

    m_aChildren.Allocate(0);
    g_nAurNodeCount--;
}

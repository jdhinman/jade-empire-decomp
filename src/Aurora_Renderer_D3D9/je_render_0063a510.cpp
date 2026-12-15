// Function: je_render_0063a510
// Address:  0x0063a510 (491 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:29:36.150Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063a510
/*
 * Notes:
 * Virtual destructor CAurDynamicNode::~CAurDynamicNode() in the Aurora D3D9 renderer, tearing down a multi-inherited render node with an embedded texture, tracked owner/resource-group back-references, and dynamic sub-object and polygon arrays.
 * 
 * Class Layout & Base Subobjects:
 * - +0x00 CAurBaseNode: primary base class (vtable restored in ~CAurBaseNode).
 * - +0x44 IAurRenderObserver: secondary polymorphic base interface (vtable restored on unwind).
 * - +0x1bc m_pOwner (CTrackedNodeRef<CAurNodeOwner>): back-reference unregistered from owner's list at +0x00.
 * - +0x1c0 m_aSubObjects (CExoArrayList<CSubRenderObject*>): owned child render objects.
 * - +0x1cc m_Texture (CTexture, size 0x60): embedded texture released via ReleaseSurface() and ~CTexture().
 * - +0x22c m_pResourceGroup (CTrackedNodeRef<CAurResourceGroup>): back-reference unregistered from group's list at +0x04.
 * - +0x23c m_aPolyElements (CExoArrayList<CPolyRenderElement>): polymorphic element array freed via vector deleting destructor.
 * 
 * Algorithm & Side Effects:
 * 1. Iterates m_aSubObjects in reverse, removing each entry via RemoveAt and deleting non-null pointers.
 * 2. Unregisters from m_pOwner if non-null, calls m_Texture.ReleaseSurface(), and decrements g_nDynamicNodeInstanceCount; when it reaches 0, frees and nulls g_pSharedScratchBuffer.
 * 3. Destroys all 6 member/base subobjects in reverse construction order under SEH states 6 -> 5 -> 3 -> 2 -> -1.
 * 
 * Codegen Notes:
 * - Mutating nIndex directly inside CExoArrayList::RemoveAt eliminates a redundant reload of m_nNum before the shift-loop guard, matching all 150 instructions byte-for-byte.
 */

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNum;
    int m_nArraySize;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    int IndexOf(T val) {
        for (int i = 0; i < m_nNum; i++) {
            if (m_pElements[i] == val) {
                return i;
            }
        }
        return -1;
    }

    void RemoveAt(int nIndex) {
        m_nNum--;
        for (; nIndex < m_nNum; nIndex++) {
            m_pElements[nIndex] = m_pElements[nIndex + 1];
        }
    }

    void Remove(T val) {
        int nIdx = IndexOf(val);
        RemoveAt(nIdx);
    }
};

class CAurBaseNode {
public:
    virtual ~CAurBaseNode();
    unsigned char m_padBase[0x40];
};

class IAurRenderObserver {
public:
    virtual ~IAurRenderObserver() {}
};

class CAurDynamicNode;

template <class TTarget>
class CTrackedNodeRef {
public:
    TTarget* m_pTarget;

    ~CTrackedNodeRef() {
        if (m_pTarget != 0) {
            m_pTarget->m_aTrackedRefs.Remove(this);
        }
    }
};

class CAurNodeOwner {
public:
    CExoArrayList<CTrackedNodeRef<CAurNodeOwner>*> m_aTrackedRefs;

    void UnregisterNode(CAurDynamicNode* pNode);
};

class CAurResourceGroup {
public:
    unsigned char m_pad00[4];
    CExoArrayList<CTrackedNodeRef<CAurResourceGroup>*> m_aTrackedRefs;
};

class CSubRenderObject {
public:
    virtual ~CSubRenderObject();
};

class CTexture {
public:
    unsigned char m_padBody[0x60];

    ~CTexture();
    void ReleaseSurface();
};

class CPolyRenderElement {
public:
    virtual ~CPolyRenderElement();
};

extern int g_nDynamicNodeInstanceCount;
extern void* g_pSharedScratchBuffer;

class CAurDynamicNode : public CAurBaseNode, public IAurRenderObserver {
public:
    unsigned char m_pad048[0x174];
    CTrackedNodeRef<CAurNodeOwner> m_pOwner;              // +0x1bc
    CExoArrayList<CSubRenderObject*> m_aSubObjects;       // +0x1c0
    CTexture m_Texture;                                   // +0x1cc
    CTrackedNodeRef<CAurResourceGroup> m_pResourceGroup;  // +0x22c
    unsigned char m_pad230[0xc];
    CExoArrayList<CPolyRenderElement> m_aPolyElements;    // +0x23c

    virtual ~CAurDynamicNode();
};

CAurDynamicNode::~CAurDynamicNode() {
    for (int i = m_aSubObjects.m_nNum - 1; i >= 0; i--) {
        CSubRenderObject* pSub = m_aSubObjects.m_pElements[i];
        m_aSubObjects.RemoveAt(i);
        if (pSub != 0) {
            delete pSub;
        }
    }

    if (m_pOwner.m_pTarget != 0) {
        m_pOwner.m_pTarget->UnregisterNode(this);
    }

    m_Texture.ReleaseSurface();

    if (--g_nDynamicNodeInstanceCount == 0) {
        if (g_pSharedScratchBuffer != 0) {
            delete g_pSharedScratchBuffer;
            g_pSharedScratchBuffer = 0;
        }
    }
}

// Function: je_render_005b4e30
// Address:  0x005b4e30 (316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:04:52.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4e30
/*
 * Notes:
 * Virtual destructor CAuroraRenderNodeRefArray::~CAuroraRenderNodeRefArray (0x005b4e30, 316 bytes) in Aurora_Renderer_D3D9.cpp.
 * 
 * Role & Subsystem:
 * Tears down a tracked array of render-node smart pointers (CAuroraRenderNodePtr), a parallel auxiliary buffer, and an owning node reference, keeping intrusive back-reference lists consistent on each referenced CAuroraRenderNode. Called via its scalar deleting destructor (vtable slot 0) and directly during parent render-object teardown.
 * 
 * Layout & Offsets:
 * - +0x00: vtable pointer
 * - +0x04: m_pNodes (CAuroraRenderNodePtr*, array with cookie at ptr - 4)
 * - +0x08: m_pSecondary (int*, POD heap buffer)
 * - +0x0c: m_nCount (int, active entry count)
 * - +0x10: m_nCapacity (int, allocated capacity)
 * - +0x14: m_pOwner (CAuroraRenderNodePtr, non-trivial member unwound by SEH state 0)
 * - CAuroraRenderNode+0xb8: m_aRefList (CExoArrayList<CAuroraRenderNodePtr*>, element at +0xb8, num at +0xbc)
 * 
 * Algorithm & Codegen:
 * Sets the vtable, loops 0..m_nCount-1 clearing each m_pNodes[i] (inlining CExoArrayList::Remove via IndexOf + DelIndex and nulling m_pNode), then executes delete[] m_pNodes (inline __ehvec_dtor + operator delete on ptr - 4) and delete[] m_pSecondary. Finally, MSVC 7.1 (/O2 /EHsc) inlines ~CAuroraRenderNodePtr for m_pOwner at +0x14 under an SEH frame.
 */

#include "je_common.h"

class CAuroraRenderNodePtr;

template <class T>
struct CExoArrayList {
    T* element;
    int num;
    int array_size;

    int IndexOf(const T& t) {
        for (int i = 0; i < num; ++i) {
            if (element[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int idx) {
        --num;
        for (int i = idx; i < num; ++i) {
            element[i] = element[i + 1];
        }
    }

    void Remove(const T& t) {
        int idx = IndexOf(t);
        DelIndex(idx);
    }
};

struct CAuroraRenderNode {
    unsigned char m_pad00[0xb8];
    CExoArrayList<CAuroraRenderNodePtr*> m_aRefList;
};

class CAuroraRenderNodePtr {
public:
    CAuroraRenderNode* m_pNode;

    ~CAuroraRenderNodePtr() {
        if (m_pNode) {
            m_pNode->m_aRefList.Remove(this);
        }
    }

    void Clear() {
        if (m_pNode) {
            m_pNode->m_aRefList.Remove(this);
        }
        m_pNode = 0;
    }
};

class CAuroraRenderNodeRefArray {
public:
    CAuroraRenderNodePtr* m_pNodes;
    int* m_pSecondary;
    int m_nCount;
    int m_nCapacity;
    CAuroraRenderNodePtr m_pOwner;

    virtual ~CAuroraRenderNodeRefArray();
};

CAuroraRenderNodeRefArray::~CAuroraRenderNodeRefArray() {
    for (int i = 0; i < m_nCount; ++i) {
        m_pNodes[i].Clear();
    }
    delete[] m_pNodes;
    delete[] m_pSecondary;
}

// Function: je_render_005ac8b0
// Address:  0x005ac8b0 (249 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:14:31.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac8b0
/*
 * Notes:
 * CAuroraNode::TraverseChildren (BioWare Aurora D3D9 scene graph iterative depth-first child traversal, Aurora_Renderer_D3D9.cpp).
 * 
 * Role & Parameters:
 * Iteratively walks all descendants of a scene graph node (__thiscall, 2 stack arguments: __cdecl callback `pfnCallback(CAuroraNode*, void*)` and opaque `void* pUserData`). Note that `pfnCallback` is invoked on every child/descendant node, not on the root `this` itself.
 * 
 * Algorithm & Struct Layout:
 * 1. Constructs a local SEH-protected `CExoArrayList<CAuroraNode*> stack` (m_pElements +0x00, m_nCount +0x04, m_nCapacity +0x08) and pushes `this` via `stack.Add(this)` (initial Allocate(8) at 0x59a2d0).
 * 2. While `stack.m_nCount != 0`, pops the top `CAuroraNode* pCur` from `stack.m_pElements[stack.m_nCount - 1]` and decrements `stack.m_nCount`.
 * 3. Iterates `pCur->m_Children` (+0x2c: elements, +0x30: count), calling `pfnCallback(children[i], pUserData)` and pushing `children[i]` onto `stack` (passing by `const T&` so `&children[i]` stays live across `Allocate`).
 * 4. Frees `stack.m_pElements` via `~CExoArrayList()`.
 * 
 * Codegen:
 * Defining `CExoArrayList<T>::Allocate` in the same TU (`__declspec(noinline)`) lets MSVC 7.1 prove `&stack` does not escape, keeping `stack.m_nCount` in ESI and `stack.m_pElements` in EAX across `pfnCallback`, while `children` reference aligns `[ecx+ebx*1]` under `/G7`.
 */

class CAuroraNode;

typedef void (__cdecl *NodeTraversalCallback)(CAuroraNode* pNode, void* pUserData);

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    CExoArrayList() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }

    __declspec(noinline) void Allocate(int nNewCapacity) {
        int nCopyCount = m_nCount;
        T* pOld = m_pElements;
        if (nNewCapacity < nCopyCount) {
            nCopyCount = nNewCapacity;
        }
        if (nNewCapacity != 0) {
            m_pElements = new T[nNewCapacity];
            if (m_pElements == 0) {
                m_pElements = pOld;
                return;
            }
            m_nCapacity = nNewCapacity;
        } else {
            m_nCapacity = 0;
            m_pElements = 0;
        }
        for (int i = 0; i < nCopyCount; i++) {
            m_pElements[i] = pOld[i];
        }
        if (pOld != 0) {
            delete[] pOld;
        }
        m_nCount = nCopyCount;
    }

    void Add(const T& elem) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pElements[m_nCount] = elem;
        m_nCount++;
    }
};

class CAuroraNode {
public:
    unsigned char m_pad00[0x2c];
    CExoArrayList<CAuroraNode*> m_Children;

    void TraverseChildren(NodeTraversalCallback pfnCallback, void* pUserData);
};

void CAuroraNode::TraverseChildren(NodeTraversalCallback pfnCallback, void* pUserData) {
    CExoArrayList<CAuroraNode*> stack;
    stack.Add(this);

    while (stack.m_nCount != 0) {
        CAuroraNode* pCur = stack.m_pElements[stack.m_nCount - 1];
        stack.m_nCount--;
        CExoArrayList<CAuroraNode*>& children = pCur->m_Children;
        for (int i = 0; i < children.m_nCount; i++) {
            pfnCallback(children.m_pElements[i], pUserData);
            stack.Add(children.m_pElements[i]);
        }
    }
}

// Function: je_render_005b5f30
// Address:  0x005b5f30 (631 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:09:25.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5f30
/*
 * Notes:
 * Removes a named scene-graph node and its entire descendant subtree from an Aurora D3D9 model instance (`Aurora_Renderer_D3D9.cpp`), releasing any attached emitter/effect objects bound to nodes in the removed subtree.
 * 
 * Signature & Key Fields:
 * - `__thiscall int CAuroraModel::RemoveNodeByName(const char* sName)` (`ret 0x4`), returning `1` on removal or `0` if not found.
 * - `CAuroraModel`: `m_pRootNode` at `+0x6C`, `m_aAttachedObjects` (`CExoArrayList<CAuroraAttachedObject*>`) at `+0x158`, `m_aAttachedNodes` (`CExoArrayList<CAuroraNode*>`) at `+0x164`, virtual `SetDirtyFlags(unsigned int)` at vtable `+0x5C`.
 * - `CAuroraNode`: virtual destructor at vtable `+0x00`, `m_aChildren` (compact 8-byte pointer/count array) at `+0x2C`, `m_pParent` at `+0x34`.
 * - `CAuroraAttachedObject`: reference count `m_nRefCount` at `+0x54`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `FindAuroraNode(m_pRootNode, sName)` (`0x005a2e70`); returns `0` immediately if null.
 * 2. Performs an iterative depth-first traversal using a local SEH-guarded `CExoArrayList<CAuroraNode*>` stack seeded with `pNode`. For each popped node, pushes all children from `m_aChildren` and checks `m_aAttachedNodes.Contains(pCur)`. When present, finds its index, decrements the parallel `m_aAttachedObjects[idx]->m_nRefCount` (invoking `DestroyAuroraAttachedObject` at `0x005b4f70` if zero), and removes both entries via `DelIndex`.
 * 3. Unlinks `pNode` from `pNode->m_pParent->m_aChildren` (shifting elements and calling `SetSize(num - 1)` at `0x005a1c70`), clears `m_pParent`, deletes `pNode` via its virtual deleting destructor, and marks the model dirty with `SetDirtyFlags(0x10000000)`.
 * 
 * Codegen Notes:
 * Defining `CExoArrayList::Allocate` in the template class lets MSVC 7.1 `/O2 /G7` prove `&nodeStack` does not escape to globals and enregister `nodeStack.num` in `EBX` across the traversal; `DelIndex` uses `num--; while (idx < num)` to emit direct `cmp edi, [esi+0x168/0x15c]`.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList() { num = 0; array_size = 0; element = 0; }
    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int nSize) {
        T* pOld = element;
        int nCopy = (nSize < num) ? nSize : num;
        if (nSize) {
            element = new T[nSize];
            if (element) {
                array_size = nSize;
            } else {
                element = pOld;
                return;
            }
        } else {
            element = 0;
            array_size = 0;
        }
        for (int i = 0; i < nCopy; ++i) {
            element[i] = pOld[i];
        }
        if (pOld) delete[] pOld;
        num = nCopy;
    }

    void Add(const T& t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }

    int Contains(T t) {
        int count = 0;
        for (int i = 0; i < num; ++i) {
            if (element[i] == t) {
                ++count;
            }
        }
        return count;
    }

    int IndexOf(T t) {
        for (int i = 0; i < num; ++i) {
            if (element[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int idx) {
        num--;
        while (idx < num) {
            element[idx] = element[idx + 1];
            ++idx;
        }
    }
};

template <class T>
class CAurCompactArray {
public:
    T* element;
    int num;

    void SetSize(int nSize);

    int IndexOf(T t) {
        for (int i = 0; i < num; ++i) {
            if (element[i] == t) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int idx) {
        for (int i = idx; i < num - 1; ++i) {
            element[i] = element[i + 1];
        }
        SetSize(num - 1);
    }
};

class CAuroraNode {
public:
    virtual ~CAuroraNode();

    unsigned char m_pad04[0x28];
    CAurCompactArray<CAuroraNode*> m_aChildren;
    CAuroraNode* m_pParent;
};

struct CAuroraAttachedObject {
    unsigned char m_pad00[0x54];
    int m_nRefCount;
};

extern CAuroraNode* FindAuroraNode(CAuroraNode* pRoot, const char* sName);
extern void DestroyAuroraAttachedObject(CAuroraAttachedObject* pObj);

class CAuroraModel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void SetDirtyFlags(unsigned int nFlags);

    unsigned char m_pad04[0x68];
    CAuroraNode* m_pRootNode;
    unsigned char m_pad70[0xe8];
    CExoArrayList<CAuroraAttachedObject*> m_aAttachedObjects;
    CExoArrayList<CAuroraNode*> m_aAttachedNodes;

    int RemoveNodeByName(const char* sName);
};

int CAuroraModel::RemoveNodeByName(const char* sName) {
    CAuroraNode* pNode = FindAuroraNode(m_pRootNode, sName);
    if (!pNode) {
        return 0;
    }

    CExoArrayList<CAuroraNode*> nodeStack;
    nodeStack.Add(pNode);

    while (nodeStack.num != 0) {
        CAuroraNode* pCur = nodeStack.element[nodeStack.num - 1];
        nodeStack.num--;

        for (int i = 0; i < pCur->m_aChildren.num; ++i) {
            nodeStack.Add(pCur->m_aChildren.element[i]);
        }

        if (m_aAttachedNodes.Contains(pCur)) {
            int nIdx = m_aAttachedNodes.IndexOf(pCur);
            CAuroraAttachedObject* pObj = m_aAttachedObjects.element[nIdx];
            if (--pObj->m_nRefCount == 0) {
                DestroyAuroraAttachedObject(pObj);
            }
            m_aAttachedNodes.DelIndex(nIdx);
            m_aAttachedObjects.DelIndex(nIdx);
        }
    }

    CAurCompactArray<CAuroraNode*>& children = pNode->m_pParent->m_aChildren;
    int nChildIdx = children.IndexOf(pNode);
    children.DelIndex(nChildIdx);
    pNode->m_pParent = 0;
    delete pNode;

    SetDirtyFlags(0x10000000);
    return 1;
}

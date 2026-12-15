// Function: je_render_005ad910
// Address:  0x005ad910 (460 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:00:16.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ad910
/*
 * Notes:
 * CAurObject::TraversePartTree performs a breadth-first traversal of a render object's CAurPart node hierarchy, dispatching a mode-selected virtual method on each node with two shared temporary CExoArrayList scratch buffers.
 * 
 * Parameters and key fields:
 * - this (CAurObject*): m_pRootPart at +0x6c points to the root CAurPart of the scene/model hierarchy.
 * - nMode (int): selects the virtual callback on each CAurPart (case 2 -> vtable+0x38, case 3 -> vtable+0x3c, case 4 -> vtable+0x34; other modes skip the call while still traversing).
 * - nParam (int): forwarded as the third argument to the CAurPart virtual callback.
 * - CAurPart::m_children at +0x2c: CExoArrayList<CAurPart*> storing child part pointers.
 * 
 * Algorithm:
 * Constructs a local BFS queue CExoArrayList<CAurPart*>(36) and two empty scratch lists (listA, listB), enqueues m_pRootPart, and loops while partQueue.num != 0. Each iteration pops partQueue[0] via DelIndex(0), enqueues all children in pPart->m_children, and invokes the selected virtual method on pPart.
 * 
 * Codegen notes:
 * Defining CExoArrayList<T>::Allocate in-TU allows MSVC 7.1's alias analysis to prove &partQueue does not escape, keeping partQueue.element (ebx) and partQueue.num (esi) enregistered across the loop, while CExoArrayList::Add(const T&) spills &pPart->m_children[i] across Allocate calls.
 */

#include <stddef.h>

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList(int nInitialSize = 0) {
        num = 0;
        array_size = 0;
        element = NULL;
        if (nInitialSize != 0) {
            Allocate(nInitialSize);
        }
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int nSize) {
        int i, n;
        T* pTemp = element;
        n = num;
        if (nSize < n) {
            n = nSize;
        }
        if (nSize != 0) {
            element = new T[nSize];
            if (!element) {
                element = pTemp;
                return;
            }
            array_size = nSize;
        } else {
            array_size = 0;
            element = NULL;
        }
        for (i = 0; i < n; i++) {
            element[i] = pTemp[i];
        }
        if (pTemp) {
            delete[] pTemp;
        }
    }

    void Add(const T& t) {
        if (num == array_size) {
            int nNewSize = array_size * 2;
            if (array_size == 0) {
                nNewSize = 8;
            }
            Allocate(nNewSize);
        }
        element[num++] = t;
    }

    void DelIndex(int nIndex) {
        num--;
        for (int i = nIndex; i < num; i++) {
            element[i] = element[i + 1];
        }
    }

    T& operator[](int nIndex) {
        return element[nIndex];
    }
};

class CAurPart {
public:
    unsigned char m_pad04[0x28];
    CExoArrayList<CAurPart*> m_children;

    virtual ~CAurPart();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void ProcessMode4(CExoArrayList<void*>* pListA, CExoArrayList<void*>* pListB, int nParam);
    virtual void ProcessMode2(CExoArrayList<void*>* pListA, CExoArrayList<void*>* pListB, int nParam);
    virtual void ProcessMode3(CExoArrayList<void*>* pListA, CExoArrayList<void*>* pListB, int nParam);
};

class CAurObject {
public:
    unsigned char m_pad00[0x6c];
    CAurPart* m_pRootPart;

    void TraversePartTree(int nMode, int nParam);
};

void CAurObject::TraversePartTree(int nMode, int nParam) {
    CExoArrayList<CAurPart*> partQueue(36);
    CExoArrayList<void*> listA;
    CExoArrayList<void*> listB;

    partQueue.Add(m_pRootPart);

    while (partQueue.num != 0) {
        CAurPart* pPart = partQueue[0];
        partQueue.DelIndex(0);

        for (int i = 0; i < pPart->m_children.num; i++) {
            partQueue.Add(pPart->m_children[i]);
        }

        switch (nMode) {
        case 2:
            pPart->ProcessMode2(&listA, &listB, nParam);
            break;
        case 3:
            pPart->ProcessMode3(&listA, &listB, nParam);
            break;
        case 4:
            pPart->ProcessMode4(&listA, &listB, nParam);
            break;
        }
    }
}

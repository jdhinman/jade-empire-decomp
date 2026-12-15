// Function: je_render_005b0580
// Address:  0x005b0580 (383 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:43:51.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0580
/*
 * Notes:
 * CAurObject::SetSubTreeVisible (Aurora_Renderer_D3D9.cpp, VA 0x005b0580) toggles visibility on all descendant nodes below a named model part using breadth-first traversal.
 * 
 * Parameters & Key Offsets:
 * - this (CAurObject*): m_pRootPart at +0x6c holds the root CAurPart* of the scene object hierarchy.
 * - sPartName (const char*): case-insensitive target part name resolved via FindPartByName(m_pRootPart, sPartName).
 * - bVisible (bool): false increments the descendant hide reference count (clamped to [0, 2]); true decrements it (clamped to [0, 2]).
 * - CAurPart: m_aChildren (CExoArrayList<CAurPart*>) at +0x2c (element ptr at +0x2c, count at +0x30, capacity at +0x34); m_nHideCount (int) at +0x3c.
 * 
 * Algorithm & Edge Cases:
 * - Returns false immediately if FindPartByName returns NULL.
 * - Does not modify the matched root part itself; seeds a local CExoArrayList<CAurPart*> FIFO queue with pPart->m_aChildren, then iteratively pops index 0 via DelIndex(0), updates m_nHideCount, and appends each child's children until empty, returning true.
 * - Defining CExoArrayList<T>::Allocate in the translation unit allows MSVC 7.1 to prove non-escaping stack array fields, keeping element (edx), num (eax), and array_size (ebx) live in registers across the BFS loop, with SEH cleanup for ~CExoArrayList and a branchless setle/and clamp when decrementing.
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

    void Allocate(int nSize);

    void Add(const T& t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }

    void DelIndex(int nIndex) {
        num--;
        for (int i = nIndex; i < num; i++) {
            element[i] = element[i + 1];
        }
    }
};

template <class T>
void CExoArrayList<T>::Allocate(int nSize) {
    int nCopy = num;
    if (nSize < nCopy) {
        nCopy = nSize;
    }
    T* pOld = element;
    if (nSize != 0) {
        element = new T[nSize];
        if (!element) {
            element = pOld;
            return;
        }
        array_size = nSize;
    } else {
        array_size = 0;
        element = 0;
    }
    for (int i = 0; i < nCopy; i++) {
        element[i] = pOld[i];
    }
    if (pOld) {
        delete[] pOld;
    }
}

class CAurPart {
public:
    unsigned char m_pad00[0x2c];
    CExoArrayList<CAurPart*> m_aChildren;
    unsigned char m_pad38[0x4];
    int m_nHideCount;
};

extern CAurPart* FindPartByName(CAurPart* pRootPart, const char* sPartName);

class CAurObject {
public:
    unsigned char m_pad00[0x6c];
    CAurPart* m_pRootPart;

    bool SetSubTreeVisible(const char* sPartName, bool bVisible);
};

bool CAurObject::SetSubTreeVisible(const char* sPartName, bool bVisible) {
    CAurPart* pPart = FindPartByName(m_pRootPart, sPartName);
    if (pPart) {
        CExoArrayList<CAurPart*> aQueue;
        for (int i = 0; i < pPart->m_aChildren.num; i++) {
            aQueue.Add(pPart->m_aChildren.element[i]);
        }

        while (aQueue.num > 0) {
            pPart = aQueue.element[0];
            if (!bVisible) {
                pPart->m_nHideCount = (pPart->m_nHideCount + 1 < 2) ? (pPart->m_nHideCount + 1) : 2;
            } else {
                pPart->m_nHideCount = (pPart->m_nHideCount - 1 > 0) ? (pPart->m_nHideCount - 1) : 0;
            }
            aQueue.DelIndex(0);

            for (int i = 0; i < pPart->m_aChildren.num; i++) {
                aQueue.Add(pPart->m_aChildren.element[i]);
            }
        }
        return true;
    }
    return false;
}

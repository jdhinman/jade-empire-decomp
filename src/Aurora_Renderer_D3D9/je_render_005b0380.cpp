// Function: je_render_005b0380
// Address:  0x005b0380 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:01:03.042Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0380
/*
 * Notes:
 * CAurModel::CollectEmitters in Aurora_Renderer_D3D9.cpp is a __thiscall method that performs a breadth-first traversal of a model's CAurPart hierarchy starting at m_pRootPart (+0x6c) and collects all emitter parts into an output array.
 * 
 * Parameters:
 * - this (CAurModel*): model instance whose root part pointer sits at +0x6c.
 * - aOutEmitters (CExoArrayList<CAurEmitter*>&): output list cleared (num = 0) and populated with matching emitter pointers.
 * 
 * Data Structures:
 * - CAurPart: vtable at +0x0 with slot 19 (+0x4c) returning CAurEmitter* (AsEmitter()) or NULL; child part list m_aChildren (CExoArrayList<CAurPart*>) at +0x2c (element at +0x2c, num at +0x30).
 * - CExoArrayList<T>: element (+0x0), num (+0x4), array_size (+0x8); Add(const T& t) doubles capacity from 8 when full via Allocate().
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local BFS queue CExoArrayList<CAurPart*> aQueue (tracked by SEH state 0), resets aOutEmitters.num = 0, and enqueues m_pRootPart.
 * 2. Iterates i from 0 while i < aQueue.num: pops pPart = aQueue[i], calls pPart->AsEmitter() via vtable +0x4c, appends non-NULL results to aOutEmitters, and appends all children pPart->m_aChildren[0..num-1] to aQueue.
 * 3. Frees aQueue's backing buffer via operator delete on exit.
 * 
 * Codegen:
 * Passing elements to Add by const reference (const T&) causes MSVC 7.1 /O2 /G7 to compute lea ebp, [eax+edi*4] before Allocate() and dereference [ebp] after; defining Allocate() in-class lets MSVC keep aQueue.num in esi across loops.
 */

#include <stddef.h>

template <class T>
class CExoArrayList
{
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList()
    {
        num = 0;
        array_size = 0;
        element = 0;
    }

    ~CExoArrayList()
    {
        if (element)
        {
            delete[] element;
        }
    }

    void Allocate(int nSize)
    {
        T* pOld = element;
        int nCopy = num;
        if (nSize < nCopy) nCopy = nSize;
        if (nSize)
        {
            element = new T[nSize];
            if (element)
            {
                array_size = nSize;
                for (int i = 0; i < nCopy; ++i) element[i] = pOld[i];
                if (pOld) delete[] pOld;
                return;
            }
            element = pOld;
            return;
        }
        element = 0;
        array_size = 0;
        if (pOld) delete[] pOld;
    }

    void Add(const T& t)
    {
        if (num == array_size)
        {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num] = t;
        num++;
    }

    T& operator[](int nIndex)
    {
        return element[nIndex];
    }
};

class CAurEmitter;

class CAurPart
{
public:
    unsigned char m_pad04[0x28];
    CExoArrayList<CAurPart*> m_aChildren;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual CAurEmitter* AsEmitter();
};

class CAurModel
{
public:
    unsigned char m_pad00[0x6c];
    CAurPart* m_pRootPart;

    void CollectEmitters(CExoArrayList<CAurEmitter*>& aOutEmitters);
};

void CAurModel::CollectEmitters(CExoArrayList<CAurEmitter*>& aOutEmitters)
{
    CExoArrayList<CAurPart*> aQueue;
    aOutEmitters.num = 0;
    aQueue.Add(m_pRootPart);

    for (int i = 0; i < aQueue.num; ++i)
    {
        CAurPart* pPart = aQueue[i];
        CAurEmitter* pEmitter = pPart->AsEmitter();
        if (pEmitter != NULL)
        {
            aOutEmitters.Add(pEmitter);
        }

        for (int j = 0; j < pPart->m_aChildren.num; ++j)
        {
            aQueue.Add(pPart->m_aChildren[j]);
        }
    }
}

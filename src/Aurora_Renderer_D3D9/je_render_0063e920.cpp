// Function: je_render_0063e920
// Address:  0x0063e920 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:46:32.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e920
/*
 * Notes:
 * GenRenderObjects in Aurora_Renderer_D3D9.cpp is a __cdecl OpenGL-style resource handle allocator that reserves one or more non-zero object IDs in the global D3D9 render-object table (g_aRenderObjects, a CExoArrayList<CD3D9RenderObject*>).
 * 
 * Parameters:
 * - nCount (unsigned int): number of object IDs to allocate (returns immediately if 0).
 * - pIds (unsigned int*): output array receiving the allocated 1-based object handles.
 * 
 * Data Structures:
 * - CD3D9RenderObject (8 bytes): holds a resource pointer (+0x0) and flags/state dword (+0x4), zero-initialized by its out-of-line constructor.
 * - CExoArrayList<CD3D9RenderObject*>: element pointer (+0x0), num (+0x4), array_size (+0x8). Index 0 is reserved as the null/unbound handle.
 * 
 * Algorithm & Side Effects:
 * For each requested handle i in [0, nCount):
 * 1. Scans g_aRenderObjects starting at index 1 for a recycled NULL slot. If found, writes the slot index to pIds[i], allocates a new CD3D9RenderObject into that slot, and stops scanning.
 * 2. If no free slot exists (nIndex == g_aRenderObjects.num), allocates a new CD3D9RenderObject, appends it via CExoArrayList::Add (doubling array_size from 8 when full), and writes nIndex to pIds[i].
 * 
 * Codegen:
 * Compiled with /EHsc and /G7 (emitting add reg, 1 instead of inc); each operator new expression establishes its own SEH cleanup state (0 and 1) around the CD3D9RenderObject constructor call.
 */

#include <stddef.h>

class CD3D9RenderObject
{
public:
    void* m_pResource;
    unsigned int m_nFlags;

    CD3D9RenderObject();
};

template <class T>
class CExoArrayList
{
public:
    T* element;
    int num;
    int array_size;

    void Allocate(int nSize);

    void Add(T t)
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

extern CExoArrayList<CD3D9RenderObject*> g_aRenderObjects;

void GenRenderObjects(unsigned int nCount, unsigned int* pIds)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        int nIndex;
        for (nIndex = 1; nIndex < g_aRenderObjects.num; ++nIndex)
        {
            if (g_aRenderObjects[nIndex] == NULL)
            {
                pIds[i] = nIndex;
                g_aRenderObjects[nIndex] = new CD3D9RenderObject();
                break;
            }
        }
        if (nIndex == g_aRenderObjects.num)
        {
            g_aRenderObjects.Add(new CD3D9RenderObject());
            pIds[i] = nIndex;
        }
    }
}

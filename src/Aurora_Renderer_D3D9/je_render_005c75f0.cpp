// Function: je_render_005c75f0
// Address:  0x005c75f0 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:45:15.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c75f0
/*
 * Notes:
 * WeldMeshVertices in Aurora_Renderer_D3D9.cpp is a __cdecl mesh geometry utility that deduplicates 3D vertices within a distance tolerance and builds a vertex index remap table.
 * 
 * Parameters:
 * - aInVertices (CExoArrayList<Vector>&): input 12-byte Vector array (CExoArrayList layout: element at +0x0, num at +0x4, array_size at +0x8).
 * - fTolerance (float): welding threshold distance (0.1f at caller; squared inside the recursive helper).
 * - aOutVertices (CExoArrayList<Vector>&): output array receiving unique welded vertices.
 * - aOutRemap (CExoArrayList<int>&): output mapping from each input vertex index to its welded output index.
 * 
 * Algorithm:
 * 1. Resizes aOutRemap to aInVertices.num via CExoArrayList<int>::Allocate.
 * 2. Pre-reserves capacity on aOutVertices using power-of-two doubling from 8 via CExoArrayList<Vector>::Allocate, then sets num = 0.
 * 3. Initializes a stack-local CExoArrayList<int> aIndices (EH state 0) with identity indices 0..num-1.
 * 4. Calls WeldVerticesRecursive passing aInVertices by value (inlined copy constructor) along with aIndices, fTolerance, aOutVertices, and aOutRemap, then frees aIndices on exit.
 * 
 * Codegen:
 * Caching other.num in a local int before zeroing destination fields in CExoArrayList<T>'s copy constructor keeps the loop trip count alias-free (dec ebx countdown) and matches MSVC 7.1 /Ob2 inlining and scheduling.
 */

#include <stddef.h>

struct Vector
{
    float x;
    float y;
    float z;
};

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

    CExoArrayList(const CExoArrayList<T>& other)
    {
        int n = other.num;
        num = 0;
        array_size = 0;
        element = 0;
        Allocate(n);
        num = n;
        for (int i = 0; i < n; ++i)
        {
            element[i] = other.element[i];
        }
    }

    ~CExoArrayList()
    {
        if (element)
        {
            delete[] element;
        }
    }

    void Allocate(int nSize);

    void SetSize(int nSize)
    {
        Allocate(nSize);
        num = nSize;
    }

    void Reserve(int nSize)
    {
        if (nSize > array_size)
        {
            int nNewSize = array_size ? array_size * 2 : 8;
            while (nNewSize < nSize)
            {
                nNewSize *= 2;
            }
            Allocate(nNewSize);
        }
    }

    T& operator[](int nIndex)
    {
        return element[nIndex];
    }
};

extern void WeldVerticesRecursive(
    CExoArrayList<int>& aIndices,
    CExoArrayList<Vector> aVertices,
    float fTolerance,
    CExoArrayList<Vector>& aOutVertices,
    CExoArrayList<int>& aOutRemap);

void WeldMeshVertices(
    CExoArrayList<Vector>& aInVertices,
    float fTolerance,
    CExoArrayList<Vector>& aOutVertices,
    CExoArrayList<int>& aOutRemap)
{
    aOutRemap.SetSize(aInVertices.num);
    aOutVertices.Reserve(aInVertices.num);
    aOutVertices.num = 0;

    CExoArrayList<int> aIndices;
    aIndices.SetSize(aInVertices.num);
    for (int i = 0; i < aInVertices.num; ++i)
    {
        aIndices[i] = i;
    }

    WeldVerticesRecursive(aIndices, aInVertices, fTolerance, aOutVertices, aOutRemap);
}

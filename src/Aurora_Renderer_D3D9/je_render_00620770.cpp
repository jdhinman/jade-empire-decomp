// Function: je_render_00620770
// Address:  0x00620770 (571 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:11:31.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00620770
/*
 * Notes:
 * Purpose: Member function of an Aurora D3D9 renderer mesh/geometry object (Aurora_Renderer_D3D9.cpp) that remaps and welds a secondary vertex attribute array stored at offset +0x120 using a vertex index remapping table (`CExoArrayList<int>* remap`). First, it invokes a companion remap helper (`je_render_00620450`) on `this` with `remap`. Next, it scans `remap` to determine the highest target vertex index (`maxIdx`, initialized to -1) and allocates two temporary `CExoArrayList` buffers of length `newCount = maxIdx + 1`: `newVerts` (`CExoArrayList<MeshVertex>`) and `counts` (`CExoArrayList<int>`, zero-initialized). For each source vertex `i`, it reads `idx = remap->element[i]`; on the first hit (`counts[idx] == 0`), it copies the entire 0x34-byte `MeshVertex` record via `MeshVertex::operator=` (`je_render_00629560`), and on subsequent hits it accumulates four 32-bit floats at offsets +0x10, +0x14, +0x18, and +0x1c (such as a 4-component color, tangent, or weight vector) while incrementing `counts[idx]`. After the pass, each welded vertex's four floats are divided by `(float)counts[i]` to compute the per-vertex average, and `m_verts` at `this+0x120` is overwritten via `CExoArrayList<MeshVertex>::operator=` (`num = 0; Allocate(other.num); num = other.num;` followed by elementwise assignment).
 * 
 * Struct offsets & layout: `RendererMesh::m_verts` sits at `+0x120` (12-byte `CExoArrayList<MeshVertex>`: `+0x0` `element`, `+0x4` `num`, `+0x8` `array_size`). `MeshVertex` is `0x34` (52) bytes with four averaged `float` fields at `+0x10..+0x1c`, a non-trivial destructor (destroyed via `eh vector destructor iterator` `je_crt_006b2816` + `operator delete` `je_crt_006b423a`), and a non-inline copy assignment operator (`je_render_00629560`).
 * 
 * ABI & codegen notes: `__thiscall` with 1 stack argument (`ret 0x4`), 0x20-byte local frame (`this`, loop counter `i`, `newVerts`, `counts`), and standard MSVC `/EHsc` SEH (`fs:0x0`) tracking EH state 0 for `newVerts` and state 1 for `counts`. Including `<new>` marks `operator delete[]` as `throw()`, so MSVC omits resetting EH state to 0 before destroying `counts` and folds directly to state `-1` before `newVerts`'s potentially throwing element destructors. Defining `CExoArrayList<T>::Allocate` in the translation unit allows MSVC 2003 to prove `counts` and `newVerts` do not escape, keeping `counts.element` in `ebx` through `rep stosd`, all loops, and destruction, and keeping `newVerts.element` in `esi` across the averaging loop.
 * 
 * Edge cases: If `remap->num <= 0`, `maxIdx` remains `-1`, `newCount` is `0`, all inner loops are skipped, and `m_verts` is resized to `0`. Note that if any bucket in `0..maxIdx` is never referenced by `remap`, `counts[i]` would be `0` and the averaging loop would divide by zero, so callers must provide dense target indices.
 */

#include "je_common.h"
#include <new>

struct MeshVertex {
    uint32_t pad0[4];
    float f10;
    float f14;
    float f18;
    float f1c;
    uint32_t pad1[5];

    ~MeshVertex();
    MeshVertex& operator=(const MeshVertex& other);
};

template <typename T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }
    CExoArrayList(int initialSize) {
        num = 0;
        array_size = 0;
        element = 0;
        Allocate(initialSize);
    }
    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int size);
    void SetSize(int size) {
        Allocate(size);
        num = size;
    }
    CExoArrayList<T>& operator=(const CExoArrayList<T>& other) {
        num = 0;
        Allocate(other.num);
        num = other.num;
        for (int i = 0; i < other.num; ++i) {
            element[i] = other.element[i];
        }
        return *this;
    }
};

template <typename T>
void CExoArrayList<T>::Allocate(int size) {
    if (size > array_size) {
        int newSize = size;
        T* newElems = new T[newSize];
        if (element) {
            for (int i = 0; i < num; ++i) {
                newElems[i] = element[i];
            }
            delete[] element;
        }
        element = newElems;
        array_size = newSize;
    } else if (size < array_size && size >= 0) {
        T* newElems = (size > 0) ? new T[size] : 0;
        if (element) {
            if (newElems) {
                int copyCount = (num < size) ? num : size;
                for (int i = 0; i < copyCount; ++i) {
                    newElems[i] = element[i];
                }
            }
            delete[] element;
        }
        element = newElems;
        array_size = size;
        if (num > size) {
            num = size;
        }
    }
}

class RendererMesh {
public:
    uint8_t pad_0[0x120];
    CExoArrayList<MeshVertex> m_verts;

    void HelperRemap(CExoArrayList<int>* remap);
    void sub_00620770(CExoArrayList<int>* remap);
};

void RendererMesh::sub_00620770(CExoArrayList<int>* remap) {
    HelperRemap(remap);

    int maxIdx = -1;
    for (int i = 0; i < remap->num; ++i) {
        if (maxIdx <= remap->element[i]) {
            maxIdx = remap->element[i];
        }
    }

    CExoArrayList<MeshVertex> newVerts(0);
    CExoArrayList<int> counts;
    int newCount = maxIdx + 1;
    newVerts.SetSize(newCount);
    counts.SetSize(newCount);

    for (int i = 0; i < newCount; ++i) {
        counts.element[i] = 0;
    }

    for (int i = 0; i < remap->num; ++i) {
        int idx = remap->element[i];
        if (counts.element[idx] == 0) {
            newVerts.element[idx] = m_verts.element[i];
        } else {
            newVerts.element[idx].f10 += m_verts.element[i].f10;
            newVerts.element[idx].f14 += m_verts.element[i].f14;
            newVerts.element[idx].f18 += m_verts.element[i].f18;
            newVerts.element[idx].f1c += m_verts.element[i].f1c;
        }
        counts.element[idx]++;
    }

    for (int i = 0; i < newCount; ++i) {
        newVerts.element[i].f10 /= (float)counts.element[i];
        newVerts.element[i].f14 /= (float)counts.element[i];
        newVerts.element[i].f18 /= (float)counts.element[i];
        newVerts.element[i].f1c /= (float)counts.element[i];
    }

    m_verts = newVerts;
}

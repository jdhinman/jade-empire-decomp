// Function: je_render_0063dc40
// Address:  0x0063dc40 (604 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:06.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063dc40
/*
 * Notes:
 * Allocates a new Direct3D 9 vertex buffer entry inside the Aurora D3D9 renderer vertex buffer pool (`Aurora_Renderer_D3D9.cpp`), returning a handle with bit 31 (`0x80000000`) set and writing the same handle to `*outHandle`.
 * 
 * Purpose & Behavior:
 * - Validates `size != 0`; if zero, writes `0xFFFFFFFF` to `*outHandle` and returns `0xFFFFFFFF`.
 * - Tracks global vertex buffer memory telemetry: adds `size` to `g_vbBytesAllocated` and page-aligned `(size + 0xFFF) & 0xFFFFF000` to `g_vbPagesAllocated`.
 * - Checks bit 7 (`flags & 0x80`): if set (system-memory-only / deferred buffer), skips D3D9 VB creation and stores a null `IDirect3DVertexBuffer9*`; otherwise translates usage flags via `je_render_005c7c40(flags | 0x40)` and calls `IDirect3DDevice9::CreateVertexBuffer` (vtable slot 26 / offset `0x68`) with `Pool = D3DPOOL_DEFAULT (0)` and `pSharedHandle = NULL`. Any negative `HRESULT` returns `0xFFFFFFFF` and sets `*outHandle = 0xFFFFFFFF`.
 * - Fast path (`m_freeList.m_nCount > 0`): pops the last free slot `idx`, stores the D3D9 VB pointer (`+0x10`), allocates a 16-byte-aligned shadow copy via `_aligned_malloc` (`je_crt_006b4f8e(size, 16)`) into `+0x1C`, records `size` into `+0x18`, removes the popped index via `DelIndex` (`je_render_00617840`), and returns `idx | 0x80000000`.
 * - Growth path (`m_freeList.m_nCount <= 0`): pushes indices `[m_capacity + 1, 2 * m_capacity - 1]` onto `m_freeList` (growing via `Allocate` / `je_render_0059a2d0` with initial capacity 8 or doubling), reallocates and zero-fills/copies the three parallel arrays (`m_pSizes` at `+0x18`, `m_pVBs` at `+0x10`, `m_pSysMem` at `+0x1C`) to `2 * m_capacity` entries using `new[]`/`memset`/`memcpy`/`delete[]`, writes the new entry at slot `m_capacity`, doubles `m_capacity` (`+0x00`), and returns `m_capacity_old | 0x80000000`.
 * 
 * Struct Layout (`CVertexBufferPool`):
 * - `+0x00`: `uint32_t m_capacity` (unsigned; drives `jbe`/`jb` loop bounds)
 * - `+0x04`: `CExoArrayList<uint32_t> m_freeList` (`+0x04` `m_pData`, `+0x08` `int m_nCount`, `+0x0C` `int m_nAllocated`)
 * - `+0x10`: `IDirect3DVertexBuffer9** m_pVBs`
 * - `+0x14`: `uint32_t m_unk14` (unused in this method)
 * - `+0x18`: `uint32_t* m_pSizes`
 * - `+0x1C`: `void** m_pSysMem`
 * 
 * ABI & Codegen Rationale:
 * - `__thiscall` member function (`ecx = this`, 5 stack arguments, `ret 0x14`).
 * - MSVC 2003 `/O2 /Oi` coalesces the address-taken local `IDirect3DVertexBuffer9* pVB` into the dead `flags` argument slot (`[esp+0x14]`/`[esp+0x18]`), eliminating any frame allocation (`sub esp`), compiles `flags & 0x80` to `test al, al; jns`, emits Pentium-4-tuned `add` chains for `*2`/`*4`/`*8`, and inlines `memset`/`memcpy` into `rep stosd`/`rep stosb` and `rep movsd`/`rep movsb`.
 * 
 * Edge Cases:
 * - `size == 0` fails fast before incrementing telemetry counters.
 * - Failed `CreateVertexBuffer` leaves the telemetry counters incremented and returns `-1` without modifying pool arrays.
 * - When `m_capacity <= 1`, the free-list population loop (`for (i = 1; i < m_capacity; ++i)`) executes zero times while the backing arrays still double cleanly.
 */

#include "je_common.h"
#include <string.h>
#include <malloc.h>

extern uint32_t g_nTotalVBBytes;
extern uint32_t g_nTotalVBAlignedBytes;

extern uint32_t ConvertUsageFlags(uint32_t flags);

struct IDirect3DVertexBuffer9;

struct IDirect3DDevice9 {
    virtual int __stdcall f0();
    virtual int __stdcall f1();
    virtual int __stdcall f2();
    virtual int __stdcall f3();
    virtual int __stdcall f4();
    virtual int __stdcall f5();
    virtual int __stdcall f6();
    virtual int __stdcall f7();
    virtual int __stdcall f8();
    virtual int __stdcall f9();
    virtual int __stdcall f10();
    virtual int __stdcall f11();
    virtual int __stdcall f12();
    virtual int __stdcall f13();
    virtual int __stdcall f14();
    virtual int __stdcall f15();
    virtual int __stdcall f16();
    virtual int __stdcall f17();
    virtual int __stdcall f18();
    virtual int __stdcall f19();
    virtual int __stdcall f20();
    virtual int __stdcall f21();
    virtual int __stdcall f22();
    virtual int __stdcall f23();
    virtual int __stdcall f24();
    virtual int __stdcall f25();
    virtual int __stdcall CreateVertexBuffer(uint32_t Length, uint32_t Usage, uint32_t FVF, uint32_t Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle);
};

template <typename T>
struct CExoArrayList {
    T* element;
    int num;
    int array_size;

    void Allocate(int s);
    void DelIndex(int index);

    void Add(T t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }
};

class CVertexBufferManager {
public:
    uint32_t m_nCapacity;
    CExoArrayList<uint32_t> m_aFreeIndices;
    IDirect3DVertexBuffer9** m_ppVertexBuffers;
    uint32_t m_unk14;
    uint32_t* m_pSizes;
    void** m_ppSystemMem;

    uint32_t sub_0063dc40(uint32_t nLength, uint32_t nUsage, uint32_t nFVF, uint32_t* pOutHandle, IDirect3DDevice9* pDevice);
};

uint32_t CVertexBufferManager::sub_0063dc40(uint32_t nLength, uint32_t nUsage, uint32_t nFVF, uint32_t* pOutHandle, IDirect3DDevice9* pDevice) {
    if (nLength == 0) {
        *pOutHandle = 0xffffffff;
        return 0xffffffff;
    }

    g_nTotalVBBytes += nLength;
    g_nTotalVBAlignedBytes += (nLength + 0xfff) & 0xfffff000;

    IDirect3DVertexBuffer9* pVB;
    if (nUsage & 0x80) {
        pVB = 0;
    } else {
        uint32_t d3dUsage = ConvertUsageFlags(nUsage | 0x40);
        if (pDevice->CreateVertexBuffer(nLength, d3dUsage, nFVF, 0, &pVB, 0) < 0) {
            *pOutHandle = 0xffffffff;
            return 0xffffffff;
        }
    }

    if (m_aFreeIndices.num > 0) {
        uint32_t idx = m_aFreeIndices.element[m_aFreeIndices.num - 1];
        m_ppVertexBuffers[idx] = pVB;
        m_ppSystemMem[idx] = _aligned_malloc(nLength, 16);
        *pOutHandle = idx | 0x80000000;
        m_pSizes[idx] = nLength;
        m_aFreeIndices.DelIndex(m_aFreeIndices.num - 1);
        return *pOutHandle;
    }

    for (uint32_t i = 1; i < m_nCapacity; ++i) {
        m_aFreeIndices.Add(m_nCapacity + i);
    }

    uint32_t* pNewSizes = new uint32_t[m_nCapacity * 2];
    memset(pNewSizes, 0, m_nCapacity * 2 * sizeof(uint32_t));
    memcpy(pNewSizes, m_pSizes, m_nCapacity * sizeof(uint32_t));
    delete[] m_pSizes;
    m_pSizes = pNewSizes;
    m_pSizes[m_nCapacity] = nLength;

    IDirect3DVertexBuffer9** ppNewVBs = new IDirect3DVertexBuffer9*[m_nCapacity * 2];
    memset(ppNewVBs, 0, m_nCapacity * 2 * sizeof(IDirect3DVertexBuffer9*));
    memcpy(ppNewVBs, m_ppVertexBuffers, m_nCapacity * sizeof(IDirect3DVertexBuffer9*));
    delete[] m_ppVertexBuffers;
    m_ppVertexBuffers = ppNewVBs;
    m_ppVertexBuffers[m_nCapacity] = pVB;

    void** ppNewSysMem = new void*[m_nCapacity * 2];
    memset(ppNewSysMem, 0, m_nCapacity * 2 * sizeof(void*));
    memcpy(ppNewSysMem, m_ppSystemMem, m_nCapacity * sizeof(void*));
    delete[] m_ppSystemMem;
    m_ppSystemMem = ppNewSysMem;
    m_ppSystemMem[m_nCapacity] = _aligned_malloc(nLength, 16);

    *pOutHandle = m_nCapacity | 0x80000000;
    m_nCapacity *= 2;
    return *pOutHandle;
}

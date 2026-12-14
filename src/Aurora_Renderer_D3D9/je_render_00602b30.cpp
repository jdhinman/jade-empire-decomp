// Function: je_render_00602b30
// Address:  0x00602b30 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:32.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602b30
/*
 * Notes:
 * CAurD3D9ResourceHolder::~CAurD3D9ResourceHolder (Aurora_Renderer_D3D9.cpp, VA 0x00602b30, 32 bytes) is the virtual destructor of a Direct3D 9 resource holder class (vtable at 0x0070c0bc) that destroys and frees its owned child sub-resource at offset +0x08.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Cleans up a single heap-allocated `CAurSubResource` child pointer owned by the holder object when the holder is destroyed.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CAurD3D9ResourceHolder` instance being destroyed.
 * - `+0x00`: vtable pointer, restored to `0x0070c0bc` at the start of destruction.
 * - `+0x08` (`m_pSubResource`): nullable pointer to an owned `CAurSubResource` object.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi`, loads `m_pSubResource` (`[ecx+0x8]`) into `esi`, tests it for null, and restores the vtable pointer `[ecx] = 0x0070c0bc`.
 * 2. If `m_pSubResource != NULL`, invokes `CAurSubResource::~CAurSubResource` (`0x005a2660`) with `ecx = esi`, then releases the underlying allocation via `AurFreeMemory(esi)` (`0x005b4f70`, custom `operator delete`).
 * 3. Restores `esi` and returns.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. MSVC schedules `mov DWORD PTR [ecx], vtable` between `test esi, esi` and `je` (preserving the zero flag) and emits the standard non-virtual `delete` sequence (`call dtor; push esi; call operator delete; add esp, 4`).
 */

extern void AurFreeMemory(void* pPtr);

class CAurSubResource {
public:
    ~CAurSubResource();
    void operator delete(void* pPtr) {
        AurFreeMemory(pPtr);
    }
};

class CAurD3D9ResourceHolder {
public:
    virtual ~CAurD3D9ResourceHolder();

    unsigned char m_pad04[0x04];
    CAurSubResource* m_pSubResource;
};

CAurD3D9ResourceHolder::~CAurD3D9ResourceHolder() {
    if (m_pSubResource != 0) {
        delete m_pSubResource;
    }
}

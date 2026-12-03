// Function: je_render_005f4000
// Address:  0x005f4000 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:21.025Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f4000
/*
 * Notes:
 * Purpose: Non-virtual __thiscall destructor for a D3D9 renderer object in Aurora_Renderer_D3D9.cpp (je_render_005f4000). It releases two owned heap allocations and then invokes its base class destructor je_render_005f3e30.
 * 
 * Struct layout and offsets:
 * - +0x00 (size 0x0c): Base subobject (BaseObj), torn down last via je_render_005f3e30 with ECX = this.
 * - +0x0c (4 bytes): ArrayHolder::m_data pointer to a dynamically allocated array of 0x18-byte (24-byte) objects with a non-trivial destructor. When non-null, MSVC array-new metadata (element count) is read from [ptr - 4], je_crt_006b2816 (__ehvec_dtor) destroys each 24-byte element in reverse order, and je_crt_006b2306 (operator delete) frees the cookie-adjusted base pointer (ptr - 4).
 * - +0x868 (4 bytes): m_ptr868 pointer to a raw/POD heap allocation, freed via je_crt_006b2306 only when non-null.
 * 
 * ABI and codegen rationale: Compiled with MSVC .NET 2003 /O2 /Ob2 /EHsc, this destructor installs a standard fs:0x0 SEH frame and spills `this` to [esp+0x4] for exception unwinding. EH state begins at 1 during the destructor body (guarding both BaseObj and ArrayHolder), narrows via an optimized byte store (`mov BYTE PTR [esp+0x10], 0x0`) to state 0 while running the inlined ArrayHolder destructor, and resets to -1 before calling BaseObj::~BaseObj. An explicit null check (`if (m_ptr868) delete[] m_ptr868;`) is required because unguarded POD delete[] omits the `test eax, eax; je` branch.
 * 
 * Edge cases and modding caveats: Either pointer (+0x0c or +0x868) may safely be NULL and will be skipped without calling CRT helpers. Modders allocating +0x0c manually must use MSVC array `new Elem24[n]` so the 4-byte count cookie precedes the returned pointer; passing a malloc/scalar-new buffer to +0x0c will corrupt the heap and invoke destructors on an arbitrary element count.
 */

#include "je_common.h"

struct RendererBase {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
    ~RendererBase();
};

struct RenderItem {
    uint8_t m_data[0x18];
    ~RenderItem();
};

struct RenderItemArray {
    RenderItem* m_items;
    ~RenderItemArray() {
        delete[] m_items;
    }
};

class sub_005f4000 : public RendererBase {
public:
    RenderItemArray m_itemArray;
    uint8_t m_pad[0x858];
    uint8_t* m_buffer;
    ~sub_005f4000();
};

sub_005f4000::~sub_005f4000() {
    if (m_buffer) {
        delete[] m_buffer;
    }
}

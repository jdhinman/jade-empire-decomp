// Function: je_render_005dedc0
// Address:  0x005dedc0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:31:32.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dedc0
/*
 * Notes:
 * CAuroraVertexBufferResource::CAuroraVertexBufferResource (0x005dedc0, 53 bytes, Aurora_Renderer_D3D9.cpp) is a __thiscall constructor for a derived Direct3D 9 render resource class (vtable `0x0070a5d0`) that forwards four construction arguments to its polymorphic base class and default-constructs an embedded `CAuroraArray` member at offset `+0x2c`.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): newly allocated `CAuroraVertexBufferResource` instance (returned in EAX per MSVC __thiscall constructor ABI).
 * - `nArg0..nArg3` (`[esp+0x4]..[esp+0x10]`): four 32-bit arguments forwarded to `CAuroraRenderResource::CAuroraRenderResource` (`0x005deb80`).
 * - `+0x00`: vtable pointer overwritten with `CAuroraVertexBufferResource::`vftable (`0x0070a5d0`).
 * - `+0x2c..+0x37`: `CAuroraArray m_aEntries` (`m_pData`, `m_nCount`, `m_nCapacity`, zero-initialized by its inline default constructor).
 * 
 * Algorithm & Compiler Codegen:
 * - Saves `this` in `esi`, pushes `nArg3`, `nArg2`, `nArg1`, `nArg0` for the base constructor call `0x005deb80`, installs the derived vtable, zeroes `m_aEntries`, and returns `this` via `ret 0x10`.
 * - Under MSVC .NET 2003 (`/O2 /Oy`), declaring `+0x2c..+0x37` as an embedded `CAuroraArray` subobject with an inline default constructor causes `mov DWORD PTR [esi], <vftable>` to be scheduled immediately after `xor eax, eax` and before the three zero stores, matching the original binary instruction-for-instruction.
 */

#include "je_common.h"

struct CAuroraArray {
    void* m_pData;
    uint32_t m_nCount;
    uint32_t m_nCapacity;
    CAuroraArray() : m_pData(0), m_nCount(0), m_nCapacity(0) {}
};

class CAuroraRenderResource {
public:
    unsigned char m_pad04[0x28];

    CAuroraRenderResource(uint32_t nArg0, uint32_t nArg1, uint32_t nArg2, uint32_t nArg3);
    virtual ~CAuroraRenderResource();
};

class CAuroraVertexBufferResource : public CAuroraRenderResource {
public:
    CAuroraArray m_aEntries;

    CAuroraVertexBufferResource(uint32_t nArg0, uint32_t nArg1, uint32_t nArg2, uint32_t nArg3);
    virtual ~CAuroraVertexBufferResource();
};

CAuroraVertexBufferResource::CAuroraVertexBufferResource(uint32_t nArg0, uint32_t nArg1, uint32_t nArg2, uint32_t nArg3)
    : CAuroraRenderResource(nArg0, nArg1, nArg2, nArg3)
{
}

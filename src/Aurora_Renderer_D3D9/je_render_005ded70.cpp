// Function: je_render_005ded70
// Address:  0x005ded70 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:32:09.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ded70
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderBuffer::CAuroraRenderBuffer (VA 0x005DED70, 53 bytes, Aurora_Renderer_D3D9.cpp) is a derived-class constructor in the D3D9 Aurora rendering subsystem. It initializes its polymorphic base class `CAuroraRenderObjectBase` (VA 0x005DEB80), installs the derived vtable (`0x0070A5AC`), and default-constructs an embedded 12-byte dynamic array/list member (`CAuroraBufferList m_aList`) at offset `+0x2C`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the `CAuroraRenderBuffer` object being constructed (returned in EAX).
 * - `pOwner`, `nArg2`, `nArg3`, `nArg4` ([esp+4..+16]): Four 32-bit constructor arguments forwarded verbatim to `CAuroraRenderObjectBase::CAuroraRenderObjectBase`.
 * - `+0x00`: Derived vtable pointer (`0x0070A5AC`).
 * - `+0x04..+0x2B`: Base class state (40 bytes initialized by `0x005DEB80`).
 * - `+0x2C..+0x37`: Embedded `CAuroraBufferList m_aList` (`m_pElements`, `m_nCount`, `m_nCapacity`), all zero-initialized.
 * 
 * Algorithm & Side Effects:
 * Forwards all four arguments to the base constructor, sets the vtable pointer to the derived class vtable, and zeroes the three 32-bit fields of `m_aList`. No exceptions are thrown and no SEH frame (`fs:[0]`) is installed.
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, representing the three zeroed fields at `+0x2C..+0x34` as a member subobject with an inline default constructor causes `mov DWORD PTR [esi], <vtable>` to be emitted immediately after `xor eax, eax` and before the three member stores (`+0x2C`, `+0x30`, `+0x34`), whereas direct scalar assignments in the derived constructor body allow the scheduler to sink the vtable store after `+0x34`.
 */

#include "je_common.h"

class CAuroraRenderObjectBase {
public:
    unsigned char m_pad04[0x28];

    CAuroraRenderObjectBase(void* pOwner, int nArg2, int nArg3, int nArg4);
    virtual void ResetState();
};

struct CAuroraBufferList {
    void* m_pElements;
    int m_nCount;
    int m_nCapacity;

    CAuroraBufferList() : m_pElements(0), m_nCount(0), m_nCapacity(0) {}
};

class CAuroraRenderBuffer : public CAuroraRenderObjectBase {
public:
    CAuroraBufferList m_aList;

    CAuroraRenderBuffer(void* pOwner, int nArg2, int nArg3, int nArg4);
    virtual void ResetState();
};

CAuroraRenderBuffer::CAuroraRenderBuffer(void* pOwner, int nArg2, int nArg3, int nArg4)
    : CAuroraRenderObjectBase(pOwner, nArg2, nArg3, nArg4)
{
}

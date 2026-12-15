// Function: je_render_0061cab0
// Address:  0x0061cab0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:07:04.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061cab0
/*
 * Notes:
 * CAurArturoProcedure::CAurArturoProcedure(CAurTexture* pTexture) is the constructor for the Aurora Engine "arturo" procedural texture generator in the Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). It is instantiated by the texture procedure factory when a material or texture descriptor specifies `proceduretype` equal to `"arturo"` (alongside `"perlin"` and `"wave"` procedural generators).
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the 0x54-byte CAurArturoProcedure instance.
 * - `pTexture` (`[esp+0x4]`): pointer to the owning CAurTexture object, forwarded directly to the base class constructor CAurProcedure::CAurProcedure(CAurTexture*).
 * - Base CAurProcedure spans offsets 0x00..0x37 (vtable pointer at 0x00, `m_pTexture` at 0x04, `m_nProcedureType` at 0x08, `m_nFlags` at 0x0C, and internal array/data storage through 0x37).
 * - Derived CAurArturoProcedure fields: `m_nWidth` at 0x38 and `m_nHeight` at 0x3C (both initialized to 15 / 0xF), three dynamically allocated work buffer pointers `m_pBufferA` (0x40), `m_pBufferB` (0x44), and `m_pBufferC` (0x48) (each initialized to NULL and freed in ~CAurArturoProcedure), reserved slot at 0x4C, and `m_nFrameState` at 0x50 (initialized to 0).
 * 
 * Algorithm and side effects:
 * After invoking CAurProcedure::CAurProcedure(pTexture), the constructor sets the default 15x15 Arturo grid dimensions, zeroes the three heap buffer pointers and frame state, installs the CAurArturoProcedure vtable pointer at offset 0x00, and overwrites the base class field `m_nProcedureType` at offset 0x08 with -1 (0xFFFFFFFF) to mark the procedure as uninitialized until its buffers are allocated.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /EHsc), because none of the member assignments after the base constructor call can throw an exception, the compiler omits an SEH registration frame and keeps `this` in ESI across the base call, sharing EAX for the 0xF and 0 stores and scheduling the vtable store immediately before the `-1` write to offset 0x08. Returns `this` in EAX with `ret 0x4`.
 */

#include "je_common.h"

class CAurTexture;

class CAurProcedure {
public:
    CAurProcedure(CAurTexture* pTexture);
    virtual ~CAurProcedure();

    CAurTexture* m_pTexture;
    int m_nProcedureType;
    int m_nFlags;
    uint8_t m_pad10[0x28];
};

class CAurArturoProcedure : public CAurProcedure {
public:
    CAurArturoProcedure(CAurTexture* pTexture);
    virtual ~CAurArturoProcedure();

    int m_nWidth;
    int m_nHeight;
    void* m_pBufferA;
    void* m_pBufferB;
    void* m_pBufferC;
    int m_nReserved;
    int m_nFrameState;
};

CAurArturoProcedure::CAurArturoProcedure(CAurTexture* pTexture)
    : CAurProcedure(pTexture)
{
    m_nWidth = 15;
    m_nHeight = 15;
    m_nFrameState = 0;
    m_pBufferA = 0;
    m_pBufferB = 0;
    m_pBufferC = 0;
    m_nProcedureType = -1;
}

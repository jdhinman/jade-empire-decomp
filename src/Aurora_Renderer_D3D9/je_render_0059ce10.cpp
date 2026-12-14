// Function: je_render_0059ce10
// Address:  0x0059ce10 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:25:42.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059ce10
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for an Aurora D3D9 renderer listener base class with an empty inline virtual destructor (`CAuroraRenderListenerBase::~CAuroraRenderListenerBase`, vtable slot 0 in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x4]` on entry, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Evaluates bit 0 of `nFlags` (`test byte ptr [esp+0x4], 1`) on entry before pushing ESI.
 * 2. Preserves ESI, copies `this` from ECX into ESI, and writes the class vtable pointer into `[esi]` (inlined trivial destructor body).
 * 3. Branches on the zero flag (`je`): when bit 0 is set (`delete` call site), calls global `operator delete(this)` and adjusts ESP by 4 bytes (`__cdecl`); otherwise skips heap deallocation.
 * 4. Moves `this` into EAX, restores ESI, and returns via `ret 0x4`.
 * 
 * Edge cases and codegen notes:
 * - Exact 31-byte, 11-instruction MSVC 7.1 `/O2` scalar deleting destructor thunk for a class with an inline empty virtual destructor (`stack_delta=0`).
 */

class CAuroraRenderListenerBase {
public:
    CAuroraRenderListenerBase();
    virtual ~CAuroraRenderListenerBase() {}
};

CAuroraRenderListenerBase::CAuroraRenderListenerBase() {}

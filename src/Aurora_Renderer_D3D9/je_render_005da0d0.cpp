// Function: je_render_005da0d0
// Address:  0x005da0d0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:25:59.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005da0d0
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for an Aurora D3D9 renderer effect interface base class with an empty inline virtual destructor (`CAuroraRenderEffectBase::~CAuroraRenderEffectBase`, vtable slot 0 in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x4]` on entry, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Tests bit 0 of `nFlags` (`test byte ptr [esp+0x4], 1`) immediately on entry.
 * 2. Saves ESI on the stack, moves `this` from ECX into ESI, and writes the class vtable pointer into `[esi]` (inlined trivial destructor body).
 * 3. Branches on the previously computed zero flag (`je`): when bit 0 is set (`delete` call site), passes `this` to global `operator delete` and pops the 4-byte `__cdecl` argument; otherwise skips heap deallocation.
 * 4. Returns `this` in EAX after restoring ESI (`ret 0x4`).
 * 
 * Edge cases and codegen notes:
 * - Exact 31-byte, 11-instruction MSVC 7.1 `/O2` scalar deleting destructor thunk for a class with an inline empty virtual destructor (`stack_delta=0`).
 */

class CAuroraRenderEffectBase {
public:
    CAuroraRenderEffectBase();
    virtual ~CAuroraRenderEffectBase() {}
};

CAuroraRenderEffectBase::CAuroraRenderEffectBase() {}

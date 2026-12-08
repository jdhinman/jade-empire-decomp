// Function: je_render_005c0310
// Address:  0x005c0310 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:31:04.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0310
/*
 * Notes:
 * Degrees-to-radians converter: a pure leaf function with __cdecl ABI, one float stack argument at [esp+4], and the result returned on x87 ST(0). It multiplies the input by pi/180 (0.017453292f), is linear and monotonic, and has no side effects, so it is safe to call from any context; NaN and infinity propagate per IEEE-754. The engine references it from gameplay and render code (three callers in the index), so it is a shared math helper rather than a class method. Compiler quirk worth knowing: the float literal is materialized in the read-only constant pool and referenced as a DWORD memory operand (fmul ds:<addr>). Writing the same multiply against an extern float global reverses the x87 operand order (fld ds:g; fmul [esp+4]), because c2 then loads the global into st(0) first; the literal is what pins the stack argument as the initial fld. The function has no frame and no callee-saved registers, so the whole body is three instructions.
 */

float DegreesToRadians(float degrees)
{
    return degrees * 0.017453292f;
}

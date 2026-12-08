// Function: je_render_005b4a40
// Address:  0x005b4a40 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:19:41.884Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4a40
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp at VA 0x005b4a40, 10 bytes, part of the D3D9 renderer object. Behavioral role: a flag-accumulation helper - the caller passes a mask of renderer state bits and this call adds them to the flags word stored at this+0x14 without ever clearing bits that were already set. ABI details: __thiscall with this in ECX, the mask arriving as the sole stack argument at [esp+4] at entry, callee cleanup ret 0x4, frameless body, no callee-saved registers touched, no return value, no calls into other code. Invariants and edge cases: the operation is idempotent for a repeated mask, commutative with other OrFlags-style setters, and a zero mask is a no-op in effect (still executes the load/or/store/load sequence in the original binary). Because flags only accumulate, any reset path must live elsewhere in the renderer. Codegen identity: MSVC 2003 stages the argument in eax because the or-memory-operand form needs the source in a register, then folds the compound assignment into a single or dword [ecx+0x14],eax; that is why a plain m_flags |= flags in C++ reproduces the original machine code exactly, with /G7 only affecting constant-pool rendering elsewhere. The two prior swarm giveups recorded on this slot were budget timeouts at 0% with no candidate attached, not technical obstacles.
 */

struct CAuroraRenderer {
    char pad[0x14];
    unsigned int m_flags;

    void OrFlags(unsigned int flags);
};

void CAuroraRenderer::OrFlags(unsigned int flags)
{
    m_flags |= flags;
}

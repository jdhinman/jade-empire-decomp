// Function: je_render_005b4b90
// Address:  0x005b4b90 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:19:44.341Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4b90
/*
 * Notes:
 * Semantic reconstruction: a tiny Aurora_Renderer_D3D9.cpp __thiscall member function with no stack arguments (plain ret, no immediate) whose only effect is storing the constant 1 into the 16-bit field at this+0x12a. The WORD-sized store in the target rules out int (would be a DWORD store) and bool/char (would be a BYTE store), so the field is declared short and reached through explicit padding of 0x12a bytes, mirroring the real class layout. The function returns void, so the compiler emits no EAX setup; a constructor form would add mov eax,ecx because constructors return this, which the target does not have. Calling convention is the ordinary non-static member __thiscall (this in ECX, callee-cleanup of zero bytes), matching ret without an operand. Length is 10 bytes: a 7-byte mov word [ecx+0x12a],0x1 plus a 1-byte ret, with alignment padding outside the function body. In engine terms this is a dirty-flag setter: marking the renderer state at offset 0x12a invalidates whatever cached D3D9 state the owning object holds, and the caller relies on the flag being a full word so later code can test or clear it without byte aliasing concerns.
 */

class CRendererState
{
public:
    void MarkDirty();

private:
    char  m_pad[0x12a];
    short m_nDirtyFlag;
};

void CRendererState::MarkDirty()
{
    m_nDirtyFlag = 1;
}

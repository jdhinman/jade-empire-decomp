// Function: je_crt_00518930
// Address:  0x00518930 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:22.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518930
/*
 * Notes:
 * Subsystem & Role:
 * String getter (`CChapterNarrowPanel::GetBodyText`, adjacent to `chapnarrow`, `lti_chapnarrow`, `ListBoxText`, `TitleLabel`, `LabelText`, and `camerahook`) in `Engine_Runtime_CRT.cpp` that returns a copy of the chapter screen body text string (`m_sBodyText` at `+0x20`) by value.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` hidden-return-slot convention (`this` in `ECX`, pointer to caller-allocated `CExoStringObj` return slot at `[esp+0xc]` after prologue pushes, callee-cleaned via `ret 0x4`):
 * - `this + 0x20` (`m_sBodyText`): embedded `CExoStringObj` member copied into the hidden return slot.
 * Returns the hidden return-slot pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 4 bytes on the stack (`push ecx`) for MSVC's internal return-object construction flag and saves `ESI`.
 * 2. Loads the hidden return-slot pointer into `ESI`, computes `&this->m_sBodyText` (`ecx + 0x20`), pushes it, sets `ECX = ESI`, zeroes the construction flag `[esp+0x8] = 0`, and invokes `CExoStringObj::CExoStringObj(const CExoStringObj&)` (`0x00653540`).
 * 3. Returns `ESI` in `EAX`, restores `ESI` and stack, and pops the hidden pointer (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Returning a class with a non-trivial copy constructor and `throw()` destructor by value (`return m_sBodyText;`) causes MSVC 7.1 `/O2 /Oy` to emit the hidden return-UDT flag (`push ecx` + `mov DWORD PTR [esp+0x8], 0x0`) and exact 12-instruction, 32-byte sequence with zero stack delta.
 */

class CExoStringObj {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoStringObj(const CExoStringObj& rOther);
    ~CExoStringObj() throw();
};

class CChapterNarrowPanel {
public:
    unsigned char m_pad00[0x20];
    CExoStringObj m_sBodyText;

    CExoStringObj GetBodyText();
};

CExoStringObj CChapterNarrowPanel::GetBodyText() {
    return m_sBodyText;
}

// Function: je_crt_004fcd10
// Address:  0x004fcd10 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:37.794Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fcd10
/*
 * Notes:
 * Purpose: Virtual destructor for a derived runtime/scene object (`sub_004fcd10::~sub_004fcd10`, VA 0x004FCD10, 157 bytes, `Engine_Runtime_CRT.cpp`) inheriting from a polymorphic base class at offset `+0x00`. On entry it restores its own vtable pointer, invokes a pre-cleanup helper (`je_crt_004d8d00`), explicitly clears an animation subobject at `+0x198` (`je_anim_004fe880`), deletes an owned non-polymorphic animation subobject pointer at `+0x1b8` and clears the pointer to NULL, and then executes reverse-order C++ member and base-class destruction.
 * 
 * Struct Layout & Callees:
 * - `+0x00` (`BaseObj`, size `0x40`): Polymorphic base class with vtable pointer at `+0x00`, pre-cleanup helper `je_crt_004d8d00` (`__thiscall` with `ecx == this`), and base destructor `je_crt_004d8da0`.
 * - `+0x40` (`Member40`, size `0x158` including padding to `+0x198`): Embedded AI/walk-mesh container subobject destroyed by `je_ai_004dd620`.
 * - `+0x198` (`Member198`, size `0x20`): Embedded animation subobject whose `Clear()` method and destructor both resolve to `je_anim_004fe880` (consistent with COMDAT folding or a destructor delegating to `Clear()`).
 * - `+0x1b8` (`SubObj* m_pSubObj`): Heap-allocated non-polymorphic animation object destroyed via direct non-virtual destructor `je_anim_004fb530` followed by `operator delete` (`je_crt_006b2306`, `__cdecl`, `add esp, 4`).
 * 
 * ABI & MSVC 2003 Codegen Rationale:
 * - Uses `__thiscall` (`this` in `ecx`, 0 stack arguments, plain `ret`) with `/Oy` frame-pointer omission and `/EHsc` structured exception handling (`fs:0x0`).
 * - `this` is preserved in `esi` and spilled to `[esp+0xc]` for the EH unwind funclet. Because three constructed subobjects (`BaseObj`, `Member40`, `Member198`) require unwinding if the destructor body throws, MSVC initializes EH state `[esp+0x18]` to `2` on body entry, steps it down to `1` (byte write) before `~Member198()`, `0` (byte write) before `~Member40()`, and `-1` (`0xffffffff`) before `~BaseObj()`.
 * - Caching `&m_member198` in `edi` (`lea edi, [esi+0x198]`) allows reuse across both `m_member198.Clear()` and `~Member198()`. Unconditional `m_pSubObj = 0;` after `delete m_pSubObj;` places `mov DWORD PTR [esi+0x1b8], 0` after the null-check join label (`je L26`), interleaved with `mov ecx, edi`.
 * 
 * Edge Cases:
 * - Safe when `m_pSubObj` at `+0x1b8` is NULL: the `test ebp, ebp / je` branch skips both `~SubObj()` and `operator delete`, still zeroing `[esi+0x1b8]` unconditionally before unwinding the embedded subobjects and base class.
 */

#include "je_common.h"

struct SubObj {
    uint32_t m_data;
    ~SubObj();
};

struct Member40 {
    uint8_t m_pad[0x158];
    ~Member40();
};

struct Member198 {
    uint8_t m_pad[0x20];
    ~Member198();
    void Clear();
};

struct BaseObj {
    uint8_t m_pad[0x3c];
    virtual ~BaseObj();
    void PreCleanup();
};

struct sub_004fcd10 : public BaseObj {
    Member40 m_member40;
    Member198 m_member198;
    SubObj *m_pSubObj;

    virtual ~sub_004fcd10();
};

sub_004fcd10::~sub_004fcd10() {
    PreCleanup();
    m_member198.Clear();
    delete m_pSubObj;
    m_pSubObj = 0;
}

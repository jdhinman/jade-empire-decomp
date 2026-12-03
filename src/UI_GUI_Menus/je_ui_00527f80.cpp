// Function: je_ui_00527f80
// Address:  0x00527f80 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:00.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527f80
/*
 * Notes:
 * Purpose: Trivial member accessor in UI_GUI_Menus.cpp (VA 0x00527f80, 4 bytes) that returns a 32-bit value or pointer stored at offset +0x04 of a GUI menu element object. Called by je_res_00663f80 during UI/resource handling.
 * Struct Layout: Offset +0x00 (4 bytes) is typically the vtable pointer or base header field; offset +0x04 (uint32_t m_value) holds the retrieved 32-bit field (commonly a buffer length, ID, or child pointer in BioWare Odyssey/Aurora UI classes).
 * Calling Convention: 32-bit x86 __thiscall (modeled equivalently as __fastcall with a single pointer in ECX and no stack arguments, returning in EAX with plain ret).
 * VC7.1 Codegen Idioms: Under MSVC .NET 2003 (/O2 /Oy), frame pointer omission removes prologue/epilogue entirely for leaf accessors, emitting a single 3-byte memory load into EAX followed by a 1-byte ret.
 */

#include "je_common.h"

struct GuiMenuElement {
    uint8_t pad00[0x4];
    uint32_t m_value;
};

uint32_t __fastcall sub_00527f80(const GuiMenuElement* element) {
    return element->m_value;
}

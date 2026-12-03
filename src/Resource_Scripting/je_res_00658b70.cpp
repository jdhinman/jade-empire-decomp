// Function: je_res_00658b70
// Address:  0x00658b70 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:02:36.186Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658b70
/*
 * Notes:
 * Purpose: returns the uint32 stored at +0x14 of a resource-scripting object (Resource_Scripting.cpp). Inputs: `this` in ECX. Output: the value in EAX. Side effects: none. Invariant: the field offset is 0x14, so any layout change before it breaks this getter. Compiler note: a constant-offset dword load through ECX under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy compiles to a single mov into EAX with no frame.
 */

struct ResourceScriptSubObject {
    uint8_t m_pad00[0x14];
    uint32_t m_field14;
};

uint32_t __fastcall sub_00658b70(ResourceScriptSubObject* self)
{
    return self->m_field14;
}

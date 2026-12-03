// Function: je_res_0064fa90
// Address:  0x0064fa90 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:02:15.974Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fa90
/*
 * Notes:
 * Purpose: returns the uint32 stored at +0x3c of a resource-scripting object (Resource_Scripting.cpp). Caller: je_crt_00641360 reads it through the object pointer. Inputs: `this` in ECX. Output: the value in EAX. Side effects: none. Invariant: the field offset is 0x3c, so any layout change before it breaks this getter. Compiler note: under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy a constant-offset dword load through ECX compiles to a single mov into EAX.
 */

struct ResourceScriptSubObject {
    uint8_t m_pad00[0x3c];
    uint32_t m_field3c;
};

uint32_t __fastcall sub_0064fa90(ResourceScriptSubObject* self)
{
    return self->m_field3c;
}

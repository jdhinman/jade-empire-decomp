// Function: je_render_0059d350
// Address:  0x0059d350 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:24:23.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d350
/*
 * Notes:
 * sub_0059d350 is a tiny __thiscall predicate in Aurora_Renderer_D3D9.cpp. It reads a 32-bit signed integer member at this + 0xd8 and returns boolean true in AL if and only if the value is not -1; it returns false only when field_0xd8 == -1. There are no stack arguments, no global accesses, no calls, no side effects, no state mutation, no additional member reads, and no frame allocation. The reconstruction marks the method const. The recovered ABI is __thiscall with this in ECX; return is boolean in AL; member offset is 0xd8; member width is 32 bits; comparison polarity is SETNE after CMP against immediate -1. The emitted body is cmp DWORD PTR [ecx+0xd8],0xffffffff; setne al; ret. Field and class names are reconstruction placeholders because no symbol metadata was recovered. The only recorded caller in the packet is je_render_005fbbb0. The precise engine purpose is unknown: -1 produces false, but no broader sentinel, ownership, lifetime, thread-safety, or invariant beyond the instruction-level condition is inferred. This tiny predicate can serve callers that test whether a 32-bit slot/index/handle member has been assigned a value other than -1, but no stronger renderer role is claimed without caller evidence. Full-TU MSVC matching requires preserving member width, offset, immediate value, return type behavior, const/non-const ABI compatibility at the call site, and the explicit bool-cast source shape used to avoid an extra XOR instruction in MSVC codegen.
 */

struct Render59D350 {
    char pad_0x00[0xd8];
    int field_0xd8;

    bool is_field_set() const;
};

bool Render59D350::is_field_set() const
{
    return (bool)(field_0xd8 != -1);
}

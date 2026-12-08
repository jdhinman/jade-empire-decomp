// Function: je_render_0064a4f0
// Address:  0x0064a4f0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:25:54.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a4f0
/*
 * Notes:
 * Semantics: one-field mutator on an Aurora engine renderer object; it writes a byte-sized mode/flag member at offset 0x34. ABI: non-virtual __thiscall member function, this arrives in ECX, one 4-byte stack argument cleaned by the callee (ret 0x4). Evidence for types: the mov al load proves the parameter is 1 byte (an int parameter would load with mov eax), and the direct mov store with no read-modify-write proves the member is a plain unsigned char rather than a bitfield. No null check, no virtual dispatch and no locals, so no stack frame and no /GS cookie is emitted.
 */

struct CObject {
    char m_pad[0x34];
    unsigned char m_value;
    void SetValue(unsigned char value);
};

void CObject::SetValue(unsigned char value)
{
    m_value = value;
}

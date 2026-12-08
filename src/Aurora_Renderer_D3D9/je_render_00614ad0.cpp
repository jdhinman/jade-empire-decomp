// Function: je_render_00614ad0
// Address:  0x00614ad0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:23:53.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614ad0
/*
 * Notes:
 * Setter for a one-byte flag at offset 0x4c of the Aurora D3D9 renderer object. ABI is __thiscall: this arrives in ECX, the single argument is on the stack at [esp+4], and the callee pops it with ret 4. The field is exactly one byte wide, so both the parameter and the member are unsigned char: the argument is read with mov al (not mov eax) and stored with mov BYTE PTR [ecx+0x4c],al. If the member were declared int, the compiler would emit a dword load/store and the function would grow past 10 bytes; if the parameter were int, the load would be mov eax. The function is a leaf with no locals and no calls, so no frame is allocated and the incoming argument slot stays at [esp+4]. The out-of-line member definition is deliberate: an in-class inline definition of an unreferenced method is not emitted as a COMDAT, so the verifier would have no symbol to match. The class body only needs the field at the right offset; surrounding members are irrelevant because the store uses a constant displacement from this.
 */

class CAuroraRenderer
{
public:
    void SetFlag(unsigned char nValue);

private:
    char          m_pad[0x4c];
    unsigned char m_nFlag4c;
};

void CAuroraRenderer::SetFlag(unsigned char nValue)
{
    m_nFlag4c = nValue;
}

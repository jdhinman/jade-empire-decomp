// Function: je_render_0064a4e0
// Address:  0x0064a4e0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:26:07.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a4e0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp tiny accessor on a render object: this arrives in ECX under __thiscall and the single stack argument occupies one dword slot at [esp+4], of which only the low byte is consumed. The function stores that byte into the unsigned char member at this+0x4 and returns void; there are no calls, guards or locals, so the body is two instructions plus ret 4. The unsigned char types on both the parameter and the field are load-bearing: an int on either side would widen the load and store to EAX and a dword store, changing both the instruction forms and the size. The padding array places the field without inventing the earlier members. ret 4 is the callee cleaning the one stack slot even though only its low byte is used, so callers should treat the argument as byte-valued despite the dword slot.
 */

struct CAuroraRenderObject
{
    unsigned char m_pad[0x4];
    unsigned char m_flag;

    void SetFlag(unsigned char value);
};

void CAuroraRenderObject::SetFlag(unsigned char value)
{
    m_flag = value;
}

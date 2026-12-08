// Function: je_render_005dbf80
// Address:  0x005dbf80 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:21:50.339Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf80
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp accessor on a render object: this arrives in ECX under __thiscall, the single stack argument is one dword slot at [esp+4] whose low byte is the value, and the function stores that byte into the unsigned char member at this+0x4a and returns void. There are no calls, no frame, and no guards, so the whole body is two instructions plus ret 4. The unsigned char types are load-bearing: an int parameter or field would widen the load and store to EAX and a dword store, whereas unsigned char on both sides gives mov al,[esp+4] and mov byte [ecx+0x4a],al exactly. The padding array char[0x4a] places the field without inventing the earlier members. ret 4 reflects thiscall callee cleanup of the one stack slot even though only its low byte is consumed; callers should treat the argument as byte-valued despite the dword stack slot.
 */

struct CAuroraRenderObject
{
    unsigned char m_pad[0x4a];
    unsigned char m_flag;

    void SetFlag(unsigned char value);
};

void CAuroraRenderObject::SetFlag(unsigned char value)
{
    m_flag = value;
}

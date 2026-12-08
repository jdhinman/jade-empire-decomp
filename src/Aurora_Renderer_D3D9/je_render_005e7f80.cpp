// Function: je_render_005e7f80
// Address:  0x005e7f80 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:24:04.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7f80
/*
 * Notes:
 * Setter for a byte-sized flag of an Aurora renderer object. The method is __thiscall: the object pointer arrives in ECX, the single value argument is pushed on the stack, and the callee pops it (ret 0x4) because thiscall methods clean their own stack arguments. The stored field sits at offset 0x8 of the object, so the model declares two unused 32-bit fields before it to pin the layout. The compiler emits a one-byte load (mov al, [esp+4]) and a one-byte store (mov [ecx+8], al) because both the parameter and the field are unsigned char; widening either side to int would switch the store to a dword move and break the match. No return value is produced: the function leaves EAX untouched, so the source returns void.
 */

struct CObject {
    unsigned int m_field0;
    unsigned int m_field4;
    unsigned char m_byte8;

    void SetByte8(unsigned char value);
};

void CObject::SetByte8(unsigned char value) {
    m_byte8 = value;
}

// Function: je_game_00513d90
// Address:  0x00513d90 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:10:20.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513d90
/*
 * Notes:
 * Updates bit 0 of a packed 32-bit state bitfield word on a game-logic object using a single boolean/integer flag parameter.
 * 
 * Role and subsystem: Part of the BioWare Aurora/Odyssey gameplay logic layer (BioWare_GameLogic.cpp). Provides a compact mutator for a 1-bit status flag stored at the least significant bit of the 32-bit bitfield storage word at offset 0x38 of the owning object.
 * 
 * Parameters and struct layout: Standard __thiscall member function taking implicit this in ECX and a single 32-bit integer parameter bActive at [esp+0x4], returning void with callee cleanup (ret 0x4). Modifies only bit 0 (m_bActive : 1) of the unsigned 32-bit bitfield word at this+0x38 while leaving bits 1..31 untouched.
 * 
 * Algorithm and invariants: Only the least significant bit of bActive is written into bit 0 of the bitfield; passing any even value clears the flag and any odd value sets it. No null-pointer check or side effects outside the single 32-bit bitfield word occur.
 * 
 * Compiler codegen: For a 1-bit unsigned int bitfield assignment (m_bActive = bActive), MSVC 7.1 /O2 emits the branchless xor-and-xor idiom (mov eax,[ecx+0x38]; xor eax,[esp+0x4]; and eax,1; xor [ecx+0x38],eax; ret 4), producing 5 instructions in 16 bytes with zero stack frame overhead.
 */

class CGameStateFlags {
public:
    unsigned char m_pad00[0x38];
    unsigned int m_bActive : 1;

    void SetActive(int bActive);
};

void CGameStateFlags::SetActive(int bActive) {
    m_bActive = bActive;
}

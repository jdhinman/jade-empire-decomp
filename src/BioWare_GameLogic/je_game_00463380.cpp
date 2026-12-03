// Function: je_game_00463380
// Address:  0x00463380 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-01T16:28:07.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00463380
/*
 * Notes:
 * Verified reconstruction (pattern lane, setter family). Target is a 10-byte thiscall member setter: mov eax,[esp+0x4] fetches the single caller-pushed argument, mov [ecx+0x10],eax stores it through the ECX receiver into the field at offset 0x10, ret 0x4 pops the argument. Modeled as a padded-class member whose definition assigns the parameter to the field at exactly that byte offset; C2 emits the identical three-instruction sequence under /O2 with frame-pointer omission, no register saves needed since only EAX is touched. Branch/call displacements masked by the packet do not apply here (no control flow). Final submission turn reported FULL_TU_MATCH with an empty structural diff and the winning candidate blob recorded in the ledger for the decomp of the shipped Jade Empire special-edition executable.
 */

struct PadObj
{
    uint8_t pad[0x10];
    uint32_t field;
    void Set(uint32_t v1);
};
void PadObj::Set(uint32_t v1)
{
    field = v1;
}

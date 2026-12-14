// Function: je_res_00660710
// Address:  0x00660710 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:45.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660710
/*
 * Notes:
 * BioWare Aurora Engine BIF/KEY resource table accessor `CBifResourceTable::GetEntrySize(unsigned int nResourceId)` (22 bytes, `__thiscall`, `ret 0x4`).
 * 
 * Role & Subsystem:
 * Extracts the 14-bit variable-resource index (`nResourceId & 0x3FFF`) from a packed Aurora resource ID and returns the 32-bit file size (at `+0x08`) of the corresponding 16-byte `CBifResourceEntry` descriptor.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CBifResourceTable*` instance.
 *   - `+0x2C`: `CBifResourceEntry* m_pEntries` — array of 16-byte resource table entries (`+0x08` = `m_nFileSize`).
 * - `nResourceId` (`[esp+0x4]`): Packed Aurora BIF resource ID whose low 14 bits (`0x3FFF`) index into `m_pEntries`.
 * 
 * Algorithm & Side Effects:
 * 1. Masks `nResourceId` with `0x3FFF` and shifts left by 4 (`* sizeof(CBifResourceEntry)`).
 * 2. Reads `[m_pEntries + index*16 + 0x08]` into `eax` and returns (`ret 0x4`). Pure read-only accessor.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits a 6-instruction frameless indexed load (`mov eax, [esp+4]; mov ecx, [ecx+0x2c]; and eax, 0x3fff; shl eax, 4; mov eax, [eax+ecx+8]; ret 4`).
 */

struct CBifResourceEntry
{
    unsigned int m_nId;
    unsigned int m_nOffset;
    unsigned int m_nFileSize;
    unsigned int m_nResType;
};
class CBifResourceTable
{
public:
    unsigned char m_pad00[0x2C];
    CBifResourceEntry* m_pEntries;
    unsigned int GetEntrySize(unsigned int nResourceId);
};
unsigned int CBifResourceTable::GetEntrySize(unsigned int nResourceId)
{
    return m_pEntries[nResourceId & 0x3FFF].m_nFileSize;
}

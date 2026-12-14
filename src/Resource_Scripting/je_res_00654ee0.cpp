// Function: je_res_00654ee0
// Address:  0x00654ee0 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:19.675Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654ee0
/*
 * Notes:
 * CResRef::GetLength (0x00654ee0, 18 B) computes the bounded string length (0..16) of a fixed-size 16-byte BioWare Aurora `CResRef` resource reference name stored inline at `this + 0x00`.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking no arguments and returning `unsigned char` in `al` (`this` in `ecx`, `ret`).
 * - `CResRef`: 16-byte fixed character buffer `char m_szName[16]` at offset `+0x00` (not guaranteed to be NUL-terminated when all 16 characters are used).
 * 
 * Algorithm & edge cases:
 * 1. Initializes `nLen = 0` (`xor al, al`).
 * 2. Loops while `m_szName[nLen] != 0`: increments `nLen` (`add al, 1`) and stops if `nLen >= 16` (`cmp al, 0x10; jb loop`).
 * 3. Returns `nLen` in `al` (0 for an empty ResRef, 16 for a full non-NUL-terminated 16-character ResRef).
 * 
 * Codegen notes:
 * Using an `unsigned char` loop counter with `while (m_szName[nLen] != 0)` and a post-increment `if (nLen >= 16) break;` compiles under MSVC 7.1 `/O2 /G7` to the exact 8-instruction 18-byte loop (`xor al, al; movzx edx, al; cmp BYTE PTR [edx+ecx], 0; je; add al, 1; cmp al, 0x10; jb; ret`).
 */

struct CResourceKey
{
    char m_szName[16];

    unsigned char GetLength();
};

unsigned char CResourceKey::GetLength()
{
    unsigned char nLen = 0;
    do
    {
        if (m_szName[nLen] == 0)
            break;
        ++nLen;
    }
    while (nLen < 16);
    return nLen;
}

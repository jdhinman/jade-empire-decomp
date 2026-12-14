// Function: je_game_00474c10
// Address:  0x00474c10 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:47:47.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474c10
/*
 * Notes:
 * CGameIndexedBuffer::SetEntry (BioWare_GameLogic.cpp, VA 0x00474c10, 36 bytes) performs a bounds-checked write of a 32-bit integer value into a heap-backed array pointed to by offset +0x18, returning `1` on success and `0` if `nIndex` is out of range.
 * 
 * Role & Subsystem:
 * Belongs to the BioWare game-logic subsystem (`BioWare_GameLogic.cpp`). Provides safe indexed mutation of a 32-bit entry buffer (such as slot IDs, flags, or indexed handles) whose active element count is stored at offset +0x04 and whose backing pointer is stored at offset +0x18.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CGameIndexedBuffer` instance.
 * - `nIndex` (`[esp+0x4]`): signed 32-bit index to update.
 * - `nValue` (`[esp+0x8]`): 32-bit value to store; both arguments are callee-cleaned via `ret 0x8`.
 * - `+0x04` (`m_nCount`): signed 32-bit upper bound for valid indices (`0 <= nIndex < m_nCount`).
 * - `+0x18` (`m_pEntries`): pointer to contiguous array of 32-bit entries.
 * - Returns `int` in EAX: `1` if written, `0` if `nIndex < 0` or `nIndex >= m_nCount`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nIndex` into EAX and checks `nIndex < 0` (`test eax, eax; jl`) and `nIndex >= m_nCount` (`cmp eax, DWORD PTR [ecx+0x4]; jge`).
 * 2. If either bounds check fails, returns `0` (`xor eax, eax; ret 0x8`) without modifying memory.
 * 3. Otherwise loads `m_pEntries` into ECX and `nValue` into EDX, stores `nValue` at `[ecx + eax*4]`, and returns `1` (`mov eax, 1; ret 0x8`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame and no callee-saved register spills, using `eax`, `ecx`, and `edx` exclusively.
 */

class CGameIndexedBuffer {
public:
    unsigned char m_pad00[0x04];
    int m_nCount;
    unsigned char m_pad08[0x10];
    int* m_pEntries;

    int SetEntry(int nIndex, int nValue);
};

int CGameIndexedBuffer::SetEntry(int nIndex, int nValue) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        return 0;
    }
    m_pEntries[nIndex] = nValue;
    return 1;
}

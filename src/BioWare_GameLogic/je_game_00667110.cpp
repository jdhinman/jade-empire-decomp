// Function: je_game_00667110
// Address:  0x00667110 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:52:58.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00667110
/*
 * Notes:
 * Default constructor (`CStatFieldTable::CStatFieldTable`) in `BioWare_GameLogic.cpp` that initializes a fixed 44-field (`0x2c`) packed data record table and clears its backing byte buffer.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, preserved in `ebx` and returned in `eax`): `CStatFieldTable*` with:
 *   - `+0x000`: `unsigned char m_aRawData[0x16c]` (364 bytes / `0x5b` dwords of packed field storage)
 *   - `+0x16c`: `int m_nUsedBytes`
 *   - `+0x170`: `int m_aFieldOffsets[0x2c]` (44 signed offsets initialized to `-1`)
 *   - `+0x220`: `int m_aFieldSizes[0x2c]` (44 field byte sizes populated via `GetFieldSize(int)`)
 * 
 * Algorithm & Side Effects:
 * Iterates `i` from `0` to `43` (`0x2c`), setting `m_aFieldOffsets[i] = -1` (unallocated) and querying `GetFieldSize(i)` to fill `m_aFieldSizes[i]`. Next, zero-fills the `0x16c`-byte `m_aRawData` buffer via `memset`, sets `m_nUsedBytes = 0`, and returns `this`.
 * 
 * Compiler Codegen:
 * Compiled as a `__thiscall` constructor (`ret` with 0 stack args), preserving `ebx`/`esi`/`edi`. MSVC 7.1 walks `edi` along `m_aFieldSizes` (`[ebx+0x220]`) while addressing `m_aFieldOffsets` at `[edi-0xb0]`, then emits inline `rep stosd` (`ecx = 0x5b`, `eax = 0`) for `memset` and reuses `eax = 0` to clear `[ebx+0x16c]`.
 */

#include "je_common.h"
#include <string.h>

class CStatFieldTable {
public:
    unsigned char m_aRawData[0x16c];
    int m_nUsedBytes;
    int m_aFieldOffsets[0x2c];
    int m_aFieldSizes[0x2c];

    CStatFieldTable();
    int GetFieldSize(int nFieldIndex);
};

CStatFieldTable::CStatFieldTable() {
    for (int i = 0; i < 0x2c; ++i) {
        m_aFieldOffsets[i] = -1;
        m_aFieldSizes[i] = GetFieldSize(i);
    }
    memset(m_aRawData, 0, sizeof(m_aRawData));
    m_nUsedBytes = 0;
}

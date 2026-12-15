// Function: je_res_0064faa0
// Address:  0x0064faa0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:46.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064faa0
/*
 * Notes:
 * CResTXB::GetTXBDataSize (VA 0x0064faa0, 15 bytes, Resource_Scripting.cpp / restxb.cpp) is a lightweight __thiscall accessor on BioWare's binary texture resource class CResTXB, positioned directly between GetTXBData (0x0064fa90, returning +0x3C) and ClearTXBData (0x0064fab0, zeroing fields +0x28 through +0x44) and just ahead of OnResourceServiced (0x0064fad0, referencing ".\restxb.cpp" and "Bad binary texture format!").
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX (`CResTXB*`), zero stack arguments.
 * - `+0x28` (`int m_bCompressed`): non-zero when the TXB payload uses compressed texture storage.
 * - `+0x2C` (`int m_bLoaded`): flag indicating whether header and payload pointers have been populated.
 * - `+0x30` (`uint32_t m_nUncompressedSize`): uncompressed pixel data size in bytes (populated from the 128-byte TXB header during OnResourceServiced).
 * - `+0x34` (`uint32_t m_nCompressedSize`): compressed payload byte size when `m_bCompressed` is set.
 * 
 * Behavior & Codegen:
 * Checks `m_bCompressed` via `mov eax, [ecx+0x28]; test eax, eax; je`; when non-zero, returns `m_nCompressedSize` (`[ecx+0x34]`), otherwise falls into the second return block for `m_nUncompressedSize` (`[ecx+0x30]`). No side effects, no stack frame, and no null checks on `this`; callers must ensure the TXB resource is serviced before querying its byte size.
 */

#include "je_common.h"

class CResTXB {
public:
    unsigned char m_pad00[0x28];
    int m_bCompressed;
    int m_bLoaded;
    uint32_t m_nUncompressedSize;
    uint32_t m_nCompressedSize;

    uint32_t GetTXBDataSize();
};

uint32_t CResTXB::GetTXBDataSize() {
    if (m_bCompressed) {
        return m_nCompressedSize;
    }
    return m_nUncompressedSize;
}

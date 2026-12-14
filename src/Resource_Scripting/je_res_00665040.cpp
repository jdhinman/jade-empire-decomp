// Function: je_res_00665040
// Address:  0x00665040 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:05:39.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665040
/*
 * Notes:
 * CCompoundFileReader::ReadUInt32LE (0x00665040, 49 bytes, Resource_Scripting.cpp) is a little-endian 32-bit unsigned integer reader helper belonging to the OLE2 / Compound File Binary Format (Structured Storage) parser used by the resource and scripting subsystem.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the compound file reader instance. Offset +0x08 (`m_aHeader[512]`) stores the 512-byte compound file header buffer.
 * - `nOffset` ([esp+0x4]): Byte offset within the target buffer to read from.
 * - `pBuffer` ([esp+0x8]): Optional source byte buffer. When null, the method falls back to `this->m_aHeader` (`lea eax, [ecx+0x8]`).
 * 
 * Algorithm & Usage:
 * The method is pure and side-effect-free. It reads four consecutive bytes at `pBuffer[nOffset]` through `pBuffer[nOffset + 3]` and assembles them into a 32-bit little-endian unsigned integer via nested 8-bit shifts and bitwise ORs rather than an unaligned 32-bit dereference. Its caller at 0x006650d0 iterates 128-byte OLE2 directory entries and invokes this helper with `nOffset = 0x74` and the directory entry pointer to read the stream's starting sector field.
 * 
 * Edge Cases & Codegen:
 * No bounds checking is performed; callers must ensure `nOffset + 3` lies within `pBuffer` (or within the 512-byte header when `pBuffer` is null). Under MSVC 7.1 `/O2`, the nested shift-OR expression compiles directly into `xor edx, edx`, high/low byte loads into `dh` and `dl` for bytes 3 and 2, `movzx` loads for bytes 1 and 0, and two `shl edx, 8` + `or` steps, reproducing all 17 instructions with `ret 0x8`.
 */

#include "je_common.h"

class CCompoundFileReader {
public:
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    uint8_t  m_aHeader[512];

    uint32_t ReadUInt32LE(int nOffset, const uint8_t* pBuffer);
};

uint32_t CCompoundFileReader::ReadUInt32LE(int nOffset, const uint8_t* pBuffer) {
    if (!pBuffer) {
        pBuffer = m_aHeader;
    }
    return ((((((uint32_t)pBuffer[nOffset + 3] << 8) | pBuffer[nOffset + 2]) << 8) | pBuffer[nOffset + 1]) << 8) | pBuffer[nOffset];
}

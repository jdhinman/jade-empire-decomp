// Function: je_res_00697c40
// Address:  0x00697c40 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:58:34.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697c40
/*
 * Notes:
 * CNWSDataStream::ReadTaggedInt (Resource_Scripting.cpp, __thiscall, ECX=this, 2 stack args, ret 0x8) parses a type-tagged big-endian 32-bit signed integer from a serialized script data buffer.
 * 
 * Layout & Parameters:
 * - this+0x08 (char* m_pBuffer): pointer to the raw serialized byte buffer.
 * - pOffset (int32_t*, [esp+0x04]): in/out byte offset into m_pBuffer; advanced by 5 bytes on a successful read.
 * - pValue (int32_t*, [esp+0x08]): output pointer receiving the decoded 32-bit signed integer.
 * - Return value (int32_t in EAX): 1 if the tag byte matches 'i' (0x69) and an integer was decoded; 0 otherwise (leaving *pValue and *pOffset untouched).
 * 
 * Algorithm & Edge Cases:
 * Inspects m_pBuffer[*pOffset] for the ASCII tag 'i' (0x69). When matched, reconstructs a big-endian 32-bit integer from the next four bytes: m_pBuffer[*pOffset + 1] is sign-extended as the most-significant byte, then shifted left by 8 and summed successively with the unsigned low-8-bit values of bytes +2, +3, and +4. Stores the result to *pValue and increments *pOffset by 5.
 * 
 * Codegen Notes:
 * Using a local int32_t bResult = 0 and casting bytes +2..+4 through (uint32_t)... & 0xFF inside a single expression prevents MSVC 7.1 (/O2) from collapsing the loads into movzx, reproducing the exact xor+mov+and 0xFF and movsx+and 0xFF sequence as well as the EBX/ESI/EDI register allocation.
 */

#include "je_common.h"

class CNWSDataStream
{
public:
    uint8_t m_pad00[8]; // 0x00 .. 0x07
    char*   m_pBuffer;  // 0x08

    int32_t ReadTaggedInt(int32_t* pOffset, int32_t* pValue);
};

int32_t CNWSDataStream::ReadTaggedInt(int32_t* pOffset, int32_t* pValue)
{
    int32_t bResult = 0;
    if (m_pBuffer[*pOffset] == 'i')
    {
        *pValue = ((((((int32_t)m_pBuffer[*pOffset + 1] << 8)
            + ((uint32_t)m_pBuffer[*pOffset + 2] & 0xFF)) << 8)
            + ((uint32_t)m_pBuffer[*pOffset + 3] & 0xFF)) << 8)
            + ((uint32_t)m_pBuffer[*pOffset + 4] & 0xFF);
        *pOffset += 5;
        bResult = 1;
    }
    return bResult;
}

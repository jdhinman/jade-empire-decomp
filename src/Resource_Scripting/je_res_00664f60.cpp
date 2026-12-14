// Function: je_res_00664f60
// Address:  0x00664f60 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:23.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00664f60
/*
 * Notes:
 * Subsystem & Role:
 * Resource stream EOF predicate CResStream::IsAtEndOfStream in Resource_Scripting.cpp. Checks whether the provided stream buffer pointer is non-null and its current read position (+0x3C) has reached or exceeded its total length (+0x38), returning 1 at EOF or 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - pBuffer ([esp+0x04]): CResStreamBuffer* nullable stream state with int m_nLength at +0x38 and int m_nPosition at +0x3C.
 * 
 * Algorithm & Side Effects:
 * 1. Loads pBuffer into ECX and pre-zeroes EAX; returns 0 immediately if pBuffer is NULL.
 * 2. Compares pBuffer->m_nPosition (+0x3C) >= pBuffer->m_nLength (+0x38) and returns 0/1 via xor edx, edx; setge dl; mov eax, edx (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 10 instructions of the MSVC 7.1 /O2 null-checked comparison with zero stack delta.
 */

struct CResStreamBuffer {
    unsigned char m_pad00[0x38];
    int m_nLength;
    int m_nPosition;
};

class CResStream {
public:
    int IsAtEndOfStream(CResStreamBuffer* pBuffer);
};

int CResStream::IsAtEndOfStream(CResStreamBuffer* pBuffer) {
    int bAtEnd = 0;
    if (pBuffer != 0) {
        bAtEnd = (pBuffer->m_nPosition >= pBuffer->m_nLength);
    }
    return bAtEnd;
}

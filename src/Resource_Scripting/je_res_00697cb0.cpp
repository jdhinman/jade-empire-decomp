// Function: je_res_00697cb0
// Address:  0x00697cb0 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:25.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697cb0
/*
 * Notes:
 * Purpose: Deserializes a length-prefixed string record from a binary scripting/resource stream in Resource_Scripting.cpp. Checks whether the byte at the current stream cursor equals the ASCII tag 's' (0x73). When matched, it decodes a 32-bit big-endian byte length from the next four bytes (cursor+1 through cursor+4), advances the cursor by 5 bytes past the tag and length header, constructs a temporary 12-byte string object from m_pBuffer + *pOffset with length nLen (callee je_crt_006535d0), assigns it to *pOut via operator= (je_crt_00653700), destroys the temporary (je_render_005a1a50), advances *pOffset by nLen, and returns 1. Struct layout: CScriptStream holds char* m_pBuffer at offset +0x08; the string object passed to pOut and constructed on the stack is 12 bytes (allocating sub esp, 0xc immediately below the 12-byte MSVC /EHsc SEH frame). ABI & codegen rationale: __thiscall member function with two stack parameters (ret 0x8). Using a single-exit int bResult = 0 flag produces the hoisted xor eax, eax before cmp bl, 0x73 and a single shared epilogue with push/pop edi scoped inside the taken branch. Accumulating uint32_t nLen via Horner shift-add with & 0xff masks on bytes +2..+4 reproduces the exact movsx/xor+mov+and 0xff sequence under MSVC .NET 2003 /O2 /EHsc. Edge cases: If the byte at *pOffset is not 's', neither *pOffset nor *pOut is modified and the function returns 0; no explicit bounds check against buffer end is performed inside this helper, so callers must validate stream bounds or rely on well-formed script resources.
 */

#include "je_common.h"

class ExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    ExoString(const char* pData, int nLength);
    ~ExoString();
    ExoString& operator=(const ExoString& rhs);
};

class CScriptStream {
public:
    uint32_t m_pad0;
    uint32_t m_pad4;
    char* m_pBuffer;

    int sub_00697cb0(uint32_t* pOffset, ExoString* pOut);
};

int CScriptStream::sub_00697cb0(uint32_t* pOffset, ExoString* pOut) {
    int bResult = 0;
    if (m_pBuffer[*pOffset] == 's') {
        uint32_t nLen = m_pBuffer[*pOffset + 1];
        nLen = (nLen << 8) + (m_pBuffer[*pOffset + 2] & 0xff);
        nLen = (nLen << 8) + (m_pBuffer[*pOffset + 3] & 0xff);
        nLen = (nLen << 8) + (m_pBuffer[*pOffset + 4] & 0xff);
        *pOffset += 5;
        *pOut = ExoString(m_pBuffer + *pOffset, nLen);
        *pOffset += nLen;
        bResult = 1;
    }
    return bResult;
}

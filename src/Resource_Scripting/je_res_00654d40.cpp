// Function: je_res_00654d40
// Address:  0x00654d40 (223 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:54:02.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00654d40
/*
 * Notes:
 * Constructs a 16-byte normalized Aurora resource reference (`CResRef::CResRef(const unsigned char* pBuffer, unsigned char nLength)`) from a length-delimited byte buffer, warning on truncation, zero-padding the tail, and uppercasing ASCII letters.
 * 
 * Subsystem & Signature:
 * - Part of the BioWare Aurora resource manager (`Resource_Scripting.cpp` / `.\exoresman.cpp`, line `630` / `0x276`), called by `0x00651db0`.
 * - `__thiscall` constructor (`ret 0x8`, returning `this` in `eax`) operating on `unsigned char m_resRef[16]` at offset `+0x0`.
 * - Reports truncation warnings through `g_pExoBase->m_pDebug->WriteToErrorFile` (`0x005a3290`, `g_pExoBase` at `0x0076c588`, `m_pDebug` at `+0x8`) with message `"String passed into CResRef is being truncated"`.
 * 
 * Algorithm & Edge Cases:
 * 1. If `pBuffer == NULL`, clears all 16 bytes of `m_resRef` to zero (`memset(m_resRef, 0, 16)`) and returns `this`.
 * 2. If `nLength > 16`, logs the truncation warning, then computes `nPad = 16 - min(nLength, 16)`, zero-fills `m_resRef + (16 - nPad)` for `nPad` bytes, and copies `16 - nPad` bytes from `pBuffer` into `m_resRef`.
 * 3. Iterates `i = 0..15`: on the first embedded NUL byte (`0`), zero-fills the remaining bytes `&m_resRef[i + 1]` for `15 - i` bytes and returns early; otherwise converts lowercase ASCII bytes (`0x61..0x7a`) to uppercase by subtracting `0x20`.
 * 
 * Compiler Codegen Notes:
 * - Structuring the null check as `if (pBuffer) { ... } else { memset(m_resRef, 0, 16); }` places the 4-dword zero-fill at the end of the function and aligns every instruction and register (90/90 exact).
 * - Using `unsigned char` for `m_resRef` produces unsigned `jbe 0x60` / `jae 0x7b` bounds checks.
 */

#include <string.h>

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoResRef {
    unsigned char m_resRef[16];

    CExoResRef(const unsigned char* pBuffer, unsigned char nLength);
};

CExoResRef::CExoResRef(const unsigned char* pBuffer, unsigned char nLength) {
    if (pBuffer) {
        if (nLength > 16) {
            g_pExoBase->m_pDebug->WriteToErrorFile(
                630,
                ".\\exoresman.cpp",
                "String passed into CResRef is being truncated"
            );
        }

        unsigned char nPad = 16 - ((nLength < 16) ? nLength : 16);
        memset(m_resRef + 16 - nPad, 0, nPad);
        memcpy(m_resRef, pBuffer, 16 - nPad);

        for (unsigned int i = 0; i < 16; ++i) {
            unsigned char c = m_resRef[i];
            if (c == 0) {
                memset(&m_resRef[i + 1], 0, 15 - i);
                return;
            }
            if (c > 0x60 && c < 0x7b) {
                m_resRef[i] = c - 0x20;
            }
        }
    } else {
        memset(m_resRef, 0, 16);
    }
}

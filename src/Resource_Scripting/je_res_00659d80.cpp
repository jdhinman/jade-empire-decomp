// Function: je_res_00659d80
// Address:  0x00659d80 (1015 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:30:49.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00659d80
/*
 * Notes:
 * Subsystem: BioWare Jade Empire Localization / Talk Table String Token Expansion (`CTlkTable::ParseStrInternal(CExoString&)`). Function je_res_00659d80 (VA 0x00659D80, 1,015 bytes) parses a localized dialog/UI string in-place, expanding angle-bracket tokens (`<CUSTOMnnn>` custom tokens and built-in named tokens such as `<FirstName>` or `<LADYLORD>`) and unescaping doubled `<<` literals.
 * 
 * ABI & Register Mapping: `__thiscall` with 1 stack argument (`CExoString& sText`; callee cleans 4 bytes via `ret 0x4`, void return). Establishes an MSVC `/EHsc` SEH unwind frame (`fs:0x0`, `sub esp, 0x6c`) guarding local `CExoString sOut` and `CExoString sTokenVal` plus temporary `CExoString` slices/concatenations across `operator+` and `operator=`. `this` enters in ECX and is stored at `[esp+0x10]`; `pStr` (`sText.CStr()`) and cursor `nPos` are tracked across the outer character scan; binary-search bounds `nLow`/`nHigh`/`nMid` use EDI/EDX/ECX, and `esi` holds `nMid * 40` (`sizeof(CTlkToken) = 0x28`).
 * 
 * Struct Layouts & Callees: `CTlkTable` has virtual slot 0 (`+0x00`) `GetTokenValue(const CTlkTableToken&, CExoString&)` (`ResolveToken`), sorted built-in token array `CTlkToken* m_pTokens` at `+0x10` (`unsigned int m_nNumTokens` at `+0x14`, 40-byte entries with `uint32_t m_nHash` at `+0x00` and 12-byte `CExoString m_sName` at `+0x04`), sorted custom token array `CTlkCustomToken* m_pCustomTokens` at `+0x18` (`unsigned int m_nNumCustomTokens` at `+0x1C`, 16-byte entries with `uint32_t m_nTokenId` at `+0x00` and `CExoString m_sValue` at `+0x04`), and `int m_bStripTokens` at `+0x20`. Callees: `CExoString` ctors/dtor/`operator+`/`operator=`/`CStr`/`GetLength` (`je_crt_00653480`, `006534b0`, `006535d0`, `00653700`, `006537b0`, `00653c70`, `00653f10`, `je_render_005a1a50`, `je_game_006540a0`), `je_crt_0065dac0` (`ComputeTokenHash`), and `je_crt_006b2c80` (`strncmp`). Callers include `je_game_0044ea60`, `je_crt_0055c2a0`, `0055c660`, `00560540`, `je_ai_00561750`, and `00563c30`.
 * 
 * Algorithm & Edge Cases: Resets `m_bStripTokens = 0`. Scans `pStr` for `<`: `<<` appends the preceding span including one `<`; otherwise appends preceding text, initializes `sTokenVal = "<UNRECOGNIZED TOKEN>"`, and scans for the closing `>`. If length >= 7 and starts with `"CUSTOM"`, parses trailing decimal digits right-to-left (rejecting any non-digit via `0xFFFFFFFF`) and binary-searches `m_pCustomTokens`. Otherwise hashes the token name via `ComputeTokenHash`, binary-searches `m_pTokens` by hash, verifies exact length + `strncmp`, and invokes virtual `GetTokenValue` (`vtable[0]`). Appends `sTokenVal` and advances `nCopyStart = nPos + 1`. If any token or escape was processed (`nCopyStart > 0`), appends any trailing text and assigns `sText = sOut` (leaving token-free strings untouched without allocation).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Declaring `unsigned int nLow, nHigh, nMid;` once before the custom-vs-standard token `if/else` (so both binary searches share the same local symbols, matching BioWare's original scope) resolves `c2.dll`'s commutative ADD `SymCmp` ordering at L213 (`lea ecx, [ecx+esi*1+0x4]` for `m_pTokens[nMid].m_sName.CStr()`), achieving a 100% 290/290 instruction match (1,015 bytes, stack_delta=0).
 */

extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned int nSize);
extern "C" int __cdecl strncmp(const char* pA, const char* pB, unsigned int nCount);
extern "C" unsigned int __cdecl ComputeTokenHash(const char* pStr, unsigned int nLen);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(const char* pStr, int nLen);
    ~CExoString();
    CExoString& operator=(const CExoString& other);
    CExoString& operator=(const char* pStr);
    CExoString operator+(const CExoString& other) const;
    const char* CStr() const;
    int GetLength() const;
};

struct CTlkToken {
    unsigned int m_nHash;
    CExoString m_sName;
    int m_nPad10[6];
};

struct CTlkCustomToken {
    unsigned int m_nTokenId;
    CExoString m_sValue;
};

class CTlkTable {
public:
    virtual void ResolveToken(CTlkToken* pToken, CExoString* pOut);

    int m_nPad04[3];
    CTlkToken* m_pTokens;
    unsigned int m_nNumTokens;
    CTlkCustomToken* m_pCustomTokens;
    unsigned int m_nNumCustomTokens;
    int m_bStripTokens;

    void ParseStr(CExoString& sText);
};

void CTlkTable::ParseStr(CExoString& sText) {
    CExoString sOut;
    CExoString sTokenVal;

    int nCopyStart = 0;
    m_bStripTokens = 0;
    const char* pStr = sText.CStr();
    int nPos = 0;

    while (pStr[nPos] != '\0') {
        if (pStr[nPos] == '<') {
            if (pStr[nPos + 1] == '<') {
                nPos++;
                if (!m_bStripTokens) {
                    sOut = sOut + CExoString(pStr + nCopyStart, nPos - nCopyStart);
                }
                nCopyStart = nPos + 1;
            } else {
                if (!m_bStripTokens) {
                    sOut = sOut + CExoString(pStr + nCopyStart, nPos - nCopyStart);
                }
                sTokenVal = "<UNRECOGNIZED TOKEN>";

                int nTokenStart = nPos + 1;
                while (pStr[++nPos] != '\0') {
                    if (pStr[nPos] == '>') {
                        if (nTokenStart < nPos) {
                            unsigned int nTokenLen = nPos - nTokenStart;
                            unsigned int nLow, nHigh, nMid;
                            if (nTokenLen >= 7 && memcmp(pStr + nTokenStart, "CUSTOM", 6) == 0) {
                                unsigned int nTokenId = 0;
                                int nMult = 1;
                                for (int j = nPos - 1; j >= nTokenStart + 6; --j) {
                                    char ch = pStr[j];
                                    if (ch < '0' || ch > '9') {
                                        nTokenId = 0xffffffff;
                                        break;
                                    }
                                    nTokenId += (ch - '0') * nMult;
                                    nMult *= 10;
                                }
                                if (nTokenId != 0xffffffff) {
                                    nLow = 0;
                                    nHigh = m_nNumCustomTokens;
                                    while (nHigh > nLow) {
                                        nMid = (nLow + nHigh) >> 1;
                                        if (m_pCustomTokens[nMid].m_nTokenId > nTokenId) {
                                            nHigh = nMid;
                                        } else if (m_pCustomTokens[nMid].m_nTokenId < nTokenId) {
                                            nLow = nMid + 1;
                                        } else {
                                            sTokenVal = m_pCustomTokens[nMid].m_sValue;
                                            break;
                                        }
                                    }
                                }
                            } else {
                                unsigned int nHash = ComputeTokenHash(pStr + nTokenStart, nTokenLen);
                                nLow = 0;
                                nHigh = m_nNumTokens;
                                while (nHigh > nLow) {
                                    nMid = (nLow + nHigh) >> 1;
                                    if (m_pTokens[nMid].m_nHash > nHash) {
                                        nHigh = nMid;
                                    } else if (m_pTokens[nMid].m_nHash < nHash) {
                                        nLow = nMid + 1;
                                    } else {
                                        if (m_pTokens[nMid].m_sName.GetLength() == (int)nTokenLen &&
                                            strncmp(m_pTokens[nMid].m_sName.CStr(), pStr + nTokenStart, nTokenLen) == 0) {
                                            ResolveToken(&m_pTokens[nMid], &sTokenVal);
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }

                nCopyStart = nPos + 1;
                sOut = sOut + sTokenVal;
            }
        }
        nPos++;
    }

    if (nCopyStart > 0) {
        if (nCopyStart < nPos && !m_bStripTokens) {
            sOut = sOut + CExoString(pStr + nCopyStart);
        }
        sText = sOut;
    }
}

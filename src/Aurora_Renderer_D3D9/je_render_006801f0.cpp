// Function: je_render_006801f0
// Address:  0x006801f0 (1360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:09:06.081Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006801f0
/*
 * Notes:
 * CExoRandNameGen::GenerateName (Aurora_Renderer_D3D9.cpp) generates a procedural character name using a 3rd-order (trigram) Markov chain loaded from BioWare's random-name frequency tables, capitalizes the initial letter, and filters banned names against the "NameFilter" 2DA table with recursive regeneration on collision.
 * 
 * Parameters & Key Struct Fields:
 * - `this` (ECX, `CExoRandNameGen*`): `m_pTable` (+0x08, `CMarkovTable*`).
 * - Hidden return pointer (`CExoString`, `[esp+0xa0]`, `ret 0x4`): constructed via copy constructor on normal return or delegated to recursive `GenerateName()` call on filter match.
 * - `CMarkovTable`: `m_pTrigramStart` (+0x28, `float***`), `m_pTrigramMid` (+0x2c, `float***`), `m_pTrigramEnd` (+0x30, `float***`), `m_pBigramStart` (+0x34, `float**`), `m_pUnigramStart` (+0x40, `float*`), `m_pHeader` (+0x4c, `m_nAlphabetSize` `unsigned char` at +0x08).
 * - `CExoBase` (`g_pExoBase`): `m_nRandSeed` (+0x24), updated inline via LCG `seed = seed * 0x15a4e35 + 1; return (seed >> 16) & 0x7fff`.
 * - `C2DA` (0x84 bytes): `m_Table` (+0x1c, virtual `GetNumRows()` at +0x08), `Load2DArray()`, `Unload2DArray()`, `GetCExoStringEntry(int, const CExoString&, CExoString*)`.
 * 
 * Algorithm & Side Effects:
 * 1. Reads alphabet size (`m_nAlphabetSize`, where indices 0..25 map to `'a'..'z'`, 26 to `'\''`, and 27 to `'-'`).
 * 2. Samples a 3-letter prefix `(nC1, nC2, nC3)` from `m_pUnigramStart`, `m_pBigramStart`, and `m_pTrigramStart` cumulative probability distributions (`Rand() / 32767.0f`), retrying until all three indices fall within `nAlphaSize`, and writes them to `szBuf[0..2]` with `nLen = 3`.
 * 3. Iteratively advances the sliding bigram `(nC1, nC2)` and rolls `fRand = Rand() / 32767.0f`. When `Rand() % 12 <= nLen`, scans `m_pTrigramEnd[nC1][nC2]` to terminate (`bDone = 1`); otherwise scans `m_pTrigramMid[nC1][nC2]`.
 * 4. If a valid next character `nC3 < nAlphaSize` is found, appends `IndexToChar(nC3)` to `szBuf[nLen++]`; otherwise backtracks by one character if `nLen > 3` (recovering `nC2`/`nC1` from `szBuf[nLen - 2]` and `szBuf[nLen - 3]`), or sets `bRestart = 1` to restart from scratch.
 * 5. Null-terminates `szBuf`, uppercases `szBuf[0]` via `toupper`, assigns to `sResult`, and loads `"NameFilter"` via a heap-allocated `C2DA("NameFilter", 0)`. Scans every row's `"Name"` column with `CompareNoCase(sResult)`; if any row matches, unloads/deletes the `C2DA` and recursively returns `GenerateName()`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /GS /EHsc` emits a `0x80`-byte SEH + `/GS` stack frame (`szBuf[64]` adjacent to `_$ArrayPad`, return-object flag at `[esp+0x24]`), inline LCG `Rand()`, non-unrolled rotated `do-while` CDF scans with indexed `[reg+idx*4]` addressing, and `int`-promoted `IndexToChar` ternary expressions, matching all 401 instructions exactly.
 */

#include <ctype.h>
#include <new>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    CExoString(const CExoString& other);
    ~CExoString();

    CExoString& operator=(const char* pStr);
    int CompareNoCase(const CExoString& other) const;
};

class CResRef {
public:
    int m_nData[4];

    CResRef(const char* pStr);
};

class C2DATable {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual int GetNumRows(); // +0x08
};

class C2DA {
public:
    int m_nPad04[6];
    C2DATable m_Table; // +0x1c
    int m_nPad20[25];  // total 0x84 bytes

    C2DA(CResRef resRef, int bFlag);
    virtual ~C2DA();
    int Load2DArray();
    void Unload2DArray();
    int GetCExoStringEntry(int nRow, const CExoString& sCol, CExoString* pOut);
};

class CExoBase {
public:
    int m_nPad00[9];
    unsigned int m_nRandSeed; // +0x24

    int Rand() {
        unsigned int nSeed = m_nRandSeed * 0x15a4e35 + 1;
        m_nRandSeed = nSeed;
        return (int)((nSeed >> 16) & 0x7fff);
    }
};

extern CExoBase* g_pExoBase;

struct CMarkovHeader {
    int m_nPad00[2];
    unsigned char m_nAlphabetSize; // +0x08
};

struct CMarkovTable {
    int m_nPad00[10];
    float*** m_pTrigramStart;  // +0x28
    float*** m_pTrigramMid;    // +0x2c
    float*** m_pTrigramEnd;    // +0x30
    float** m_pBigramStart;    // +0x34
    int m_nPad38[2];
    float* m_pUnigramStart;    // +0x40
    int m_nPad44[2];
    CMarkovHeader* m_pHeader;  // +0x4c
};

class CExoRandNameGen {
public:
    int m_nPad00[2];
    CMarkovTable* m_pTable; // +0x08

    static int IndexToChar(int nIdx) {
        if (nIdx == 0x1a) {
            return '\'';
        }
        if (nIdx == 0x1b) {
            return '-';
        }
        return nIdx + 'a';
    }

    static int CharToIndex(char ch) {
        if (ch == '\'') {
            return 0x1a;
        }
        if (ch == '-') {
            return 0x1b;
        }
        return ch - 'a';
    }

    CExoString GenerateName();
};

CExoString CExoRandNameGen::GenerateName() {
    CExoString sResult;
    int bRestart = 1;
    CMarkovTable* pTbl = m_pTable;
    int nAlphaSize = pTbl->m_pHeader->m_nAlphabetSize;
    int nC1 = 0;
    int nC3 = 0;
    int nLen = 0;
    int bDone = 0;
    int nC2 = 0;
    float fRand;
    char szBuf[64];

    do {
        if (bRestart) {
            do {
                fRand = (float)g_pExoBase->Rand() / 32767.0f;
                nC1 = 0;
                if (nAlphaSize > 0) {
                    float* pUni = m_pTable->m_pUnigramStart;
                    do {
                        if (fRand < pUni[nC1]) break;
                        ++nC1;
                    } while (nC1 < nAlphaSize);
                }

                fRand = (float)g_pExoBase->Rand() / 32767.0f;
                nC2 = 0;
                if (nAlphaSize > 0) {
                    float** pBiArr = m_pTable->m_pBigramStart;
                    float* pBi = pBiArr[nC1];
                    do {
                        if (fRand < pBi[nC2]) break;
                        ++nC2;
                    } while (nC2 < nAlphaSize);
                }

                if (nC2 < nAlphaSize) {
                    fRand = (float)g_pExoBase->Rand() / 32767.0f;
                    nC3 = 0;
                    {
                        float*** pTriArr = m_pTable->m_pTrigramStart;
                        float* pTri = pTriArr[nC1][nC2];
                        do {
                            if (fRand < pTri[nC3]) break;
                            ++nC3;
                        } while (nC3 < nAlphaSize);
                    }
                }
            } while (nC1 >= nAlphaSize || nC2 >= nAlphaSize || nC3 >= nAlphaSize);

            szBuf[0] = (char)IndexToChar(nC1);
            szBuf[1] = (char)IndexToChar(nC2);
            szBuf[2] = (char)IndexToChar(nC3);
            nLen = 3;
            bRestart = 0;
        }

        if (nC3 < nAlphaSize) {
            nC1 = nC2;
            nC2 = nC3;
        }

        fRand = (float)g_pExoBase->Rand() / 32767.0f;
        if (g_pExoBase->Rand() % 12 <= nLen) {
            nC3 = 0;
            if (nAlphaSize > 0) {
                float*** pEndArr = m_pTable->m_pTrigramEnd;
                float* pEnd = pEndArr[nC1][nC2];
                do {
                    if (fRand < pEnd[nC3]) {
                        bDone = 1;
                        break;
                    }
                    ++nC3;
                } while (nC3 < nAlphaSize);
            }
        }

        if (!bDone) {
            nC3 = 0;
            if (nAlphaSize > 0) {
                float*** pMidArr = m_pTable->m_pTrigramMid;
                float* pMid = pMidArr[nC1][nC2];
                do {
                    if (fRand < pMid[nC3]) break;
                    ++nC3;
                } while (nC3 < nAlphaSize);
            }
        }

        if (nC3 < nAlphaSize) {
            szBuf[nLen++] = (char)IndexToChar(nC3);
        } else {
            if (nLen > 3) {
                nC2 = CharToIndex(szBuf[nLen - 2]);
                nC1 = CharToIndex(szBuf[nLen - 3]);
                --nLen;
            } else {
                bRestart = 1;
            }
        }
    } while (!bDone);

    szBuf[nLen] = '\0';
    szBuf[0] = (char)toupper(szBuf[0]);
    sResult = szBuf;

    CExoString sFilter;
    C2DA* pFilter = new C2DA("NameFilter", 0);
    if (!pFilter) {
        return sResult;
    }

    if (!pFilter->Load2DArray()) {
        delete pFilter;
        return sResult;
    }

    int bValid = 1;
    for (int i = 0; i < pFilter->m_Table.GetNumRows(); ++i) {
        if (pFilter->GetCExoStringEntry(i, "Name", &sFilter)) {
            if (sFilter.CompareNoCase(sResult)) {
                bValid = 0;
                break;
            }
        }
    }

    pFilter->Unload2DArray();
    delete pFilter;

    if (!bValid) {
        return GenerateName();
    }

    return sResult;
}

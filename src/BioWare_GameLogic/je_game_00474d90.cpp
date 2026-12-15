// Function: je_game_00474d90
// Address:  0x00474d90 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:37:11.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474d90
/*
 * Notes:
 * CLineTokenizer::TrimLine (0x00474d90, 111 bytes, BioWare_GameLogic.cpp) is a leaf __thiscall text-parsing helper (3 stack args: char* pText, const char* pEnd, int* pnLen; ret 0xc) that extracts the next non-empty line in place from a bounded buffer.
 * 
 * Parameters & side effects:
 * - pText: mutable start pointer within the text buffer.
 * - pEnd: exclusive upper bound pointer.
 * - pnLen: out-parameter receiving the extracted line length (only written on non-null return).
 * - Mutates the buffer in place by writing '\0' at pCur + n when pCur + n < pEnd.
 * 
 * Algorithm:
 * Phase 1 skips leading tabs ('\t'), spaces (' '), newlines ('\n'), carriage returns ('\r'), and NUL bytes ('\0') while pCur < pEnd. If pCur reaches pEnd, returns NULL. Phase 2 scans forward from pCur until '\r', '\n', '\0', or pEnd, counting length n. Null-terminates at pCur + n if within bounds, stores *pnLen = n, and returns pCur.
 * 
 * Compiler codegen:
 * Under MSVC 7.1 (/O2 /G7), declaring local char* pCur = pText AFTER int n = 0 gives pCur (eax) a higher symbol ID than n (edi), which flips MSVC's commutative ADD / SIB operand order from lea ecx,[edi+eax*1] to the target's exact lea ecx,[eax+edi*1].
 */

#include "je_common.h"

struct CLineTokenizer {
    char* TrimLine(char* pText, const char* pEnd, int* pnLen);
};

char* CLineTokenizer::TrimLine(char* pText, const char* pEnd, int* pnLen) {
    int n = 0;
    char* pCur = pText;
    while (pCur < pEnd) {
        char c = *pCur;
        if (c == '\t' || c == ' ' || c == '\n' || c == '\r' || c == '\0') {
            pCur++;
            continue;
        }
        break;
    }
    if (pCur < pEnd) {
        const char* p = pCur;
        while (p < pEnd) {
            char c = *p;
            if (c == '\r' || c == '\n' || c == '\0') {
                break;
            }
            p++;
            n++;
        }
        char* q = pCur + n;
        if (q < pEnd) {
            *q = '\0';
        }
        *pnLen = n;
        return pCur;
    }
    return 0;
}

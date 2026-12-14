// Function: je_res_00658950
// Address:  0x00658950 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:54.854Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00658950
/*
 * Notes:
 * Subsystem: Aurora Engine 2DA Text Table Parser (`C2DA::SkipNewLinesAndBlankLines`).
 * 
 * Role:
 * Advances a 2DA text-buffer read pointer and decrements the remaining byte count past any leading newline sequences (`\n`, `\r`) and blank lines consisting exclusively of spaces (`' '`) and tabs (`'\t'`). Preserves leading horizontal whitespace on a non-blank data line unless the whitespace reaches end-of-buffer, returning `1` if at least one byte was consumed or `0` otherwise.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, unused in body).
 * - `char** ppData` (`[esp+0x4]`): in/out pointer to current position in the 2DA text buffer; incremented by `nSkipped` on exit.
 * - `unsigned long* pnSize` (`[esp+0x8]` saved in `EDI`): in/out remaining byte count; decremented by `nSkipped` on exit.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pCur = *ppData`, `nSkipped = 0` (`esi`), and `nPos = 0` (`ecx`).
 * 2. While `nSkipped < *pnSize` and `*pCur` is `\n`, `\r`, `' '`, or `\t`:
 *    - Commits `nSkipped = nPos` (consuming any spaces/tabs from the previous blank line).
 *    - Consumes all contiguous `\n` / `\r` bytes into `nSkipped` and `pCur`.
 *    - Sets `nPos = nSkipped` and consumes contiguous `' '` / `\t` bytes into `nPos` and `pCur`.
 *    - If `nPos == *pnSize` (end of buffer), commits `nSkipped = nPos` and breaks.
 * 3. Updates `*ppData += nSkipped` and `*pnSize -= nSkipped`, returning `nSkipped > 0`.
 * 
 * Edge Cases & Codegen:
 * - Safely returns `0` without dereferencing `*ppData` when `*pnSize == 0`.
 * - Using `*ppData += nSkipped` and referencing `*pnSize` directly lets MSVC 7.1 hoist `*pnSize` into `ebx` for outer checks, keep `pCur` in `eax` and `nPos` in `ecx`, emit `add ebp, esi`, and compile `nSkipped > 0` branchlessly to `xor edx, edx; cmp edx, esi; sbb eax, eax; neg eax`.
 */

class C2DA {
public:
    int SkipNewLinesAndBlankLines(char** ppData, unsigned long* pnSize);
};

int C2DA::SkipNewLinesAndBlankLines(char** ppData, unsigned long* pnSize) {
    char* pCur = *ppData;
    unsigned long nSkipped = 0;
    unsigned long nPos = 0;

    while (nSkipped < *pnSize && (*pCur == '\n' || *pCur == '\r' || *pCur == ' ' || *pCur == '\t')) {
        nSkipped = nPos;
        while (nSkipped < *pnSize && (*pCur == '\n' || *pCur == '\r')) {
            nSkipped++;
            pCur++;
        }
        nPos = nSkipped;
        while (nPos < *pnSize && (*pCur == ' ' || *pCur == '\t')) {
            nPos++;
            pCur++;
        }
        if (nPos == *pnSize) {
            nSkipped = nPos;
            break;
        }
    }

    *ppData += nSkipped;
    *pnSize -= nSkipped;
    return nSkipped > 0;
}

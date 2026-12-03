// Function: je_game_00474e00
// Address:  0x00474e00 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:15.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474e00
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall token-parsing helper (VA 0x00474e00, 91 bytes, 40 instructions, called by je_game_00474e60). Takes three stack arguments (pBuf at [esp+0x4], pEnd at [esp+0x8], pLen at [esp+0xc] on entry, callee-cleaned via ret 0xc); `this` in ECX is unused and ECX is immediately overwritten with pLen. Scans [pBuf, pEnd) until reaching '\t' (0x09), ' ' (0x20), '\n' (0x0a), '\r' (0x0d), or '\0' (0x00), storing the scanned token length in *pLen (uint32_t*). If a delimiter was encountered before pEnd (pBuf + *pLen < pEnd), it calls __cdecl je_crt_006b2c72(pBuf) and returns its low 8 bits (int8_t). ABI/codegen rationale: MSVC 2003 /O2 reloads *pLen via [ecx] each iteration due to char* aliasing, rotates the while loop with cmp esi, edi / mov [ecx], 0 / jae, and emits `or al, 0xff` for `return -1` on the int8_t return path. Edge cases: when pBuf >= pEnd or no delimiter appears before pEnd, *pLen is 0 or pEnd - pBuf respectively and -1 is returned without calling je_crt_006b2c72; valid parsed values congruent to -1 mod 256 alias the error sentinel.
 */

#include "je_common.h"

extern "C" int32_t __cdecl ParseInt(const char *str);

struct TokenParser {
    int8_t sub_00474e00(const char *pBuf, const char *pEnd, uint32_t *pLen);
};

int8_t TokenParser::sub_00474e00(const char *pBuf, const char *pEnd, uint32_t *pLen) {
    *pLen = 0;
    while (pBuf + *pLen < pEnd) {
        char c = pBuf[*pLen];
        if (c == '\t' || c == ' ' || c == '\n' || c == '\r' || c == '\0') {
            break;
        }
        (*pLen)++;
    }
    if (pBuf + *pLen < pEnd) {
        return (int8_t)ParseInt(pBuf);
    }
    return -1;
}

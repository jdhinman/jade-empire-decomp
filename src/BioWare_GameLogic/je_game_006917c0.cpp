// Function: je_game_006917c0
// Address:  0x006917c0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:16:24.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006917c0
/*
 * Notes:
 * ReadBufferLine (sub_006917c0, VA 0x006917c0, 103 bytes, BioWare_GameLogic.cpp) is a leaf text-buffer line reader helper used by Jade Empire's sound-script / configuration text parser (called from sub_006924b0, adjacent to the line tokenizer sub_00691830). It extracts one CR/LF-terminated line from a memory buffer starting at *pOffset into szOutLine, NUL-terminates szOutLine, and advances *pOffset past the line ending. Calling convention: __cdecl free function (0 callee-popped args, plain ret) with four 32-bit stack arguments: int* pOffset ([esp+0x04], held in EAX), int nLength ([esp+0x08], loaded into EBX after the initial LF check), const char* pBuffer ([esp+0x0c], held in EDI), and char* szOutLine ([esp+0x10], held in ESI), returning bool in AL (1 if a newline delimiter was consumed before EOF, 0 if *pOffset reached or exceeded nLength mid-line). No struct fields or callees are accessed; all memory reads/writes operate directly on *pOffset, pBuffer[*pOffset], and szOutLine[nOut] (nOut held in EDX). Edge cases & invariants: Assumes *pOffset < nLength on entry because pBuffer[*pOffset] is fetched before any bounds check. After breaking on '\n' (0x0a) or '\r' (0x0d), it writes '\0', increments *pOffset by 1, and peeks the next byte—if that byte is '\r' or '\n' (handling CRLF or LFCR pairs), it increments *pOffset a second time without re-checking nLength. Reaching *pOffset >= nLength during copy still NUL-terminates szOutLine[nOut] before returning false. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Writing szOutLine[nOut++] = ch followed by if (++(*pOffset) >= nLength) inside while ((ch = pBuffer[*pOffset]) != '\n' && ch != '\r') keeps the in-place memory increment (add DWORD PTR [eax],1) and direct memory comparison (cmp DWORD PTR [eax],ebx; jge) intact without CSE-hoisting mov ecx,DWORD PTR [eax] above the branch, yielding a 100% (44/44, stack_delta=0) match.
 */

bool ReadBufferLine(int* pOffset, int nLength, const char* pBuffer, char* szOutLine) {
    int nOut = 0;
    char ch;
    while ((ch = pBuffer[*pOffset]) != '\n' && ch != '\r') {
        szOutLine[nOut++] = ch;
        if (++(*pOffset) >= nLength) {
            szOutLine[nOut] = 0;
            return false;
        }
    }
    szOutLine[nOut] = 0;
    ++(*pOffset);
    ch = pBuffer[*pOffset];
    if (ch == '\r' || ch == '\n') {
        ++(*pOffset);
    }
    return true;
}

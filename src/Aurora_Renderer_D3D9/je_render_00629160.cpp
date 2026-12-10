// Function: je_render_00629160
// Address:  0x00629160 (398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:22:49.612Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629160
/*
 * Notes:
 * CAurModelLoader::LoadModelFromStreams (Aurora_Renderer_D3D9.cpp, 0x00629160, 398 bytes) opens an Aurora model stream, distinguishes binary `.mdl` files from legacy ASCII `.mdl` definitions via the first header byte, and either dispatches to the binary loader or runs the ASCII line-scanning pass over an optional supermodel and the primary model stream.
 * 
 * Parameters & Key Globals:
 * - Implicit `this` (`CAurModelLoader*`) exposes `LoadBinaryModel(void* pModelStream, void* pExtraStream, int, int)` (`0x00628d30`).
 * - `pModelName` (arg 1): primary model resource name opened via `OpenModelStream` (`0x00613d10`, which pushes onto the global stream stack at `0x0079e864`/`0x0079e868`).
 * - `pBinaryExtraName` (arg 2): auxiliary binary stream (`.mdx` geometry buffer) opened only when the primary stream is binary.
 * - `pSuperModelName` (arg 3): optional ASCII supermodel stream parsed before the primary ASCII stream.
 * - Globals: `g_pAurModelParser` (`0x0079bb88`, `BeginAsciiParse` at `0x005d8880` and `EndAsciiParse` at `0x005d8a00`) and `g_pParsedModelResult` (`0x0076edb8`).
 * 
 * Algorithm & Side Effects:
 * 1. Opens `pModelName` and reads a 4-byte header via `PeekStreamHeader(4, pStream)` (`0x00613900`). Returns `NULL` if either fails.
 * 2. If `*pHeader == 0` (binary Aurora `.mdl` header starts with a null dword), rewinds the header (`0x00613960`), opens `pBinaryExtraName`, and delegates to `LoadBinaryModel(pStream, pExtraStream, 0, 0)`.
 * 3. Otherwise invokes `g_pAurModelParser->BeginAsciiParse()`. If `pSuperModelName` is non-null, opens it, drains all lines from the active stream stack via `ReadNextAsciiLine()` (`0x00613b50`), trims leading spaces/tabs, skips empty and `#` comment lines, strips trailing `\n`/`\r`/`\t`/` `, and closes it (`0x00613e20`).
 * 4. Rewinds `pStream`, performs the identical ASCII line-trimming loop, closes `pStream`, calls `g_pAurModelParser->EndAsciiParse()`, and returns `g_pParsedModelResult`.
 * 
 * Modding & Codegen Notes:
 * - Reveals how Jade Empire's Aurora loader detects binary vs ASCII models strictly by checking byte 0 == 0, while the ASCII path retains the whitespace/comment stripping scaffold around `ReadNextAsciiLine`.
 * - Compiled under MSVC 7.1 `/O2 /G7`: both inline loops emit `strlen` byte-scan idioms, `lea esp, [esp+0x0]` loop alignment, and shrink-wrapped `push ebx`/`pop ebx` exclusively around the optional `pSuperModelName` block.
 */

#include "je_common.h"

extern "C" {
void* __cdecl OpenModelStream(const char* pName);
char* __cdecl PeekStreamHeader(int nBytes, void* pStream);
void __cdecl RewindStreamHeader(void* pStream, char* pHeader);
char* __cdecl ReadNextAsciiLine();
void __cdecl CloseModelStream(void* pStream, int bFlags);
}

class CAurModelParser {
public:
    void BeginAsciiParse();
    void EndAsciiParse();
};

extern CAurModelParser* g_pAurModelParser;
extern void* g_pParsedModelResult;

class CAurModelLoader {
public:
    void* LoadBinaryModel(void* pModelStream, void* pExtraStream, int nArg2, int nArg3);
    void* LoadModelFromStreams(const char* pModelName, const char* pBinaryExtraName, const char* pSuperModelName);
};

void* CAurModelLoader::LoadModelFromStreams(const char* pModelName, const char* pBinaryExtraName, const char* pSuperModelName) {
    void* pStream = OpenModelStream(pModelName);
    if (!pStream) {
        return 0;
    }
    char* pHeader = PeekStreamHeader(4, pStream);
    if (!pHeader) {
        return 0;
    }
    if (*pHeader == 0) {
        RewindStreamHeader(pStream, pHeader);
        void* pExtraStream = OpenModelStream(pBinaryExtraName);
        return LoadBinaryModel(pStream, pExtraStream, 0, 0);
    }
    g_pAurModelParser->BeginAsciiParse();
    if (pSuperModelName != 0) {
        void* pSuperStream = OpenModelStream(pSuperModelName);
        char* pLine;
        while ((pLine = ReadNextAsciiLine()) != 0) {
            while (*pLine == ' ' || *pLine == '\t') {
                ++pLine;
            }
            if (*pLine != '\0' && *pLine != '#') {
                char* pEnd = pLine + strlen(pLine) - 1;
                while (pEnd >= pLine) {
                    if (*pEnd != '\n' && *pEnd != '\r' && *pEnd != '\t' && *pEnd != ' ') {
                        break;
                    }
                    *pEnd = '\0';
                    --pEnd;
                }
            }
        }
        CloseModelStream(pSuperStream, 0);
    }
    RewindStreamHeader(pStream, pHeader);
    char* pLine;
    while ((pLine = ReadNextAsciiLine()) != 0) {
        while (*pLine == ' ' || *pLine == '\t') {
            ++pLine;
        }
        if (*pLine != '\0' && *pLine != '#') {
            char* pEnd = pLine + strlen(pLine) - 1;
            while (pEnd >= pLine) {
                if (*pEnd != '\n' && *pEnd != '\r' && *pEnd != '\t' && *pEnd != ' ') {
                    break;
                }
                *pEnd = '\0';
                --pEnd;
            }
        }
    }
    CloseModelStream(pStream, 0);
    g_pAurModelParser->EndAsciiParse();
    return g_pParsedModelResult;
}

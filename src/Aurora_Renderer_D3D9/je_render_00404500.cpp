// Function: je_render_00404500
// Address:  0x00404500 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:31:14.903Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404500
/*
 * Notes:
 * Function: CArtPlaceableMeshParser::ParseWalkmesh(CPlaceableWalkmesh* pMesh, const char* pBuffer, int nBufferSize)
 * Subsystem: Renderer / Placeable Walkmesh (PWK) Parser (artplaceablemeshparser.cpp)
 * 
 * Role: Parses the header of an ASCII PWK v1.0 placeable walkmesh buffer, validating the "PWK v1.0" version tag, binding m_pMesh, verifying the optional "States <N>" count against pMesh->m_nNumStates, and delegating state geometry parsing to ParseStates.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CArtPlaceableMeshParser:
 *   - +0x00: CPlaceableWalkmesh* m_pMesh (int m_nNumStates at +0x04).
 *   - ReadNextLine(const char*, const char*, int*) at 0x00474d90.
 *   - ParseStates(const char*, const char*) at 0x00404140.
 * - pMesh (CPlaceableWalkmesh*): Target walkmesh object to populate.
 * - pBuffer (const char*), nBufferSize (int): Source PWK text buffer and byte length.
 * 
 * Algorithm & Side Effects:
 * 1. Computes pEnd = pBuffer + nBufferSize and sets nResult = 1.
 * 2. Reads the first line via ReadNextLine(pBuffer, pEnd, &nLineLen). If NULL or _strnicmp(pLine, "PWK v1.0", 8) != 0, asserts artplaceablemeshparser.cpp line 0x41 ("The PWK version does not match the expected one or this is not a PWK file.") and sets nResult = 0.
 * 3. Otherwise binds m_pMesh = pMesh and reads the next line; if it begins with "States", compares atoi(pLine + 6) against m_pMesh->m_nNumStates, setting nResult = 0 on mismatch or nResult = ParseStates(pLine + nLineLen, pEnd) on match.
 * 4. Returns nResult.
 * 
 * Compiler Notes:
 * Using single-exit nResult assignment across all branches preserves ebp = 1 across the parser calls, allows MSVC 7.1 to overlap dead pBuffer with nLineLen at [esp+0x18], and produces the three tail epilogues (direct ParseStates return, xor eax,eax, and mov eax,ebp).
 */

extern "C" int __cdecl _strnicmp(const char* s1, const char* s2, unsigned int n);
extern "C" int __cdecl atoi(const char* s);

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CPlaceableWalkmesh {
    unsigned char m_pad00[0x4];
    int m_nNumStates;
};

class CArtPlaceableMeshParser {
public:
    CPlaceableWalkmesh* m_pMesh;

    const char* ReadNextLine(const char* pStart, const char* pEnd, int* pOutLength);
    int ParseStates(const char* pStart, const char* pEnd);
    int ParseWalkmesh(CPlaceableWalkmesh* pMesh, const char* pBuffer, int nBufferSize);
};

int CArtPlaceableMeshParser::ParseWalkmesh(CPlaceableWalkmesh* pMesh, const char* pBuffer, int nBufferSize) {
    const char* pEnd = pBuffer + nBufferSize;
    int nResult = 1;
    int nLineLen;

    const char* pLine = ReadNextLine(pBuffer, pEnd, &nLineLen);
    if (!pLine || _strnicmp(pLine, "PWK v1.0", 8) != 0) {
        g_pExoBase->m_pExoDebug->Assert(0x41, ".\\artplaceablemeshparser.cpp", "The PWK version does not match the expected one or this is not a PWK file.");
        nResult = 0;
    } else {
        m_pMesh = pMesh;
        pLine = ReadNextLine(pLine + nLineLen, pEnd, &nLineLen);
        if (pLine && _strnicmp(pLine, "States", 6) == 0) {
            if (atoi(pLine + 6) != m_pMesh->m_nNumStates) {
                nResult = 0;
            } else {
                nResult = ParseStates(pLine + nLineLen, pEnd);
            }
        }
    }

    return nResult;
}

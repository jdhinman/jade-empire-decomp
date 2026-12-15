// Function: je_game_0047534d
// Address:  0x0047534d (751 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:28:04.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047534d
/*
 * Notes:
 * CHexGridParser::LoadHexGrid (hexgridparser.cpp) parses an in-memory ASCII HEXGRID v1.0 navigation/pathfinding hex-grid buffer and initializes a CHexGrid instance.
 * 
 * Parameters (__thiscall, ret 0xc):
 * - this (ecx -> esi): CHexGridParser* parser state.
 * - pHexGrid: Output CHexGrid* populated by CHexGrid::Initialize.
 * - pBuffer: Mutable start pointer of the text buffer (returns 0 if null).
 * - pBufferEnd (edi): End pointer bounding all line and cost scans.
 * 
 * Algorithm & Side Effects:
 * 1. Reads lines via GetNextLine(pCursor, pBufferEnd, &nLineLen) and validates six ordered tags with strncmp: "HEXGRID v1.0", "EdgeLength" (%f), "StartPos" (%f %f), "GridWidth" (atoi), "GridHeight" (atoi), and "Costs". Missing/mismatched tags log via g_pExoBase->m_pExoDebug (+0x08)->WriteToErrorFile with nested-else line numbers 104..144 and return 0.
 * 2. ParseCosts decodes nGridHeight * nGridWidth cost entries in-place into pLine (mutating the input buffer).
 * 3. Calls pHexGrid->Initialize(nGridHeight, nGridWidth, fEdgeLength, fStartX, fStartY, pCosts). On success (1), sentinel pLine == (char*)-1 returns 1; otherwise ParseExtraSections(pLine, pBufferEnd) parses trailing data.
 * 
 * Codegen: Nested if/else falling through to a single return 0 prevents push ebp shrink-wrapping, reuses dead parameter slots for nLineLen/nGridWidth, and matches tail-merging.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class CExoDebug {
public:
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CHexGrid {
public:
    int Initialize(int nHeight, int nWidth, float fEdgeLength, float fStartX, float fStartY, unsigned char* pCosts);
};

class CHexGridParser {
public:
    char* GetNextLine(char* pCursor, char* pEnd, int* pLineLength);
    char* ParseCosts(char* pCursor, char* pEnd, unsigned char* pCostBuffer, int nCellCount);
    int ParseExtraSections(char* pCursor, char* pEnd);
    int LoadHexGrid(CHexGrid* pHexGrid, char* pBuffer, char* pBufferEnd);
};

int CHexGridParser::LoadHexGrid(CHexGrid* pHexGrid, char* pBuffer, char* pBufferEnd)
{
    int nLineLen;
    float fEdgeLength;
    float fStartX;
    float fStartY;
    int nGridWidth;
    int nGridHeight;

    if (pBuffer)
    {
        char* pLine = GetNextLine(pBuffer, pBufferEnd, &nLineLen);
        if (pLine && strncmp(pLine, "HEXGRID v1.0", 12) == 0)
        {
            pLine = GetNextLine(pLine + nLineLen, pBufferEnd, &nLineLen);
            if (pLine && strncmp(pLine, "EdgeLength", 10) == 0)
            {
                sscanf(pLine + 10, "%f", &fEdgeLength);
                pLine = GetNextLine(pLine + nLineLen, pBufferEnd, &nLineLen);
                if (pLine && strncmp(pLine, "StartPos", 8) == 0)
                {
                    sscanf(pLine + 8, "%f %f", &fStartX, &fStartY);
                    pLine = GetNextLine(pLine + nLineLen, pBufferEnd, &nLineLen);
                    if (pLine && strncmp(pLine, "GridWidth", 9) == 0)
                    {
                        nGridWidth = atoi(pLine + 9);
                        pLine = GetNextLine(pLine + nLineLen, pBufferEnd, &nLineLen);
                        if (pLine && strncmp(pLine, "GridHeight", 10) == 0)
                        {
                            nGridHeight = atoi(pLine + 10);
                            pLine = GetNextLine(pLine + nLineLen, pBufferEnd, &nLineLen);
                            if (pLine && strncmp(pLine, "Costs", 5) == 0)
                            {
                                unsigned char* pCosts = (unsigned char*)pLine;
                                pLine = ParseCosts(pLine + 5, pBufferEnd, pCosts, nGridHeight * nGridWidth);
                                if (pLine)
                                {
                                    if (pHexGrid->Initialize(nGridHeight, nGridWidth, fEdgeLength, fStartX, fStartY, pCosts) == 1)
                                    {
                                        if (pLine != (char*)-1)
                                        {
                                            return ParseExtraSections(pLine, pBufferEnd);
                                        }
                                        return 1;
                                    }
                                }
                            }
                            else
                            {
                                g_pExoBase->m_pExoDebug->WriteToErrorFile(104, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"Costs\".");
                            }
                        }
                        else
                        {
                            g_pExoBase->m_pExoDebug->WriteToErrorFile(112, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"GridHeight\".");
                        }
                    }
                    else
                    {
                        g_pExoBase->m_pExoDebug->WriteToErrorFile(120, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"GridWidth\".");
                    }
                }
                else
                {
                    g_pExoBase->m_pExoDebug->WriteToErrorFile(128, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"StartPos\".");
                }
            }
            else
            {
                g_pExoBase->m_pExoDebug->WriteToErrorFile(136, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): HEX parser did not find expected tag \"EdgeLength\".");
            }
        }
        else
        {
            g_pExoBase->m_pExoDebug->WriteToErrorFile(144, ".\\hexgridparser.cpp", "CHexGridParser::LoadHexGrid(): The HEX version does not match the expected one or this is not a HEX file.");
        }
    }
    return 0;
}

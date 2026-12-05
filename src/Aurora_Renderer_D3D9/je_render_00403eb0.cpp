// Function: je_render_00403eb0
// Address:  0x00403eb0 (653 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T01:22:47.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403eb0
/*
 * Notes:
 * CArtPlaceableMeshParser::ParseWalkToPoints (0x00403eb0) parses the WalkToPoints section of a placeable walkmesh (.pwk) text file in artplaceablemeshparser.cpp. It validates the "WalkToPoints" header tag via strncmp and reads the expected count with atol(pLine + 12). When nCount <= 0, it skips to and returns the next line via GetNextLine. Otherwise it calls AllocateWalkToPoints(nCount) on m_pTarget->m_pMeshes[nMeshIndex] (stride 0xc4, walk-to point array at +0xbc with 16-byte CWalkToPoint entries holding x, y, z, and orientation), logging an error at line 0x133 on allocation failure. It then loops while pLine is non-null and nFound < nCount, expecting each record to match "WalkTo", "Position" (parsed with sscanf "%f %f %f" into x/y/z), and "Orientation" (parsed with sscanf "%f" into +0x0c). Missing tags log errors at lines 0x125, 0x11f, and 0x119 and clear pLine to null before advancing with GetNextLine(pLine + *pnLineLen, ...). After the loop, if nCount != nFound it logs an error at line 0x12d and clears pLine before returning.
 */

#include "je_common.h"

struct CWalkToPoint {
    float x;
    float y;
    float z;
    float m_fOrientation;
};

struct CPlaceableSubMesh {
    uint8_t m_pad00[0xbc];
    CWalkToPoint* m_pWalkToPoints;
    uint8_t m_padc0[0x04];
    int32_t AllocateWalkToPoints(int32_t nCount);
};

struct CPlaceableMeshList {
    CPlaceableSubMesh* m_pMeshes;
};

struct CErrorLogger {
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CLogSystem {
    uint8_t m_pad00[0x08];
    CErrorLogger* m_pLogger;
};

extern CLogSystem* g_pLogSystem;

extern "C" int __cdecl strncmp(const char* s1, const char* s2, size_t n);
extern "C" long __cdecl atol(const char* s);
extern "C" int __cdecl sscanf(const char* buf, const char* fmt, ...);

class CArtPlaceableMeshParser {
public:
    CPlaceableMeshList* m_pTarget;
    char* GetNextLine(char* pStart, int32_t nBufSize, int32_t* pnLineLen);
    char* ParseWalkToPoints(char* pLine, int32_t nBufSize, int32_t* pnLineLen, int32_t nMeshIndex);
};

char* CArtPlaceableMeshParser::ParseWalkToPoints(char* pLine, int32_t nBufSize, int32_t* pnLineLen, int32_t nMeshIndex) {
    if (pLine && strncmp(pLine, "WalkToPoints", 12) == 0) {
        int32_t nCount = atol(pLine + 12);
        if (nCount > 0) {
            if (m_pTarget->m_pMeshes[nMeshIndex].AllocateWalkToPoints(nCount)) {
                int32_t nFound = 0;
                pLine = GetNextLine(pLine + *pnLineLen, nBufSize, pnLineLen);
                while (pLine && nFound < nCount) {
                    if (strncmp(pLine, "WalkTo", 6) == 0) {
                        pLine = GetNextLine(pLine + *pnLineLen, nBufSize, pnLineLen);
                        if (pLine && strncmp(pLine, "Position", 8) == 0) {
                            sscanf(pLine + 8, "%f %f %f",
                                &m_pTarget->m_pMeshes[nMeshIndex].m_pWalkToPoints[nFound].x,
                                &m_pTarget->m_pMeshes[nMeshIndex].m_pWalkToPoints[nFound].y,
                                &m_pTarget->m_pMeshes[nMeshIndex].m_pWalkToPoints[nFound].z);
                            pLine = GetNextLine(pLine + *pnLineLen, nBufSize, pnLineLen);
                            if (pLine && strncmp(pLine, "Orientation", 11) == 0) {
                                sscanf(pLine + 11, "%f", &m_pTarget->m_pMeshes[nMeshIndex].m_pWalkToPoints[nFound].m_fOrientation);
                                nFound++;
                            } else {
                                g_pLogSystem->m_pLogger->LogError(0x119, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"Orientation\".");
                                pLine = 0;
                            }
                        } else {
                            g_pLogSystem->m_pLogger->LogError(0x11f, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"Position\".");
                            pLine = 0;
                        }
                    } else {
                        g_pLogSystem->m_pLogger->LogError(0x125, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"WalkTo\".");
                        pLine = 0;
                    }
                    pLine = GetNextLine(pLine + *pnLineLen, nBufSize, pnLineLen);
                }
                if (nCount != nFound) {
                    g_pLogSystem->m_pLogger->LogError(0x12d, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected number of walk-to points.");
                    pLine = 0;
                }
            } else {
                g_pLogSystem->m_pLogger->LogError(0x133, ".\\artplaceablemeshparser.cpp", "Could not allocate memory for walk-to points.");
                pLine = 0;
            }
        } else {
            pLine = GetNextLine(pLine + *pnLineLen, nBufSize, pnLineLen);
        }
    } else {
        g_pLogSystem->m_pLogger->LogError(0x13e, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"WalkToPoints\".");
        pLine = 0;
    }
    return pLine;
}

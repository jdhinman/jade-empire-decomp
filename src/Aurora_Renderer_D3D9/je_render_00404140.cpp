// Function: je_render_00404140
// Address:  0x00404140 (946 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:43:04.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404140
/*
 * Notes:
 * CArtPlaceableMeshParser::ParsePWK parses a placeable walkmesh (.pwk) ASCII text buffer into the per-state CWalkMesh array referenced by m_pMeshSet (+0x00). CPlaceableMeshSet contains CWalkMesh* m_aMeshes (+0x00, stride 0xC4 bytes) and int m_nNumStates (+0x04). Parameters pBuffer and pEnd delimit the text range passed to GetNextLine and ParseStateEnd.
 * 
 * Algorithm: Fetches the first line via GetNextLine(pBuffer, pEnd, &nLineLen), then loops with do { if (!pLine || nState >= m_nNumStates) break; ... } while (bSuccess). Each state requires a "State" tag (missing logs line 0xD7 in .\artplaceablemeshparser.cpp and returns 0 immediately without ComputeBounds) followed by "WalkMesh". When atoi(pLine + 8) is zero, geometry is skipped via GetNextLine and ParseStateEnd. Otherwise it parses "Verts" (calling vtable +0xA0 SetNumVerts and reading "%f %f %f" into m_pVerts at +0xA4) and "Faces" (vtable +0x90 SetNumFaces, reading "%d %d %d %d" into m_pFaces at +0xAC and m_pFaceMaterials at +0x70), calls FinalizeMesh (vtable +0x04) and ParseStateEnd, and updates bSuccess. Tag or count failures log lines 0xAC/0xB2/0xB9/0xBF/0xCD via g_pExoBase->m_pDebug->LogError and clear bSuccess. Every state ends with ComputeBounds() and nState++.
 * 
 * Codegen: Initializing shared index i = 0 before GetNextLine keeps i in ebx across the call, shrinking the stack frame to 0x0C bytes with nLineLen coalesced into pBuffer (+0x08).
 */

#include "je_common.h"

extern "C" {
    int strncmp(const char* s1, const char* s2, size_t n);
    int atoi(const char* s);
    int sscanf(const char* buf, const char* fmt, ...);
}

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SFace {
    int v0;
    int v1;
    int v2;
};

struct CWalkMesh {
    virtual void VFunc00() = 0;
    virtual void FinalizeMesh() = 0;          // +0x04
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void SetNumFaces(int is) = 0; // +0x90
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void SetNumVerts(int is) = 0; // +0xA0

    uint8_t m_pad04[0x6C];
    int* m_pFaceMaterials;                    // +0x70
    uint8_t m_pad74[0x30];
    Vector3* m_pVerts;                        // +0xA4
    uint32_t m_nFieldA8;                      // +0xA8
    SFace* m_pFaces;                          // +0xAC
    uint8_t m_padB0[0x14];                    // total size = 0xC4

    void ComputeBounds();
};

struct CPlaceableMeshSet {
    CWalkMesh* m_aMeshes;                     // +0x00
    int m_nNumStates;                         // +0x04
};

struct CArtPlaceableMeshParser {
    CPlaceableMeshSet* m_pMeshSet;            // +0x00

    char* GetNextLine(char* pCursor, char* pEnd, int* pLineLen);
    char* ParseStateEnd(char* pCursor, char* pEnd, int* pLineLen, int nState);
    int ParsePWK(char* pBuffer, char* pEnd);
};

int CArtPlaceableMeshParser::ParsePWK(char* pBuffer, char* pEnd) {
    int nLineLen;
    int bSuccess = 1;
    int nState = 0;
    int i;
    int nCount;
    char* pLine = GetNextLine(pBuffer, pEnd, &nLineLen);

    do {
        if (!pLine || nState >= m_pMeshSet->m_nNumStates) break;
        if (strncmp(pLine, "State", 5) == 0) {
            pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
            if (pLine && strncmp(pLine, "WalkMesh", 8) == 0) {
                if (atoi(pLine + 8) != 0) {
                    pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                    if (pLine && strncmp(pLine, "Verts", 5) == 0) {
                        nCount = atoi(pLine + 5);
                        m_pMeshSet->m_aMeshes[nState].SetNumVerts(nCount);
                        i = 0;
                        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                        while (i < nCount && pLine) {
                            if (sscanf(pLine, "%f %f %f",
                                &m_pMeshSet->m_aMeshes[nState].m_pVerts[i].x,
                                &m_pMeshSet->m_aMeshes[nState].m_pVerts[i].y,
                                &m_pMeshSet->m_aMeshes[nState].m_pVerts[i].z) == 3) {
                                pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                                i++;
                            } else {
                                pLine = 0;
                            }
                        }
                        if (i == nCount) {
                            if (pLine && strncmp(pLine, "Faces", 5) == 0) {
                                nCount = atoi(pLine + 5);
                                m_pMeshSet->m_aMeshes[nState].SetNumFaces(nCount);
                                i = 0;
                                pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                                while (i < nCount && pLine) {
                                    if (sscanf(pLine, "%d %d %d %d",
                                        &m_pMeshSet->m_aMeshes[nState].m_pFaces[i].v0,
                                        &m_pMeshSet->m_aMeshes[nState].m_pFaces[i].v1,
                                        &m_pMeshSet->m_aMeshes[nState].m_pFaces[i].v2,
                                        &m_pMeshSet->m_aMeshes[nState].m_pFaceMaterials[i]) == 4) {
                                        pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                                        i++;
                                    } else {
                                        pLine = 0;
                                    }
                                }
                                if (i == nCount) {
                                    m_pMeshSet->m_aMeshes[nState].FinalizeMesh();
                                    pLine = ParseStateEnd(pLine, pEnd, &nLineLen, nState);
                                    if (pLine || nState == m_pMeshSet->m_nNumStates - 1) {
                                        bSuccess = 1;
                                    } else {
                                        bSuccess = 0;
                                    }
                                } else {
                                    g_pExoBase->m_pDebug->LogError(0xac, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected number of faces");
                                    bSuccess = 0;
                                }
                            } else {
                                g_pExoBase->m_pDebug->LogError(0xb2, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"Faces\".");
                                bSuccess = 0;
                            }
                        } else {
                            g_pExoBase->m_pDebug->LogError(0xb9, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected number of verts");
                            bSuccess = 0;
                        }
                    } else {
                        g_pExoBase->m_pDebug->LogError(0xbf, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"Verts\".");
                        bSuccess = 0;
                    }
                } else {
                    pLine = GetNextLine(pLine + nLineLen, pEnd, &nLineLen);
                    pLine = ParseStateEnd(pLine, pEnd, &nLineLen, nState);
                }
            } else {
                g_pExoBase->m_pDebug->LogError(0xcd, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"WalkMesh\".");
                bSuccess = 0;
            }
        } else {
            g_pExoBase->m_pDebug->LogError(0xd7, ".\\artplaceablemeshparser.cpp", "PWK parser did not find expected tag \"State\".");
            return 0;
        }
        m_pMeshSet->m_aMeshes[nState].ComputeBounds();
        nState++;
    } while (bSuccess);

    return bSuccess;
}

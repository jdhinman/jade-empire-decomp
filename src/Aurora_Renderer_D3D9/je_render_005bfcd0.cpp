// Function: je_render_005bfcd0
// Address:  0x005bfcd0 (403 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:32:38.728Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bfcd0
/*
 * Notes:
 * CClothMeshNode::ParseAsciiLine (0x005bfcd0, 403 B) in Aurora_Renderer_D3D9.cpp parses cloth-simulation directives from ASCII model (.mdl) node definitions before forwarding the line to the base mesh node parser.
 * 
 * Parameters & Key Struct Offsets (CClothMeshNode):
 * - this (ECX -> EDI): CClothMeshNode* instance being populated during model loading.
 * - szLine (const char*, [esp+4] -> ESI): current ASCII model line.
 * - g_bDisableClothSimulation (unsigned char, 0x0079bb4c): global toggle that bypasses all cloth-specific parsing when non-zero.
 * - +0x120 (float m_fFriction): scalar cloth friction coefficient ("friction").
 * - +0x124 (Vector3 m_vGravity): 3-component gravity vector ("gravity", "%f %f %f").
 * - +0x130 (12 B): movable constraints list ("movableconstraints", parsed via 0x005b9370).
 * - +0x13c (12 B): attachment points list ("attachments", parsed via 0x005b9540).
 * - +0x148 (12 B): fixed constraints list ("fixedconstraints", parsed via 0x005b9370).
 * - +0x154 (24 B): collision volumes list ("collisionvolumes", parsed via 0x005b9020).
 * - +0x16c (int m_nAccuracy): solver iteration accuracy ("accuracy", parsed via 0x005b66b0).
 * - +0x170 (float m_fWindMultiplier): wind force multiplier ("windmultiplier").
 * 
 * Algorithm & Side Effects:
 * - If g_bDisableClothSimulation == 0, sequentially extracts the leading keyword via ExtractLineKeyword (0x005b6600) and compares case-insensitively with _stricmp (0x006b56cc) against the 8 cloth directives, slicing past the keyword length and invoking sscanf or the corresponding cloth-list parser.
 * - Unconditionally delegates to CClothMeshNode::ParseBaseLine (0x005bf330) so shared mesh directives are still processed.
 * 
 * Compiler Codegen & Modding Notes:
 * - Using _stricmp (non-intrinsic), an inline ParseVector3Field helper for base+4/base+8 gravity addressing, and binding float* pWind = &m_fWindMultiplier at block entry reproduces MSVC 7.1's exact lea ebx, [edi+0x170] hoisting across all 133 instructions.
 * - Modders editing cloth parameters in ASCII MDL files can directly tune friction, gravity, accuracy, and windmultiplier here, or toggle g_bDisableClothSimulation at 0x0079bb4c.
 */

#include "je_common.h"

extern "C" int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" int __cdecl sscanf(const char* buf, const char* fmt, ...);
extern "C" const char* __cdecl ExtractLineKeyword(const char* szLine);
extern "C" void __cdecl ParseClothConstraints(const char* szArgs, void* pOutList);
extern "C" void __cdecl ParseClothAttachments(const char* szArgs, void* pOutList);
extern "C" void __cdecl ParseClothCollisionVolumes(const char* szArgs, void* pOutList);
extern "C" void __cdecl ParseClothAccuracy(const char* szArgs, int* pOutAccuracy);

extern unsigned char g_bDisableClothSimulation;

inline void ParseVector3Field(const char* szArgs, Vector3* pOutVec) {
    sscanf(szArgs, "%f %f %f", &pOutVec->x, &pOutVec->y, &pOutVec->z);
}

class CClothMeshNode {
public:
    unsigned char m_pad00[0x120];
    float m_fFriction;
    Vector3 m_vGravity;
    unsigned char m_movableConstraints[0xc];
    unsigned char m_attachments[0xc];
    unsigned char m_fixedConstraints[0xc];
    unsigned char m_collisionVolumes[0x18];
    int m_nAccuracy;
    float m_fWindMultiplier;

    void ParseBaseLine(const char* szLine);
    void ParseAsciiLine(const char* szLine);
};

void CClothMeshNode::ParseAsciiLine(const char* szLine) {
    if (g_bDisableClothSimulation == 0) {
        float* pWind = &m_fWindMultiplier;
        if (_stricmp("friction", ExtractLineKeyword(szLine)) == 0) {
            sscanf(szLine + 8, "%f", &m_fFriction);
        }
        if (_stricmp("gravity", ExtractLineKeyword(szLine)) == 0) {
            ParseVector3Field(szLine + 7, &m_vGravity);
        }
        if (_stricmp("movableconstraints", ExtractLineKeyword(szLine)) == 0) {
            ParseClothConstraints(szLine + 18, m_movableConstraints);
        }
        if (_stricmp("attachments", ExtractLineKeyword(szLine)) == 0) {
            ParseClothAttachments(szLine + 11, m_attachments);
        }
        if (_stricmp("fixedconstraints", ExtractLineKeyword(szLine)) == 0) {
            ParseClothConstraints(szLine + 16, m_fixedConstraints);
        }
        if (_stricmp("collisionvolumes", ExtractLineKeyword(szLine)) == 0) {
            ParseClothCollisionVolumes(szLine + 16, m_collisionVolumes);
        }
        if (_stricmp("accuracy", ExtractLineKeyword(szLine)) == 0) {
            ParseClothAccuracy(szLine + 8, &m_nAccuracy);
        }
        if (_stricmp("windmultiplier", ExtractLineKeyword(szLine)) == 0) {
            sscanf(szLine + 14, "%f", pWind);
        }
    }
    ParseBaseLine(szLine);
}

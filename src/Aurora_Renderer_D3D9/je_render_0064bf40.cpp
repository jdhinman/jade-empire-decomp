// Function: je_render_0064bf40
// Address:  0x0064bf40 (442 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:51:16.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064bf40
/*
 * Notes:
 * CAurLightManager::RenderDebugInfo(int nUnused, CVector3 vRefPos) (0x0064BF40, 442 bytes) is a __thiscall debug HUD overlay method in the Aurora renderer that prints a formatted table of all currently active dynamic lights relative to a reference world position (e.g., the player character).
 * 
 * Class Layout & Parameters:
 * - this (ecx): CAurLightManager with CAurDynamicLight** m_apActiveLights at +0x24 and int m_nActiveLightCount at +0x28.
 * - Stack parameters (ret 0x10): unused int (ebp+0x8) and CVector3 vRefPos (ebp+0xc..0x14).
 * - Each CAurDynamicLight has CAurLightNode* m_pNode (+0x04), float m_fRadius (+0x50), and world position (m_fPosX/Y/Z at +0x98/+0x9c/+0xa0). Each CAurLightNode has short m_nNodeIndex (+0x06), CAurModel* m_pModel (+0x08), and int m_nPriority (+0x7c).
 * 
 * Behavior & Compiler Codegen:
 * If m_nActiveLightCount == 0, renders "<No active dynamic lights>" at (col=2, row=8, scale=0.25f) via DrawDebugText (0x005E4E30) and returns. Otherwise prints the column header and iterates i = 0..m_nActiveLightCount-1: assigns a color tag ("R", "G", "B", "Y" for indices 0..3) into char szTag[4], computes |light.x - ref.x|, |light.y - ref.y| (via inline ternary abs emitting fcom/fchs), and height relative to ref.z + 1.75f. Resolves the node name from either m_pModel->GetOverrideData() (0x005A2720) or m_pModel->GetBaseModel()->m_pData (0x005A2730, +0x88) via m_aNodeNames[m_nNodeIndex] (+0xc0) in both branches (causing MSVC 7.1 to hoist m_nNodeIndex before the branch and tail-merge add eax, 0xc0). Formats "%s:%s  %d  %6.2f (%6.2f, %6.2f) %6.2f" into char szLine[64] (triggering /GS cookie and 8-byte stack alignment for double varargs) and draws at row i + 9.
 */

#include <stdio.h>

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CExoStringArray {
    const char** m_pElements;
    int m_nCount;
    int m_nAlloc;
    const char* operator[](int nIdx) { return m_pElements[nIdx]; }
};

struct CAurModelData {
    unsigned char m_pad00[0xc0];
    CExoStringArray m_aNodeNames;

    const char* GetNodeName(int nIdx) { return m_aNodeNames[nIdx]; }
};

struct CAurModelBase {
    unsigned char m_pad00[0x88];
    CAurModelData* m_pData;
};

struct CAurModel {
    CAurModelData* GetOverrideData();
    CAurModelBase* GetBaseModel();
};

struct CAurLightNode {
    unsigned char m_pad00[0x6];
    short m_nNodeIndex;         // +0x06
    CAurModel* m_pModel;        // +0x08
    unsigned char m_pad0c[0x70];
    int m_nPriority;            // +0x7c
};

struct CAurDynamicLight {
    unsigned char m_pad00[0x4];
    CAurLightNode* m_pNode;     // +0x04
    unsigned char m_pad08[0x48];
    float m_fRadius;            // +0x50
    unsigned char m_pad54[0x44];
    float m_fPosX;              // +0x98
    float m_fPosY;              // +0x9c
    float m_fPosZ;              // +0xa0
};

extern "C" {
    void __cdecl DrawDebugText(const char* szText, int nCol, int nRow, float fScale);
}

static inline float AbsFloat(float f) {
    return (f < 0.0f) ? -f : f;
}

class CAurLightManager {
public:
    unsigned char m_pad00[0x24];
    CAurDynamicLight** m_apActiveLights; // +0x24
    int m_nActiveLightCount;             // +0x28

    void RenderDebugInfo(int nUnused, CVector3 vRefPos);
};

void CAurLightManager::RenderDebugInfo(int nUnused, CVector3 vRefPos) {
    if (m_nActiveLightCount == 0) {
        DrawDebugText("<No active dynamic lights>", 2, 8, 0.25f);
        return;
    }

    DrawDebugText("        Name   Prior  Rad     Dist(x,y)     Height", 2, 8, 0.25f);

    for (int i = 0; i < m_nActiveLightCount; i++) {
        char szTag[4];
        if (i == 0) {
            sprintf(szTag, "R");
        } else if (i == 1) {
            sprintf(szTag, "G");
        } else if (i == 2) {
            sprintf(szTag, "B");
        } else if (i == 3) {
            sprintf(szTag, "Y");
        }

        float fDistX = AbsFloat(m_apActiveLights[i]->m_fPosX - vRefPos.x);
        float fDistY = AbsFloat(m_apActiveLights[i]->m_fPosY - vRefPos.y);
        float fHeight = m_apActiveLights[i]->m_fPosZ - (vRefPos.z + 1.75f);

        CAurLightNode* pNode = m_apActiveLights[i]->m_pNode;
        const char* szName;
        if (pNode->m_pModel->GetOverrideData()) {
            szName = pNode->m_pModel->GetOverrideData()->m_aNodeNames[pNode->m_nNodeIndex];
        } else {
            szName = pNode->m_pModel->GetBaseModel()->m_pData->m_aNodeNames[pNode->m_nNodeIndex];
        }

        char szLine[64];
        sprintf(
            szLine,
            "%s:%s  %d  %6.2f (%6.2f, %6.2f) %6.2f",
            szTag,
            szName,
            pNode->m_nPriority,
            (double)m_apActiveLights[i]->m_fRadius,
            (double)fDistX,
            (double)fDistY,
            (double)fHeight
        );
        DrawDebugText(szLine, 2, i + 9, 0.25f);
    }
}

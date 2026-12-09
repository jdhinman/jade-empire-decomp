// Function: je_game_0058d0f0
// Address:  0x0058d0f0 (888 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:56:57.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0058d0f0
/*
 * Notes:
 * CPanelWorldMap::PlacePlayerInArea projects the player creature's world position and orientation onto the active world map panel, repositioning the player arrow and marker GUI controls and updating the facing angle.
 * 
 * Key CPanelWorldMap offsets: m_aAreas (CExoArrayList<CWorldMapArea*>, +0x898), m_ctlPlayerMarker (+0xAB8), m_ctlPlayerArrow (+0x18DC), m_fPlayerFacing (+0x19D4), m_nCurrentAreaIndex (+0x2484), m_pWorldMap2DA (+0x2494), m_nPlayerMapX/Y (+0x2498/+0x249C), and m_rectMapBounds (+0x24A8). Each CWorldMapArea stores m_n2DARow (+0x304) and m_bFlipMap (+0x30C).
 * 
 * Algorithm:
 * 1. If m_pWorldMap2DA is NULL, logs line 0x94C in .\cworldmap.cpp ("worldmapinfo.2DA not loaded.") and returns.
 * 2. Reads nRow from m_aAreas[m_nCurrentAreaIndex] and retrieves pPlayer via g_pAppManager->m_pWorld->GetPlayerCreature() (logging line 0x955 if NULL).
 * 3. Reads 2DA columns 3 (minX), 4 (maxY), 6 (minY), 5 (maxX), and 6 (minY) via C2DA::GetIntValue (defaulting to 0), sets rectWorld.w = maxX - minX and rectWorld.h = maxY - minY, and computes fU = (vPos.x - minX) / rectWorld.w, fV = (vPos.y - minY) / rectWorld.h (inverted via 1 - fU/fV if m_bFlipMap is set).
 * 4. Maps (fU, 1 - fV) into m_rectMapBounds, centers both control rects with >> 1 shifts, dispatches virtual SetRect (+0x04), saves m_nPlayerMapX/Y, and updates m_fPlayerFacing via VectorToHeadingDegrees(&vOrient) (+ 180.0f if flipped).
 * 
 * Codegen: An inline default constructor on SRect keeps rectWorld on stack, matching the 0x68-byte frame with rectWorld.w/h at esp+0x70/0x74.
 */

#include "je_common.h"

struct CExoDebug {
    void LogError(int nLine, const char* szFile, const char* szMsg);
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nNum;     // +0x00
    int m_nAlloc;   // +0x04
    T*  m_pElement; // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }
};

struct SRect {
    int x;
    int y;
    int w;
    int h;
    SRect() {}
    SRect(int _x, int _y, int _w, int _h) : x(_x), y(_y), w(_w), h(_h) {}
};

struct CGuiControl {
    virtual void VFunc00();
    virtual void SetRect(SRect* pRect); // +0x04

    SRect m_rect; // +0x04
};

struct CWorldMapArea {
    uint8_t m_pad00[0x304];
    int m_n2DARow;  // +0x304
    uint8_t m_pad308[0x04];
    int m_bFlipMap; // +0x30C
};

struct C2DA {
    int GetIntEntry(int nRow, int nCol, int* pOut);

    int GetIntValue(int nRow, int nCol) {
        int nVal;
        return GetIntEntry(nRow, nCol, &nVal) ? nVal : 0;
    }
};

struct CPlayerCreature {
    uint8_t m_pad00[0x44];
    Vector3 m_vPosition;    // +0x44
    Vector3 m_vOrientation; // +0x50
};

struct CGameWorld {
    CPlayerCreature* GetPlayerCreature();
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CGameWorld* m_pWorld; // +0xA0
};

extern CAppManager* g_pAppManager;
extern "C" float VectorToHeadingDegrees(Vector3* pOrient);

struct CPanelWorldMap {
    uint8_t m_pad00[0x898];
    CExoArrayList<CWorldMapArea*> m_aAreas; // +0x898 (size 0x0C -> 0x8A4)
    uint8_t m_pad8A4[0x214];
    CGuiControl m_ctlPlayerMarker;          // +0xAB8 (size 0x14 -> 0xACC)
    uint8_t m_padACC[0xE10];
    CGuiControl m_ctlPlayerArrow;           // +0x18DC (size 0x14 -> 0x18F0)
    uint8_t m_pad18F0[0xE4];
    float m_fPlayerFacing;                  // +0x19D4
    uint8_t m_pad19D8[0xAAC];
    int m_nCurrentAreaIndex;                // +0x2484
    uint8_t m_pad2488[0x0C];
    C2DA* m_pWorldMap2DA;                   // +0x2494
    int m_nPlayerMapX;                      // +0x2498
    int m_nPlayerMapY;                      // +0x249C
    uint8_t m_pad24A0[0x08];
    SRect m_rectMapBounds;                  // +0x24A8

    void PlacePlayerInArea();
};

void CPanelWorldMap::PlacePlayerInArea() {
    if (m_pWorldMap2DA == 0) {
        g_pExoBase->m_pDebug->LogError(0x94c, ".\\cworldmap.cpp", "worldmapinfo.2DA not loaded.");
        return;
    }

    int nRow = m_aAreas[m_nCurrentAreaIndex]->m_n2DARow;
    CPlayerCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
    if (pPlayer == 0) {
        g_pExoBase->m_pDebug->LogError(0x955, ".\\cworldmap.cpp", "CPanelWorldMap::PlacePlayerInArea - PlayerCreature is NULL");
    }

    SRect rectWorld;
    Vector3 vPos = pPlayer->m_vPosition;
    SRect rectBounds = m_rectMapBounds;

    int nMinX = m_pWorldMap2DA->GetIntValue(nRow, 3);
    int nMaxY = m_pWorldMap2DA->GetIntValue(nRow, 4);
    int nMinY = m_pWorldMap2DA->GetIntValue(nRow, 6);
    rectWorld.w = m_pWorldMap2DA->GetIntValue(nRow, 5) - nMinX;
    rectWorld.h = nMaxY - m_pWorldMap2DA->GetIntValue(nRow, 6);

    float fU = (vPos.x - nMinX) / rectWorld.w;
    float fV = (vPos.y - nMinY) / rectWorld.h;

    if (m_aAreas[m_nCurrentAreaIndex]->m_bFlipMap != 0) {
        fU = 1.0f - fU;
        fV = 1.0f - fV;
    }

    int nMapX = rectBounds.x + (int)(rectBounds.w * fU);
    int nMapY = rectBounds.y + (int)((1.0f - fV) * rectBounds.h);

    SRect rectArrow = m_ctlPlayerArrow.m_rect;
    rectArrow.x = nMapX - (rectArrow.w >> 1);
    rectArrow.y = nMapY - (rectArrow.h >> 1);

    SRect rectMarker = m_ctlPlayerMarker.m_rect;
    rectMarker.x = nMapX - (rectMarker.w >> 1);
    rectMarker.y = nMapY - (rectMarker.h >> 1);

    (&m_ctlPlayerArrow)->SetRect(&rectArrow);
    m_nPlayerMapX = nMapX;
    m_nPlayerMapY = nMapY;
    (&m_ctlPlayerMarker)->SetRect(&rectMarker);

    Vector3 vOrient = pPlayer->m_vOrientation;
    float fAngle = VectorToHeadingDegrees(&vOrient);
    if (m_aAreas[m_nCurrentAreaIndex]->m_bFlipMap != 0) {
        fAngle += 180.0f;
    }
    m_fPlayerFacing = fAngle;
}

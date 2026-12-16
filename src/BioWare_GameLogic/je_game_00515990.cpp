// Function: je_game_00515990
// Address:  0x00515990 (1759 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:38:06.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00515990
/*
 * Notes:
 * CPanelAreaMap::Update (VA 0x00515990, 1,759 bytes, BioWare_GameLogic.cpp, original source careamap.cpp, called by sub_00516070) refreshes the in-game area map panel each tick: binds the active area's map texture, enables map visibility, updates waypoint icons, reveals a 3x3 grid of fog-of-war cells (23.0f world-unit step around the player's position), repositions and clamps the map image extent (scrolling when m_bScrollMap is non-zero, or fixed at (65, 80) when static), places the scaled player arrow icon (16.0f * m_fZoom), and updates both arrow and map rotation from the active player creature's orientation vector. Calling convention: __thiscall with CPanelAreaMap* this in ECX (preserved in ESI), 0 stack arguments, 0x4c-byte local frame, returning void via ret. Struct layouts & offsets: CPanelAreaMap holds m_nWidth (+0x0c), m_nHeight (+0x10), embedded CGuiMapLabel m_mapControl (+0xd4: vtable +0x00 with SetExtent at +0x04, CGuiExtent m_extent at +0x04/+0xd8, m_uFlags at +0x38/+0x10c, CGuiTexture m_mapTexture at +0xf0/+0x1c4, float m_fRotation at +0xf8/+0x1cc), CGuiControl m_playerArrow (+0x810), float m_fArrowRotation (+0x88c), CArea* m_pArea (+0x122c, whose m_pStaticRes at +0x1c holds CResRef m_resMapImage at +0x128), CCreature* m_pPlayer (+0x1230: m_vPosition at +0x44, m_vOrientation at +0x50), float m_fZoom (+0x1288), BOOL m_bScrollMap (+0x128c), m_nMinX (+0x1294), m_nMinY (+0x1298). Callees: CExoDebug::Assert (0x006531f0, lines 0x13e in carea.h and 0xf0 in careamap.cpp), CGuiTexture::SetTexture (0x00526b70), CPanelAreaMap::WayPointUpdate (0x00514a30), WorldSpaceToMapSpace (0x00514020), SetFOWCell (0x00514350), WorldSpaceToWindowSpace (0x005140c0), CModuleManager::GetPlayerCreature (0x00424700), and VectorToAngle (0x00404750). MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) codegen rationale: Two authentic TU/layout facts unlock the final 5 instructions for a 100% (493/493, stack_delta=0) match: (1) Embedding m_uFlags (+0x38) and m_mapTexture (+0xf0) inside CGuiMapLabel : CGuiControl lets pMapCtrl = &m_mapControl cover both m_uFlags |= 2 and SetExtent while direct m_mapControl.m_extent keeps lea ecx,[esi+0xd8] in the scrolling branch and pins lea ebx,[esi+0xd4] at L34; (2) Defining both same-TU siblings WorldSpaceToMapSpace and WorldSpaceToWindowSpace (__declspec(noinline)) lets MSVC 7.1's intra-TU escape/alias analyzer prove &vMapPos and &vPlayerPos never escape, allowing L15 cmp DWORD PTR [edi+0x1c],ebp to hoist above vMapPos zero-init and L293-295 to group all three loads before storing.
 */

typedef int BOOL;

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CVector operator*(const CVector& v, float fScale)
{
    return CVector(v.x * fScale, v.y * fScale, v.z * fScale);
}

struct CGuiExtent {
    int x;
    int y;
    int w;
    int h;

    CGuiExtent()
    {
        h = 0;
        w = 0;
        y = 0;
        x = 0;
    }
};

struct CResRef {
    unsigned char m_data[16];
};

struct CAreaStaticRes {
    unsigned char m_pad00[0x128];
    CResRef m_resMapImage; // +0x128
};

struct CArea {
    unsigned char m_pad00[0x1c];
    CAreaStaticRes* m_pStaticRes; // +0x1c

    CResRef* GetMapImage()
    {
        if (m_pStaticRes == 0) {
            g_pExoBase->m_pDebug->Assert(0x13e, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetMapImage() Static CResObject NULL");
        }
        return &m_pStaticRes->m_resMapImage;
    }
};

struct CCreature {
    unsigned char m_pad00[0x44];
    CVector m_vPosition;    // +0x44
    CVector m_vOrientation; // +0x50
};

struct CModuleManager {
    CCreature* GetPlayerCreature();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CModuleManager* m_pModMgr; // +0xa0
};

extern CAppManager* g_pAppManager;

extern "C" float __cdecl VectorToAngle(const CVector* pvDir);

class CGuiTexture {
public:
    void SetTexture(CResRef* pResRef, int nFlags);
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void SetExtent(const CGuiExtent* pExtent); // +0x04

    CGuiExtent m_extent; // +0x04
};

class CGuiMapLabel : public CGuiControl {
public:
    unsigned char m_pad14[0x24];
    unsigned int m_uFlags;      // +0x38
    unsigned char m_pad3C[0xb4];
    CGuiTexture m_mapTexture;   // +0xf0
    unsigned char m_padF1[0x07];
    float m_fRotation;          // +0xf8
};

class CPanelAreaMap {
public:
    unsigned char m_pad00[0x0c];
    int m_nWidth;              // +0x0c
    int m_nHeight;             // +0x10
    unsigned char m_pad14[0xc0];
    CGuiMapLabel m_mapControl; // +0xd4
    unsigned char m_pad1D0[0x640];
    CGuiControl m_playerArrow; // +0x810
    unsigned char m_pad824[0x68];
    float m_fArrowRotation;    // +0x88c
    unsigned char m_pad890[0x99c];
    CArea* m_pArea;            // +0x122c
    CCreature* m_pPlayer;      // +0x1230
    unsigned char m_pad1234[0x54];
    float m_fZoom;             // +0x1288
    BOOL m_bScrollMap;         // +0x128c
    int m_nField1290;          // +0x1290
    int m_nMinX;               // +0x1294
    int m_nMinY;               // +0x1298

    void WayPointUpdate(int nArg);
    __declspec(noinline) void WorldSpaceToMapSpace(const CVector* pvWorld, CVector* pvMap);
    __declspec(noinline) void WorldSpaceToWindowSpace(const CVector* pvWorld, CVector* pvScreen);
    void SetFOWCell(int nX, int nY);

    void Update();
};

__declspec(noinline) void CPanelAreaMap::WorldSpaceToMapSpace(const CVector* pvWorld, CVector* pvMap)
{
    *pvMap = *pvWorld;
    if (pvMap->x < (float)m_nMinX) {
        pvMap->x = (float)m_nMinX;
    }
    if (pvMap->y < (float)m_nMinY) {
        pvMap->y = (float)m_nMinY;
    }
}

__declspec(noinline) void CPanelAreaMap::WorldSpaceToWindowSpace(const CVector* pvWorld, CVector* pvScreen)
{
    *pvScreen = *pvWorld;
    pvScreen->x *= m_fZoom;
    pvScreen->y *= m_fZoom;
}

void CPanelAreaMap::Update()
{
    CGuiExtent rcMap;
    CGuiExtent rcIcon;
    CVector vMapPos;

    m_mapControl.m_mapTexture.SetTexture(m_pArea->GetMapImage(), 0);
    CGuiMapLabel* pMapCtrl = &m_mapControl;
    pMapCtrl->m_uFlags |= 2;
    WayPointUpdate(0);

    CVector vWorldPos = m_pPlayer->m_vPosition;
    vWorldPos.y += 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.x += 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.y -= 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.y -= 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.x -= 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.x -= 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.y += 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    vWorldPos.y += 23.0f;
    WorldSpaceToMapSpace(&vWorldPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    CVector vPlayerPos = m_pPlayer->m_vPosition;
    WorldSpaceToMapSpace(&vPlayerPos, &vMapPos);
    SetFOWCell((int)vMapPos.x, (int)vMapPos.y);

    if (m_bScrollMap) {
        vMapPos = vMapPos * m_fZoom;
        rcMap = m_mapControl.m_extent;
        rcMap.x = 0x2c - (int)vMapPos.x;
        rcMap.y = 0x2c - (int)vMapPos.y;
        if (rcMap.x > 0) {
            rcMap.x = 0;
        }
        if (rcMap.y > 0) {
            rcMap.y = 0;
        }
        if (rcMap.x + rcMap.w < m_nWidth) {
            rcMap.x = m_nWidth - rcMap.w;
        }
        if (rcMap.y + rcMap.h < m_nHeight) {
            rcMap.y = m_nHeight - rcMap.h;
        }
        pMapCtrl->SetExtent(&rcMap);
    } else {
        rcMap = m_mapControl.m_extent;
        rcMap.x = 0x41;
        rcMap.y = 0x50;
        pMapCtrl->SetExtent(&rcMap);
    }

    WorldSpaceToWindowSpace(&vPlayerPos, &vMapPos);
    int nIconSize = (int)(m_fZoom * 16.0f);
    int nHalfSize = nIconSize / 2;
    rcIcon.w = nIconSize;
    rcIcon.h = nIconSize;
    rcIcon.x = (int)(vMapPos.x - (float)nHalfSize);
    rcIcon.y = (int)(vMapPos.y - (float)nHalfSize);
    m_playerArrow.SetExtent(&rcIcon);

    CCreature* pPC = g_pAppManager->m_pModMgr->GetPlayerCreature();
    if (pPC == 0) {
        g_pExoBase->m_pDebug->Assert(0xf0, ".\\careamap.cpp", 0);
    }
    float fAngle = VectorToAngle(&pPC->m_vOrientation);
    m_fArrowRotation = fAngle;
    m_mapControl.m_fRotation = fAngle;
}

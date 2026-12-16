// Function: je_crt_0055da10
// Address:  0x0055da10 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T16:06:05.141Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055da10
/*
 * Notes:
 * CManagerWarriors::RestoreGameScene (Android 0x0048f8b0). If the scene-active flag at +0x88 is set, it asks the campaign (g_pAppManager+0xa0) for the active area; if the area's DotArt-loaded flag at +0x1cc is set it copies the layout CResRef to a CExoString, loads it through CIniParser::LoadResource with resource type 0xbcf, calls the static CArea::DotArtLoadScene(CIniParser&), then re-fetches the active area and calls OnEnterNewRoom(0, m_pRoom, 0). Afterwards, independent of the scene flag, the room at +0x98 gets FakePreDestruct, is deleted through its virtual destructor and cleared. Codegen: the first guard is read through a volatile-qualified accessor; that makes MSVC 7.1 lower the +0x88 test as mov/test while the later +0x1cc test becomes a direct cmp mem,0. Plain member reads lowered both as mov/test, which left a single-instruction diff that no accessor type, field type, or control-flow shape changed. The CIniParser object is 12 bytes and sits at the second EH slot; the CExoString is constructed first (EH state 0), the parser second (state 1).
 */

#include "je_common.h"

// 12-byte string object (buffer, capacity, extra) used for the layout path.
struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;

    CExoStringEx();
    ~CExoStringEx();
    const char* CStr() const;
};

// Method-bearing view of the 16-byte resource reference (je_common.h's CResRef is data only).
class CLayoutResRef {
public:
    void CopyToString(CExoStringEx* pOut) const;
};

// Parses a ".art" style resource from the resource manager.
class CIniParser {
public:
    CIniParser();
    ~CIniParser();
    int32_t LoadResource(const char* szName, uint16_t nResType);

    void* m_pHandle;
    uint32_t m_pad04;
    uint32_t m_pad08;
};

class CRoom {
public:
    virtual ~CRoom();
    void FakePreDestruct();
};

class CArea {
public:
    CLayoutResRef* GetLayoutResRef();
    void OnEnterNewRoom(CRoom* pFrom, CRoom* pTo, int32_t nFlags);
    static void DotArtLoadScene(CIniParser& rIni);

    uint8_t m_pad00[0x1cc];
    int32_t m_bDotArtLoaded;
};

class CCampaign {
public:
    CArea* GetActiveArea();
};

struct CAppManager {
    CCampaign* GetCampaign() { return m_pCampaign; }
    uint8_t m_pad00[0xa0];
    CCampaign* m_pCampaign;
};

extern CAppManager* g_pAppManager;

class CManagerWarriors {
public:
    void RestoreGameScene();

    uint8_t m_pad00[0x88];
    int32_t m_bSceneActive;
    // Read through a volatile-qualified accessor so the guard is not folded into the later tests.
    int32_t IsSceneActive() volatile { return m_bSceneActive; }
    uint8_t m_pad8c[0x0c];
    CRoom* m_pRoom;
};

void CManagerWarriors::RestoreGameScene() {
    if (IsSceneActive()) {
        CArea* pArea = g_pAppManager->m_pCampaign->GetActiveArea();
        if (pArea) {
            if (pArea->m_bDotArtLoaded) {
            CExoStringEx sLayout;
            pArea->GetLayoutResRef()->CopyToString(&sLayout);
            CIniParser ini;
            if (ini.LoadResource(sLayout.CStr(), 0xbcf)) {
                CArea::DotArtLoadScene(ini);
                g_pAppManager->GetCampaign()->GetActiveArea()->OnEnterNewRoom(0, m_pRoom, 0);
            }
            }
        }
    }
    if (m_pRoom) {
        m_pRoom->FakePreDestruct();
        delete m_pRoom;
        m_pRoom = 0;
    }
}

// Function: je_render_005e7a40
// Address:  0x005e7a40 (510 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:15:15.555Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7a40
/*
 * Notes:
 * CAuroraAreaRenderer::LoadLayout (0x005e7a40, 510 bytes) loads and parses an Aurora Engine area layout (.lyt) text resource for a given area name.
 * 
 * Parameters & Key Fields:
 * - this (CAuroraAreaRenderer*): Area renderer instance. m_nRoomCount at offset +0x490 tracks the total number of rooms attached to the area and is returned on completion. Virtual slots invoked: AddRoom at vtable +0x6c and OnLayoutLoaded at vtable +0x90.
 * - szAreaName (const char*): Base resource name of the area layout to load (extension ".lyt" is supplied to RequestResource).
 * 
 * Algorithm & Side Effects:
 * 1. Calls RequestResource(szAreaName, ".lyt", 0, 1); if the resource cannot be opened, returns 0 immediately.
 * 2. Initializes local counters nRoomCount and nTrackCount to 0 and vPos to (0, 0, 0), then iterates over lines returned by GetNextResourceLine() until NULL.
 * 3. Strips leading space (' ') and tab ('\t') characters from each line.
 * 4. When nRoomCount > 0, parses "<roomName> <x> <y> <z>" via sscanf("%s %f%f%f"), registers the room via this->AddRoom(szName, vPos, identityQuat), and decrements nRoomCount.
 * 5. Checks whether the first token matches "roomcount" (case-insensitive via _stricmp) and parses the integer count starting at szLine + 9.
 * 6. When nTrackCount > 0, parses "<trackName> <x> <y> <z>", loads the track model via LoadTrackModel(szName, szName, 0, 0, 0), and if non-null attaches it to this area on layer 3 (CTrackNode::AttachToArea at vtable +0x8c) and positions it via CTrackNode::SetPosition (vtable +0x9c), then decrements nTrackCount.
 * 7. Checks whether the first token matches "trackcount" and parses the integer count starting at szLine + 10.
 * 8. After EOF, releases the resource via DiscardResource(pRes, 0), notifies completion via OnLayoutLoaded(szAreaName), and returns m_nRoomCount.
 * 
 * Compiler & Codegen Notes:
 * - Stack frame reserves 0xb4 bytes with a /GS security cookie guarding the 128-byte szName buffer.
 * - The identity quaternion temporary stores z, y, x = 0.0f before w = 1.0f into the 16-byte stack slot.
 */

#include "je_common.h"
#include <stdio.h>
#include <string.h>

struct Quat {
    float w, x, y, z;
    Quat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
    Quat(float fw, float fx, float fy, float fz) { z = fz; y = fy; x = fx; w = fw; }
};

class CAuroraAreaRenderer;

class CTrackNode {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88();
    virtual void AttachToArea(CAuroraAreaRenderer* pArea, int nLayer);
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual Vector3 SetPosition(Vector3 vPos);
};

extern void* __cdecl RequestResource(const char* szName, const char* szExt, int nParam2, int nParam3);
extern const char* __cdecl GetNextResourceLine();
extern void __cdecl DiscardResource(void* pRes, int nFlag);
extern const char* __cdecl GetFirstToken(const char* szLine);
extern void __cdecl ParseIntValue(const char* szText, int* pOut);
extern CTrackNode* __cdecl LoadTrackModel(const char* szName, const char* szAlias, int nParam2, int nParam3, int nParam4);

class CAuroraAreaRenderer {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68();
    virtual void AddRoom(const char* szRoomName, const Vector3& vPos, const Quat& qRot);
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void OnLayoutLoaded(const char* szAreaName);

    unsigned char m_pad04[0x48C];
    int m_nRoomCount;

    int LoadLayout(const char* szAreaName);
};

int CAuroraAreaRenderer::LoadLayout(const char* szAreaName) {
    void* pRes = RequestResource(szAreaName, ".lyt", 0, 1);
    if (pRes == 0) {
        return 0;
    }

    int nRoomCount = 0;
    int nTrackCount = 0;
    Vector3 vPos;
    vPos.x = 0.0f;
    vPos.y = 0.0f;
    vPos.z = 0.0f;
    char szName[128];

    const char* szLine = GetNextResourceLine();
    while (szLine != 0) {
        while (*szLine == ' ' || *szLine == '\t') {
            szLine++;
        }

        if (nRoomCount > 0) {
            sscanf(szLine, "%s %f%f%f", szName, &vPos.x, &vPos.y, &vPos.z);
            AddRoom(szName, vPos, Quat(1.0f, 0.0f, 0.0f, 0.0f));
            nRoomCount--;
        }

        if (_stricmp("roomcount", GetFirstToken(szLine)) == 0) {
            ParseIntValue(szLine + 9, &nRoomCount);
        }

        if (nTrackCount > 0) {
            sscanf(szLine, "%s %f%f%f", szName, &vPos.x, &vPos.y, &vPos.z);
            CTrackNode* pTrack = LoadTrackModel(szName, szName, 0, 0, 0);
            if (pTrack != 0) {
                pTrack->AttachToArea(this, 3);
                pTrack->SetPosition(vPos);
            }
            nTrackCount--;
        }

        if (_stricmp("trackcount", GetFirstToken(szLine)) == 0) {
            ParseIntValue(szLine + 10, &nTrackCount);
        }

        szLine = GetNextResourceLine();
    }

    DiscardResource(pRes, 0);
    OnLayoutLoaded(szAreaName);
    return m_nRoomCount;
}

// Function: je_game_004b4fa0
// Address:  0x004b4fa0 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:31:19.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b4fa0
/*
 * Notes:
 * CArea::PreloadRoomByName is the companion room-preloading entry point in .\carea.cpp (line 0xEDE) paired immediately after CArea::PreloadRoom (0x004B4E90, line 0xECB), registering a named room's visibility node into the active room's preload list.
 * 
 * Parameters & Layout:
 * - this (ECX): CArea* holding m_nCurrentRoom (int32_t at +0x38), m_pVisibilityGraph (void* at +0x1AC), m_pRooms (CAreaRoom* array at +0x1C4, element stride 0x1B4 bytes), and m_nNumRooms (int32_t at +0x20C).
 * - resRoomName ([esp+4]): const CExoResRef& naming the destination room.
 * - CAreaRoom fields: m_resName (CExoResRef at +0x20) and m_pVisNode (CVisNode* at +0x30).
 * - CVisNode stores its preload node list m_aPreloadNodes at +0x64, whose Add(CVisNode* const&) inserts the resolved room visibility node.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether m_pVisibilityGraph is initialized; if null, logs the SaveVisibilityGraph() warning via g_pExoBase->m_pDebugLogger (at +0x8 of the global CExoBase singleton) citing .\carea.cpp line 0xEDE.
 * 2. Resolves pCurrentRoom = GetRoom(m_nCurrentRoom) with bounds checking [0, m_nNumRooms). Returns 0 if pCurrentRoom or pCurrentRoom->GetVisNode() is null.
 * 3. Scans rooms 0..m_nNumRooms - 1 for GetRoom(i) != NULL && GetRoom(i)->m_resName == resRoomName. On a match, inserts GetRoom(i)->GetVisNode() into pCurrentRoom->GetVisNode()->m_aPreloadNodes and returns 1.
 * 4. Returns 0 if no room matches.
 * 
 * Codegen Details:
 * Inlining CArea::GetRoom and CAreaRoom::GetVisNode matches all 94 instructions identically to its 0x004B4E90 twin, including the 0x1B4 shift-add stride calculation, loop strength reduction, and passing the rvalue visibility node pointer through the parameter stack slot.
 */

class CExoResRef {
public:
    uint32_t m_aData[4];
    int32_t operator==(const CExoResRef& resOther);
};

class CDebugLogger {
public:
    void LogAssert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint32_t m_pad00[2];
    CDebugLogger* m_pDebugLogger;
};

extern CExoBase* g_pExoBase;

class CVisNode;

class CVisNodePtrArray {
public:
    void Add(CVisNode* const& pNode);
};

class CVisNode {
public:
    uint8_t m_pad00[0x64];
    CVisNodePtrArray m_aPreloadNodes;
};

class CAreaRoom {
public:
    uint8_t m_pad00[0x20];
    CExoResRef m_resName;
    CVisNode* m_pVisNode;
    uint8_t m_pad34[0x180];
    CVisNode* GetVisNode() { return m_pVisNode; }
};

class CArea {
public:
    uint8_t m_pad00[0x38];
    int32_t m_nCurrentRoom;
    uint8_t m_pad3C[0x170];
    void* m_pVisibilityGraph;
    uint8_t m_pad1B0[0x14];
    CAreaRoom* m_pRooms;
    uint8_t m_pad1C8[0x44];
    int32_t m_nNumRooms;

    CAreaRoom* GetRoom(int32_t nIndex) {
        if (nIndex >= 0 && nIndex < m_nNumRooms) {
            return &m_pRooms[nIndex];
        }
        return 0;
    }

    int32_t PreloadRoomByName(const CExoResRef& resRoomName);
};

int32_t CArea::PreloadRoomByName(const CExoResRef& resRoomName) {
    if (!m_pVisibilityGraph) {
        g_pExoBase->m_pDebugLogger->LogAssert(
            0xEDE,
            ".\\carea.cpp",
            "CArea::PreloadRoom(): SaveVisibilityGraph() not yet Called! Danger!"
        );
    }

    CAreaRoom* pCurrentRoom = GetRoom(m_nCurrentRoom);
    if (pCurrentRoom && pCurrentRoom->GetVisNode()) {
        for (int32_t i = 0; i < m_nNumRooms; ++i) {
            if (GetRoom(i) && GetRoom(i)->m_resName == resRoomName) {
                pCurrentRoom->GetVisNode()->m_aPreloadNodes.Add(GetRoom(i)->GetVisNode());
                return 1;
            }
        }
    }
    return 0;
}

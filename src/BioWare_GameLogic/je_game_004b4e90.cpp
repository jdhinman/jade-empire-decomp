// Function: je_game_004b4e90
// Address:  0x004b4e90 (262 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:30:40.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b4e90
/*
 * Notes:
 * CArea::PreloadRoom registers a target room's visibility node for preloading from the currently active room inside the area visibility graph (source file .\carea.cpp, line 0xECB).
 * 
 * Parameters & Layout:
 * - this (ECX): CArea* with m_nCurrentRoom (int32_t at +0x38), m_pVisibilityGraph (void* at +0x1AC), m_pRooms (CAreaRoom* array at +0x1C4, element stride 0x1B4 bytes), and m_nNumRooms (int32_t at +0x20C).
 * - resRoomName ([esp+4]): const CExoResRef& naming the room to preload.
 * - CAreaRoom fields: m_resName (CExoResRef at +0x20) and m_pVisNode (CVisNode* at +0x30).
 * - CVisNode contains a pointer array m_aPreloadNodes at +0x64 whose Add(CVisNode* const&) inserts the room's visibility node.
 * 
 * Algorithm & Side Effects:
 * 1. If m_pVisibilityGraph is null, logs a runtime warning/assertion via g_pExoBase->m_pDebugLogger (at +0x8 of the global CExoBase singleton) noting that SaveVisibilityGraph() has not yet been called, then continues.
 * 2. Resolves pCurrentRoom = GetRoom(m_nCurrentRoom) with bounds check [0, m_nNumRooms). If null or pCurrentRoom->GetVisNode() is null, returns 0.
 * 3. Iterates i from 0 to m_nNumRooms - 1, testing GetRoom(i) != NULL and GetRoom(i)->m_resName == resRoomName. On the first match, appends GetRoom(i)->GetVisNode() into pCurrentRoom->GetVisNode()->m_aPreloadNodes and returns 1.
 * 4. Returns 0 if no matching room is found.
 * 
 * Codegen Details:
 * Inlining CArea::GetRoom and CAreaRoom::GetVisNode reproduces all three bounds checks, the shift-add multiplication by 0x1B4 (109*4), strength reduction of the loop offset by 0x1B4 per iteration, and passing the rvalue CVisNode* pointer through the dead parameter stack slot into CVisNodePtrArray::Add.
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

    int32_t PreloadRoom(const CExoResRef& resRoomName);
};

int32_t CArea::PreloadRoom(const CExoResRef& resRoomName) {
    if (!m_pVisibilityGraph) {
        g_pExoBase->m_pDebugLogger->LogAssert(
            0xECB,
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

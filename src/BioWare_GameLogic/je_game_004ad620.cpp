// Function: je_game_004ad620
// Address:  0x004ad620 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:52:38.733Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad620
/*
 * Notes:
 * CArea::FindRoomAtPosition (0x004ad620, 206 B) locates the room/walkmesh tile index containing a world-space query position by casting a vertical ray spanning +/- 1000.0 units along Z against every room mesh in the area.
 * 
 * Parameters & Layout:
 * - this (CArea*): holds CRoomMesh* m_pRooms at +0x1C4 (element stride 0x1B4 / 436 bytes) and int m_nRoomCount at +0x20C.
 * - vPos (const Vector3&): reference to query world position (x, y, z).
 * - Local stack frame (0x3C bytes, no /GS cookie): vEnd at [esp+0x10..0x18] (12 B), vStart at [esp+0x1C..0x24] (12 B), and CRaycastHit sHit at [esp+0x28..0x4B] (36 B / 0x24 B, constructed via 0x004693b0 with args (-1, 1) and m_bHit at +0x00 cleared to 0).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs vertical segment endpoints vStart = (vPos.x, vPos.y, vPos.z + 1000.0f) and vEnd = (vPos.x, vPos.y, vPos.z - 1000.0f).
 * 2. Constructs CRaycastHit sHit(-1, 1) and resets sHit.m_bHit = 0.
 * 3. Iterates i = 0 .. m_nRoomCount - 1, stepping a byte offset by 0x1B4 each iteration, and invokes CRoomMesh::IntersectLine(vStart, vEnd, &sHit) (0x00467cf0) passing both Vector3 endpoints by value (12 bytes each).
 * 4. On the first non-zero intersection result, immediately returns the matching room index i; if no room intersects (or m_nRoomCount <= 0), returns -1.
 * 
 * Codegen Notes:
 * - Typing CRaycastHit's padding as 32-bit ints avoids MSVC 7.1's /GS buffer-cookie heuristic (triggered by char/uint8_t arrays >= 5 bytes), keeping the exact 0x3C stack frame. Declaring vEnd before vStart places vStart at [esp+0x1C] and hoists vStart.y into ebp across the loop, matching all 70 instructions byte-for-byte.
 */

#include "je_common.h"

struct CRaycastHit {
    int m_bHit;          // +0x00
    int m_nField04;      // +0x04
    int m_nField08;      // +0x08
    int m_nField0C;      // +0x0C
    int m_nField10;      // +0x10
    int m_nField14;      // +0x14
    int m_nField18;      // +0x18
    int m_nField1C;      // +0x1C
    int m_nField20;      // +0x20

    CRaycastHit(int nParam1, int nParam2);
};

class CRoomMesh {
public:
    int m_nPad[0x6D]; // 0x1B4 bytes

    int IntersectLine(Vector3 vStart, Vector3 vEnd, CRaycastHit* pHit);
};

class CArea {
public:
    uint8_t m_pad00[0x1C4];
    CRoomMesh* m_pRooms;   // +0x1C4
    uint8_t m_pad1C8[0x44];
    int m_nRoomCount;      // +0x20C

    int FindRoomAtPosition(const Vector3& vPos);
};

int CArea::FindRoomAtPosition(const Vector3& vPos) {
    Vector3 vEnd;
    Vector3 vStart;

    vStart.x = vPos.x;
    vStart.y = vPos.y;
    vStart.z = vPos.z + 1000.0f;

    vEnd.x = vPos.x;
    vEnd.y = vPos.y;
    vEnd.z = vPos.z - 1000.0f;

    CRaycastHit sHit(-1, 1);
    sHit.m_bHit = 0;

    for (int i = 0; i < m_nRoomCount; i++) {
        if (m_pRooms[i].IntersectLine(vStart, vEnd, &sHit)) {
            return i;
        }
    }

    return -1;
}

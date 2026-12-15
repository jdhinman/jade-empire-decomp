// Function: je_game_00444c80
// Address:  0x00444c80 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:44:38.652Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444c80
/*
 * Notes:
 * CArea::GetRoomNodeType (0x00444c80, 76 bytes, BioWare_GameLogic.cpp) queries the 32-bit field at offset +0x24 of a room node inside a CArea. It is the immediate sibling of CArea::GetRoomNodeFlags (0x00444c30, reading +0x20) and CArea::GetRoomNodeProperty (0x00423bc0, reading +0x70).
 * 
 * Parameters and ABI:
 * - __thiscall on CArea (this in ECX, 8 bytes of stack arguments cleaned by ret 0x8).
 * - nNodeIndex ([esp+0x4]): node index passed to CRoomNodeTable::GetNode (0x0046a570).
 * - nRoomIndex ([esp+0x8]): unsigned 32-bit room index validated against the area's room array count.
 * 
 * Struct layout and offsets:
 * - CArea+0x0c (CAreaData* m_pAreaData): area layout/data container.
 * - CAreaData+0x4c (CRoomArray m_aRooms): contiguous array of 0xbc-byte (188-byte) CRoomSlot entries (m_pEntries at +0x4c, uint32_t m_nCount at +0x50).
 * - CRoomSlot+0x00 (CRoom* m_pRoom): pointer to the loaded room instance (null when unoccupied).
 * - CRoom+0x0c (CRoomNodeTable* m_pNodeTable): per-room node table queried via GetNode(nNodeIndex).
 * - CRoomNode+0x24 (uint32_t m_nType): 32-bit type/attribute value returned to the caller.
 * 
 * Algorithm and side effects:
 * - Checks m_pAreaData->m_aRooms.HasRoom(nRoomIndex) (validating nRoomIndex < m_nCount and m_pEntries[nRoomIndex].m_pRoom != NULL); returns 0 if out of range or unloaded.
 * - Loads pTable = m_pAreaData->m_aRooms.GetRoom(nRoomIndex)->m_pNodeTable, invokes pTable->GetNode(nNodeIndex) (0x0046a570), and returns the 32-bit field at +0x24.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 (/O2) inlines both HasRoom and GetRoom, computing the 188-byte slot stride once via ((idx * 3) << 4 - idx) * 4 and reusing the offset in EAX across both checks.
 * - Caching m_pNodeTable in a local pointer avoids tail-duplicating the GetNode call across the inlined bounds check in GetRoom.
 */

#include "je_common.h"

struct CRoomNode {
    unsigned char m_pad00[0x24];
    uint32_t m_nType;
};

class CRoomNodeTable {
public:
    CRoomNode* GetNode(int nNodeIndex);
};

struct CRoom {
    unsigned char m_pad00[0xc];
    CRoomNodeTable* m_pNodeTable;
};

struct CRoomSlot {
    CRoom* m_pRoom;
    unsigned char m_pad04[0xb8];
};

class CRoomArray {
public:
    CRoomSlot* m_pEntries;
    uint32_t m_nCount;

    int HasRoom(uint32_t nRoomIndex) const {
        return (nRoomIndex < m_nCount) && (m_pEntries[nRoomIndex].m_pRoom != 0);
    }
    CRoom* GetRoom(uint32_t nRoomIndex) const {
        if (nRoomIndex < m_nCount) {
            return m_pEntries[nRoomIndex].m_pRoom;
        }
        return 0;
    }
};

struct CAreaData {
    unsigned char m_pad00[0x4c];
    CRoomArray m_aRooms;
};

class CArea {
public:
    unsigned char m_pad00[0xc];
    CAreaData* m_pAreaData;

    uint32_t GetRoomNodeType(int nNodeIndex, uint32_t nRoomIndex);
};

uint32_t CArea::GetRoomNodeType(int nNodeIndex, uint32_t nRoomIndex) {
    if (m_pAreaData->m_aRooms.HasRoom(nRoomIndex)) {
        CRoomNodeTable* pTable = m_pAreaData->m_aRooms.GetRoom(nRoomIndex)->m_pNodeTable;
        return pTable->GetNode(nNodeIndex)->m_nType;
    }
    return 0;
}

// Function: je_game_00444c30
// Address:  0x00444c30 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:43:51.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00444c30
/*
 * Notes:
 * CArea::GetRoomNodeFlags (0x00444c30, 76 bytes, BioWare_GameLogic.cpp) queries the 32-bit field at offset +0x20 of a room node inside a CArea. It is the sibling accessor to CArea::GetRoomNodeProperty (0x00423bc0, which reads offset +0x70) and is invoked by gameplay logic at 0x00445f70 and 0x004bcd90.
 * 
 * Parameters and ABI:
 * - __thiscall on CArea (this in ECX, 8 bytes of stack arguments cleaned by ret 0x8).
 * - nNodeIndex ([esp+0x4]): index forwarded to CRoomNodeTable::GetNode (0x0046a570).
 * - nRoomIndex ([esp+0x8]): unsigned 32-bit room index validated against the area's room array count.
 * 
 * Struct layout and offsets:
 * - CArea+0x0c (CAreaData* m_pAreaData): area layout/data container.
 * - CAreaData+0x4c (CRoomArray m_aRooms): array of 0xbc-byte (188-byte) CRoomSlot entries (m_pEntries at +0x4c, uint32_t m_nCount at +0x50).
 * - CRoomSlot+0x00 (CRoom* m_pRoom): pointer to the loaded room object (null if the slot is unoccupied).
 * - CRoom+0x0c (CRoomNodeTable* m_pNodeTable): per-room node table queried via GetNode(nNodeIndex).
 * - CRoomNode+0x20 (uint32_t m_nFlags): 32-bit flags/attribute field returned to the caller.
 * 
 * Algorithm and side effects:
 * - Calls m_pAreaData->m_aRooms.HasRoom(nRoomIndex) to ensure nRoomIndex < m_nCount and m_pEntries[nRoomIndex].m_pRoom != NULL; returns 0 on failure.
 * - Loads pTable = m_pAreaData->m_aRooms.GetRoom(nRoomIndex)->m_pNodeTable, invokes pTable->GetNode(nNodeIndex) (0x0046a570), and returns the 32-bit word at +0x20.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 (/O2) inlines both HasRoom and GetRoom, computing the 188-byte stride once via ((idx * 3) << 4 - idx) * 4 and reusing it across both bounds checks.
 * - Storing m_pNodeTable in a local pointer prevents tail-duplication of the GetNode call across the inlined GetRoom branch.
 */

#include "je_common.h"

struct CRoomNode {
    unsigned char m_pad00[0x20];
    uint32_t m_nFlags;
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

    uint32_t GetRoomNodeFlags(int nNodeIndex, uint32_t nRoomIndex);
};

uint32_t CArea::GetRoomNodeFlags(int nNodeIndex, uint32_t nRoomIndex) {
    if (m_pAreaData->m_aRooms.HasRoom(nRoomIndex)) {
        CRoomNodeTable* pTable = m_pAreaData->m_aRooms.GetRoom(nRoomIndex)->m_pNodeTable;
        return pTable->GetNode(nNodeIndex)->m_nFlags;
    }
    return 0;
}

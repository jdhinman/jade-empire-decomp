// Function: je_game_0068e4c0
// Address:  0x0068e4c0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:44:10.075Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e4c0
/*
 * Notes:
 * Subsystem & Role:
 * CGameEventPool::CGameEventPool() is the default constructor for a large fixed-buffer pool/queue structure in BioWare_GameLogic.cpp. It initializes the pool's read/write cursors, active item count, and fixed capacity metadata without zeroing the 133,508-byte (0x20984) embedded backing storage.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall constructor (this pointer in ECX, 0 stack arguments, returns this in EAX, plain ret).
 * - CGameEventPool layout:
 *   - +0x00000 .. +0x20983: unsigned char m_aStorage[0x20984] (embedded raw storage block).
 *   - +0x20984: void* m_pWriteCursor (initialized to &m_aStorage[0], i.e., this).
 *   - +0x20988: int m_nActiveCount (initialized to 0).
 *   - +0x2098c: void* m_pReadCursor (initialized to &m_aStorage[0], i.e., this).
 *   - +0x20990: int m_nCapacityLimit (initialized to 30 / 0x1e).
 * 
 * Algorithm & Side Effects:
 * Copies this into EAX for the constructor return value, stores this into both m_pWriteCursor (+0x20984) and m_pReadCursor (+0x2098c), clears m_nActiveCount (+0x20988) to 0, and sets m_nCapacityLimit (+0x20990) to 30. Does not allocate memory or touch the embedded storage array.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) preserves the exact source store order (+0x20984, +0x20988, +0x20990, +0x2098c) using EAX as both the base address and return value, emitting direct immediate stores for 0 and 0x1e with zero stack frame overhead.
 */

class CGameEventPool {
public:
    CGameEventPool();

    unsigned char m_aStorage[0x20984];
    void* m_pWriteCursor;
    int m_nActiveCount;
    void* m_pReadCursor;
    int m_nCapacityLimit;
};

CGameEventPool::CGameEventPool() {
    m_pWriteCursor = m_aStorage;
    m_nActiveCount = 0;
    m_nCapacityLimit = 30;
    m_pReadCursor = m_aStorage;
}

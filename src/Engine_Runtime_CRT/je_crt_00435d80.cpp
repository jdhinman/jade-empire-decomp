// Function: je_crt_00435d80
// Address:  0x00435d80 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:04:41.433Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435d80
/*
 * Notes:
 * CAnimChannelTable::ResetAll (Engine_Runtime_CRT.cpp, 0x00435d80, 98 bytes) resets all 11 fixed 64-byte animation channel slots in the table to their default inactive state and clears the active-slot counters.
 * 
 * Key struct layout (CAnimChannelTable):
 * - m_aSlots (+0x00): Array of 11 SChannelSlot entries, each 0x40 (64) bytes:
 *   - +0x00 m_nSlotId (-1), +0x04 m_nOwnerId (-1), +0x08 m_nState (0), +0x0C m_bFlag (0).
 *   - +0x10 m_fWeight (1.0f / 0x3f800000), +0x14/+0x18 (0), +0x1C m_nMode (1).
 *   - +0x20..+0x38 zeroed, +0x3C m_nExtra (conditionally zeroed when reset ID != -1).
 * - m_nActiveCount (+0x2C0): Active channel counter reset to 0.
 * - m_nLastIndex (+0x2C4): Last-accessed channel index reset to 0.
 * 
 * Algorithm and side effects:
 * Iterates over all 11 slots using a stride-0x40 pointer, initializing IDs to -1, weight to 1.0f, mode to 1, and all remaining fields to 0, then clears m_nActiveCount and m_nLastIndex at +0x2C0 and +0x2C4.
 * 
 * Compiler codegen notes:
 * Inlining SChannelSlot::Reset(-1) reproduces the pointer-offset loop base [ecx+8], countdown ebx=11, and exact field write ordering under MSVC 7.1 /O2.
 */

struct SChannelSlot {
    int m_nSlotId;          // +0x00
    int m_nOwnerId;         // +0x04
    int m_nState;           // +0x08
    uint8_t m_bFlag;        // +0x0C
    uint8_t m_pad0D[3];
    float m_fWeight;        // +0x10
    int m_nField14;         // +0x14
    int m_nField18;         // +0x18
    int m_nMode;            // +0x1C
    int m_nField20;         // +0x20
    int m_nField24;         // +0x24
    int m_nField28;         // +0x28
    int m_nField2C;         // +0x2C
    int m_nField30;         // +0x30
    int m_nField34;         // +0x34
    int m_nField38;         // +0x38
    int m_nExtra;           // +0x3C

    void Reset(int nDefaultId)
    {
        m_nSlotId = nDefaultId;
        m_nOwnerId = -1;
        m_nState = 0;
        m_bFlag = 0;
        m_fWeight = 1.0f;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nMode = 1;
        m_nField20 = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2C = 0;
        m_nField30 = 0;
        m_nField38 = 0;
        m_nField34 = 0;
        if (nDefaultId != -1) {
            m_nExtra = 0;
        }
    }
};

class CAnimChannelTable {
public:
    SChannelSlot m_aSlots[11]; // +0x00 .. +0x2C0
    int m_nActiveCount;        // +0x2C0
    int m_nLastIndex;          // +0x2C4

    void ResetAll();
};

void CAnimChannelTable::ResetAll()
{
    for (int i = 0; i < 11; ++i) {
        m_aSlots[i].Reset(-1);
        if (m_aSlots[i].m_nSlotId != -1) {
            m_aSlots[i].m_nExtra = 0;
        }
    }
    m_nActiveCount = 0;
    m_nLastIndex = 0;
}

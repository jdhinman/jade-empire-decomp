// Function: je_render_00594b80
// Address:  0x00594b80 (199 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:51:27.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594b80
/*
 * Notes:
 * Constructor CInputKeyMapper::CInputKeyMapper() in the input/render subsystem (0x00594b80, 199 bytes, __thiscall returning this in eax).
 * 
 * Role and Algorithm:
 * Initializes a CInputKeyMapper instance in three stages:
 * 1. Copies 36 12-byte default key-binding records (m_nActionId, m_nPrimaryKey, m_nSecondaryKey) from the global table g_aDefaultKeyMappings (0x00703298..0x00703448) into this->m_aKeyMappings[0..35] (offsets 0x000..0x1AF).
 * 2. Initializes scalar configuration fields: m_nField1B0 (0x1B0), m_nField1BC (0x1BC), m_nField1C4 (0x1C4), and m_nField1C8 (0x1C8) to 0; m_nField1C0 (0x1C0) to 2; and m_nField1B4 (0x1B4) and m_nField1B8 (0x1B8) to 5.
 * 3. Calls SInputBuffers::Clear() (starting at offset 0x1CC), which zeros m_nField1CC (0x1CC) and clears six input-state arrays via memset: two 256-byte key state buffers at 0x328 and 0x428 (64 DWORDs each), two 16-byte mouse state buffers at 0x528 and 0x538 (4 DWORDs each), and two 80-byte slot state buffers at 0x548 and 0x598 (20 DWORDs each). The 0x158-byte region at 0x1D0..0x327 is intentionally left uninitialized here.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 lowers the 36-element copy loop using a relative difference pointer (sub esi, edx) and two advancing pointers (+0x0C per iteration). Grouping m_nField1CC and the six memset calls inside an inline SInputBuffers::Clear() method prevents the optimizer from hoisting the 0x1CC zero-store ahead of the 0x1C0/0x1B4/0x1B8 stores, matching the exact scheduling before the intrinsic rep stosd / 4-DWORD unrolled zeroing sequences.
 */

#include <string.h>

struct SKeyMappingEntry {
    int m_nActionId;
    int m_nPrimaryKey;
    int m_nSecondaryKey;
};

extern SKeyMappingEntry g_aDefaultKeyMappings[36];

struct SInputBuffers {
    int m_nField1CC;
    unsigned char m_pad1D0[0x158];
    unsigned int m_aKeyStatesA[64];
    unsigned int m_aKeyStatesB[64];
    unsigned int m_aMouseStatesA[4];
    unsigned int m_aMouseStatesB[4];
    unsigned int m_aSlotStatesA[20];
    unsigned int m_aSlotStatesB[20];

    void Clear() {
        m_nField1CC = 0;
        memset(m_aKeyStatesA, 0, sizeof(m_aKeyStatesA));
        memset(m_aKeyStatesB, 0, sizeof(m_aKeyStatesB));
        memset(m_aMouseStatesA, 0, sizeof(m_aMouseStatesA));
        memset(m_aMouseStatesB, 0, sizeof(m_aMouseStatesB));
        memset(m_aSlotStatesA, 0, sizeof(m_aSlotStatesA));
        memset(m_aSlotStatesB, 0, sizeof(m_aSlotStatesB));
    }
};

class CInputKeyMapper {
public:
    SKeyMappingEntry m_aKeyMappings[36];
    int m_nField1B0;
    int m_nField1B4;
    int m_nField1B8;
    int m_nField1BC;
    int m_nField1C0;
    int m_nField1C4;
    int m_nField1C8;
    SInputBuffers m_buffers;

    CInputKeyMapper();
};

CInputKeyMapper::CInputKeyMapper() {
    for (int i = 0; i < 36; ++i) {
        m_aKeyMappings[i].m_nActionId = g_aDefaultKeyMappings[i].m_nActionId;
        m_aKeyMappings[i].m_nPrimaryKey = g_aDefaultKeyMappings[i].m_nPrimaryKey;
        m_aKeyMappings[i].m_nSecondaryKey = g_aDefaultKeyMappings[i].m_nSecondaryKey;
    }

    m_nField1B0 = 0;
    m_nField1BC = 0;
    m_nField1C4 = 0;
    m_nField1C8 = 0;
    m_nField1C0 = 2;
    m_nField1B4 = 5;
    m_nField1B8 = 5;
    m_buffers.Clear();
}

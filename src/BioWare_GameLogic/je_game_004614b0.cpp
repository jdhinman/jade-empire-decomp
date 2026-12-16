// Function: je_game_004614b0
// Address:  0x004614b0 (386 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:44:20.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004614b0
/*
 * Notes:
 * CGameAreaObjectRegistry::FindObjectByType (0x004614B0, 444 bytes) is a __thiscall dispatcher in BioWare_GameLogic.cpp (called from 0x004AD720) that routes an object query to one of nine per-type CObjectList members based on the requested Aurora object type enum, returning a CObjectId handle by value.
 * 
 * Class Layout & Parameters:
 * - this (ecx): CGameAreaObjectRegistry instance containing nine consecutive 0x18-byte CObjectList members starting at +0x34:
 *   - +0x34: type 2
 *   - +0x4c: type 4
 *   - +0x64: type 9
 *   - +0x7c: type 11
 *   - +0x94: type 12
 *   - +0xac: type 13
 *   - +0xc4: type 8
 *   - +0xdc: type 14
 *   - +0xf4: type 15
 * - Stack parameters (ret 0x18): hidden CObjectId* return slot (esp+0x4), unused int (esp+0x8), query key/filter nArg2 (esp+0xc), nObjectType (esp+0x10), nArg4 (esp+0x14), and nArg5 (esp+0x18).
 * 
 * Behavior & Compiler Codegen:
 * MSVC 7.1 compiles the switch over nObjectType in [2..15] into a 14-entry dense jump table at 0x00461634 (subtracting 2 and bounds-checking against 0xd). Each valid case forwards (nArg2, nArg4, nArg5, 0) to CObjectList::FindNearest (0x00460D60) on the corresponding list member, writing directly into the caller's hidden CObjectId return slot via NRVO. Unhandled types (3, 5, 6, 7, 10, or out-of-range) jump to default, which copy-constructs the returned CObjectId from g_oidInvalid (0x0075B394, value 0xFFFFFFFF) using CObjectId's self-assignment-guarded copy constructor.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CObjectList {
    unsigned char m_pad00[0x18];
    CObjectId FindNearest(int nArg2, int nArg4, int nArg5, int nFlag);
};

extern CObjectId g_oidInvalid;

class CGameAreaObjectRegistry {
public:
    unsigned char m_pad00[0x34];
    CObjectList m_listType2;   // +0x34
    CObjectList m_listType4;   // +0x4c
    CObjectList m_listType9;   // +0x64
    CObjectList m_listType11;  // +0x7c
    CObjectList m_listType12;  // +0x94
    CObjectList m_listType13;  // +0xac
    CObjectList m_listType8;   // +0xc4
    CObjectList m_listType14;  // +0xdc
    CObjectList m_listType15;  // +0xf4

    CObjectId FindObjectByType(int nUnused, int nArg2, int nObjectType, int nArg4, int nArg5);
};

CObjectId CGameAreaObjectRegistry::FindObjectByType(int nUnused, int nArg2, int nObjectType, int nArg4, int nArg5) {
    switch (nObjectType) {
    case 2:
        return m_listType2.FindNearest(nArg2, nArg4, nArg5, 0);
    case 4:
        return m_listType4.FindNearest(nArg2, nArg4, nArg5, 0);
    case 12:
        return m_listType12.FindNearest(nArg2, nArg4, nArg5, 0);
    case 13:
        return m_listType13.FindNearest(nArg2, nArg4, nArg5, 0);
    case 9:
        return m_listType9.FindNearest(nArg2, nArg4, nArg5, 0);
    case 11:
        return m_listType11.FindNearest(nArg2, nArg4, nArg5, 0);
    case 8:
        return m_listType8.FindNearest(nArg2, nArg4, nArg5, 0);
    case 14:
        return m_listType14.FindNearest(nArg2, nArg4, nArg5, 0);
    case 15:
        return m_listType15.FindNearest(nArg2, nArg4, nArg5, 0);
    default:
        return g_oidInvalid;
    }
}

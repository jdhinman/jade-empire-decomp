// Function: je_game_00479d40
// Address:  0x00479d40 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:15.474Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479d40
/*
 * Notes:
 * Subsystem & Role:
 * Entity area-ID accessor CGameEntity::GetAreaId in BioWare_GameLogic.cpp. Queries the entity's current area via virtual slot 31 (vtable offset +0x7C, GetArea()); if non-null, calls GetArea() again and returns its uint32_t field at offset +0x58, otherwise returns 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameEntity* with virtual CGameArea* GetArea() at vtable +0x7C (slot 31).
 * - CGameArea::m_nAreaId (+0x58): uint32_t identifier returned when area is present.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and calls virtual GetArea(); returns 0 if NULL.
 * 2. Invokes virtual GetArea() a second time and returns [eax+0x58].
 * 
 * Compiler Codegen Notes:
 * Writing if (GetArea() != 0) return GetArea()->m_nAreaId; reproduces the exact dual virtual call sequence across all 15 instructions.
 */

struct CGameArea {
    unsigned char m_pad00[0x58];
    uint32_t m_nAreaId;
};

class CGameEntity {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30();
    virtual CGameArea* GetArea();

    uint32_t GetAreaId();
};

uint32_t CGameEntity::GetAreaId() {
    if (GetArea() != 0) {
        return GetArea()->m_nAreaId;
    }
    return 0;
}

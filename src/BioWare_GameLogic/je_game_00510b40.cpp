// Function: je_game_00510b40
// Address:  0x00510b40 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:29:51.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00510b40
/*
 * Notes:
 * CGameRecordEntry::CGameRecordEntry (VA 0x00510b40, 45 bytes) is a __thiscall default constructor in `BioWare_GameLogic.cpp` that zero-initializes two 16-byte subobjects and a 32-bit flag field while default-constructing an embedded `CExoString` member at offset 0x24.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the `CGameRecordEntry` instance being constructed; returned in `eax`.
 * - `this + 0x00..0x0c`: First 16-byte four-dword subobject (`m_primaryRange`), default-constructed to all zeros.
 * - `this + 0x10..0x1c`: Second 16-byte four-dword subobject (`m_secondaryRange`), default-constructed to all zeros.
 * - `this + 0x20`: 32-bit integer field (`m_nFlags`), assigned `0` in the constructor body.
 * - `this + 0x24`: Embedded `CExoString` (`m_sLabel`), constructed via `CExoString::CExoString()` (VA 0x00653480).
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `esi` and `edi`, caches `this` in `esi`, and zeroes `edi` (`xor edi, edi`).
 * 2. Stores `edi` across `+0x00..+0x1c`, invokes `CExoString::CExoString()` on `this + 0x24`, then stores `edi` to `+0x20`.
 * 3. Restores `edi`/`esi` and returns `this` in `eax`.
 * 
 * Compiler Codegen:
 * - Modeling `+0x00..+0x0c` and `+0x10..+0x1c` as two default-constructed 16-byte subobjects reproduces MSVC 7.1's exact scheduling of `lea ecx, [esi+0x24]` between the `+0x0c` and `+0x10` stores, while assigning `m_nFlags = 0` in the constructor body keeps `edi` live across the call and places the `+0x20` store immediately afterward.
 */

class CExoStringMember {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoStringMember();
};

struct CGameSlotRange {
    int m_nField0;
    int m_nField1;
    int m_nField2;
    int m_nField3;

    CGameSlotRange()
        : m_nField0(0),
          m_nField1(0),
          m_nField2(0),
          m_nField3(0)
    {
    }
};

class CGameRecordEntry {
public:
    CGameSlotRange m_primaryRange;
    CGameSlotRange m_secondaryRange;
    int m_nFlags;
    CExoStringMember m_sLabel;

    CGameRecordEntry();
};

CGameRecordEntry::CGameRecordEntry() {
    m_nFlags = 0;
}

// Function: je_anim_004fe960
// Address:  0x004fe960 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:42:07.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe960
/*
 * Notes:
 * Waypoint GFF loader (`CNWSWaypoint::LoadWaypoint`, `__thiscall`, `ret 0x8`) that deserializes base object state followed by map-note metadata from a GFF resource struct.
 * 
 * Parameters & Layout:
 * - `pResGFF` (`CResGFF*`), `pResStruct` (`CResStruct*`): GFF archive and current waypoint struct.
 * - Base class `CNWSObject` occupies `+0x00..+0x3f`; `CNWSObject::LoadFromGFF(pResGFF, pResStruct)` is invoked first. If it returns `0`, `LoadWaypoint` exits immediately with `0` before constructing any EH-tracked temporaries.
 * - `m_sMapNote` (`+0x40`, 20-byte `CExoLocString`): embedded 12-byte `CExoStringEx` (`+0x40`), `m_nStrRef` (`+0x4c`), and `m_nUnknown` (`+0x50`).
 * - `m_bMapNoteEnabled` (`+0x54`, `int32_t`), `m_bMapNoteDisplay` (`+0x58`, `int32_t`), `m_nMapNoteType` (`+0x5c`, `int32_t`).
 * 
 * Algorithm & Codegen:
 * - Reads `"MapNote"` via `CResGFF::ReadFieldCExoLocString` (returning a 20-byte `CExoLocString` by value via hidden return pointer) with a default-constructed `CExoLocString` (`m_nStrRef = -1`, `m_nUnknown = 1`).
 * - Explicit inline `CExoLocString::operator=` copies `m_nStrRef` before invoking `CExoStringEx::operator=` (`mov [ecx+0xc], eax`) and then copies `m_nUnknown` (`+0x50`). Both temporaries unwind via `~CExoStringEx()` under MSVC 7.1 `/EHsc` states 0 and 1.
 * - Reads `"MapNoteEnabled"` and `"MapNoteDisplay"` via `ReadFieldBYTE` (zero-extended into `int32_t`) and `"MapNoteType"` via `ReadFieldINT`, returning `1`.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocatorId;

    CExoStringEx();
    ~CExoStringEx();
    CExoStringEx& operator=(const CExoStringEx& other);
};

struct CExoLocString {
    CExoStringEx m_sString;
    int32_t m_nStrRef;
    int32_t m_nUnknown;

    CExoLocString() : m_sString(), m_nStrRef(-1), m_nUnknown(1) {}
    CExoLocString& operator=(const CExoLocString& other) {
        m_nStrRef = other.m_nStrRef;
        m_sString = other.m_sString;
        m_nUnknown = other.m_nUnknown;
        return *this;
    }
};

struct CResStruct;

struct CResGFF {
    CExoLocString ReadFieldCExoLocString(CResStruct* pResStruct, const char* szLabel, int32_t* pSuccess, const CExoLocString& sDefault);
    uint8_t ReadFieldBYTE(CResStruct* pResStruct, const char* szLabel, int32_t* pSuccess, uint8_t nDefault);
    int32_t ReadFieldINT(CResStruct* pResStruct, const char* szLabel, int32_t* pSuccess, int32_t nDefault);
};

struct CNWSObject {
    uint8_t m_pad00[0x40];
    int32_t LoadFromGFF(CResGFF* pResGFF, CResStruct* pResStruct);
};

struct CNWSWaypoint : public CNWSObject {
    CExoLocString m_sMapNote;
    int32_t m_bMapNoteEnabled;
    int32_t m_bMapNoteDisplay;
    int32_t m_nMapNoteType;

    int32_t LoadWaypoint(CResGFF* pResGFF, CResStruct* pResStruct);
};

int32_t CNWSWaypoint::LoadWaypoint(CResGFF* pResGFF, CResStruct* pResStruct) {
    int32_t bSuccess = 1;
    if (!CNWSObject::LoadFromGFF(pResGFF, pResStruct)) {
        return 0;
    }

    m_sMapNote = pResGFF->ReadFieldCExoLocString(pResStruct, "MapNote", &bSuccess, CExoLocString());
    m_bMapNoteEnabled = pResGFF->ReadFieldBYTE(pResStruct, "MapNoteEnabled", &bSuccess, 0);
    m_bMapNoteDisplay = pResGFF->ReadFieldBYTE(pResStruct, "MapNoteDisplay", &bSuccess, 0);
    m_nMapNoteType = pResGFF->ReadFieldINT(pResStruct, "MapNoteType", &bSuccess, 0);

    return 1;
}

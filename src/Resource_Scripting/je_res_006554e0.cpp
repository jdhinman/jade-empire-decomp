// Function: je_res_006554e0
// Address:  0x006554e0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T04:59:56.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006554e0
/*
 * Notes:
 * Extracts the 16-character BioWare CResRef identifier (+0x00..+0x0F) and 16-bit resource type code (+0x1A, corresponding to Aurora/Odyssey .ncs, .utc, .mdl, .2da, and .erf resource IDs) from a resource directory cursor's active entry (+0x14). Modders inspecting KEY/BIF or ERF archive iterators must ensure both output pointers are non-null and that m_pCurrentEntry (+0x14) points to a valid directory entry before invoking this getter.
 */

#include "je_common.h"

struct BioResDirectoryEntry {
    CResRef resRef;
    uint8_t pad10[0x0A];
    uint16_t resType;
};

struct BioResourceCursor {
    uint8_t pad00[0x14];
    BioResDirectoryEntry* currentEntry;

    void sub_006554e0(CResRef* outResRef, uint16_t* outResType);
};

void BioResourceCursor::sub_006554e0(CResRef* outResRef, uint16_t* outResType) {
    *outResRef = currentEntry->resRef;
    *outResType = currentEntry->resType;
}

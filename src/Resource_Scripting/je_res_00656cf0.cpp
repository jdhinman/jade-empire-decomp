// Function: je_res_00656cf0
// Address:  0x00656cf0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:41.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656cf0
/*
 * Notes:
 * CExoResMan::RemoveEncapsulatedResourceFile (VA 0x00656cf0, 15 bytes, Resource_Scripting.cpp / exoresman.cpp) is a thin __thiscall wrapper on BioWare's Aurora/Odyssey resource manager class CExoResMan that unregisters an encapsulated resource archive (ERF/MOD/RIM/SAV) by delegating to CExoResMan::RemoveKeyTable (VA 0x00655d80, which logs "CExoResMan::RemoveKeyTable(): Key Table Not Found" from ".\exoresman.cpp").
 * 
 * Parameters & Calling Convention:
 * - Implicit `this` pointer in ECX (`CExoResMan*`), preserved untouched and forwarded directly to RemoveKeyTable.
 * - `const CExoString& sName` (`[esp+0x4]`): resource archive name/alias to locate and remove.
 * - Returns `int` in EAX (non-zero on successful removal, zero if the key table was not found).
 * 
 * Algorithm & Key Table Types:
 * RemoveKeyTable dispatches on its second parameter (`nKeyTableType`, 1..4) across the four CExoLinkedList key-table buckets stored at `this+0x10` (fixed/KEY, type 1), `this+0x1C` (encapsulated/ERF/RIM, type 2), `this+0x28` (directory, type 3), and `this+0x34` (resource image, type 4). This wrapper passes type `2` (`push 0x2; push eax; call RemoveKeyTable; ret 0x4`).
 * 
 * Codegen Notes:
 * Because the callee cleans 8 bytes of stack arguments (`ret 0x8`) while this wrapper cleans 4 bytes (`ret 0x4`), MSVC 7.1 cannot emit a tail jump and instead emits a direct call followed by `ret 0x4` with zero frame overhead.
 */

#include "je_common.h"

class CExoResMan {
public:
    int RemoveKeyTable(const CExoString& sName, uint32_t nKeyTableType);
    int RemoveEncapsulatedResourceFile(const CExoString& sName);
};

int CExoResMan::RemoveEncapsulatedResourceFile(const CExoString& sName) {
    return RemoveKeyTable(sName, 2);
}

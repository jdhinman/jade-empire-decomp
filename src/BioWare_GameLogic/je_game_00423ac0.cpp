// Function: je_game_00423ac0
// Address:  0x00423ac0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:12:49.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423ac0
/*
 * Notes:
 * CResGFF::WriteFieldVECTOR(CResStruct* pStruct, const Vector3& vValue, char* sFieldLabel, const Vector3& vDefault) is a delta-compression overload of the Aurora Engine GFF vector writer in BioWare_GameLogic.cpp. Used during savegame and object serialization, it omits writing a 12-byte GFF VECTOR field (type 0x11) when the vector matches a caller-supplied default value, reducing serialized GFF file size.
 * 
 * Parameters:
 * - `this` (ECX): pointer to the `CResGFF` writer instance.
 * - `pStruct` (`[esp+0x4]`): target `CResStruct` within the GFF hierarchy.
 * - `vValue` (`[esp+0x8]`): reference to the `Vector3` value to serialize.
 * - `sFieldLabel` (`[esp+0xC]`): null-terminated GFF field label string.
 * - `vDefault` (`[esp+0x10]`): reference to the default `Vector3` for comparison.
 * 
 * Algorithm and side effects:
 * Compares `vValue == vDefault` via the `__cdecl` `operator==(const Vector3&, const Vector3&)` helper (exact IEEE-754 component-wise x/y/z equality). If equal, skips the write and immediately returns `1` (success) without mutating the GFF structure. Otherwise delegates to the 3-argument `CResGFF::WriteFieldVECTOR(pStruct, vValue, sFieldLabel)` and returns its status code.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), `this` is preserved in ESI and `vValue` in EDI across the `__cdecl` equality call (`add esp, 0x8`). On the equal fast path, the compiler emits an inline epilogue (`pop edi; mov eax, 1; pop esi; ret 0x10`); on the unequal path, it reloads `sFieldLabel` and `pStruct` from the stack, calls the 3-argument member overload, and returns its EAX result with `ret 0x10`.
 */

#include "je_common.h"

int operator==(const Vector3& a, const Vector3& b);

struct CResStruct;

class CResGFF {
public:
    int WriteFieldVECTOR(CResStruct* pStruct, const Vector3& vValue, char* sFieldLabel);
    int WriteFieldVECTOR(CResStruct* pStruct, const Vector3& vValue, char* sFieldLabel, const Vector3& vDefault);
};

int CResGFF::WriteFieldVECTOR(CResStruct* pStruct, const Vector3& vValue, char* sFieldLabel, const Vector3& vDefault) {
    if (vValue == vDefault) {
        return 1;
    }
    return WriteFieldVECTOR(pStruct, vValue, sFieldLabel);
}

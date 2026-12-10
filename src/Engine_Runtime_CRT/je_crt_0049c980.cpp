// Function: je_crt_0049c980
// Address:  0x0049c980 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:38:31.260Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049c980
/*
 * Notes:
 * CScriptEngineStructManager::DestroyEngineStructure (VA 0x0049c980, 103 bytes, Engine_Runtime_CRT.cpp) implements the NWScript VM callback that destroys heap-allocated engine structure objects (`effect`, `event`, `location`) by type tag.
 * 
 * Parameters & Layout:
 * - `this` (ECX, unused): `CVirtualMachineCmdImplementer` / engine structure manager (`ret 0x8`).
 * - `nStructType` (stack +0x04, EAX): NWScript engine structure type ID (`0` = `CGameEffect`, `1` = `CScriptEvent`, `2` = `CScriptLocation`).
 * - `pStructure` (stack +0x08, ESI): Opaque pointer to the heap-allocated engine structure to destroy (safely ignored if null).
 * 
 * Algorithm & Side Effects:
 * 1. If `nStructType == 0`, invokes `delete (CGameEffect*)pStructure` (`~CGameEffect` at 0x50f7d0 + `operator delete` at 0x6b2306).
 * 2. Else if `nStructType == 2`, invokes `delete (CScriptLocation*)pStructure` (`~CScriptLocation` at 0x5e5400 + `operator delete`).
 * 3. Else if `nStructType == 1`, invokes `delete (CScriptEvent*)pStructure` (`~CScriptEvent` at 0x478fe0 + `operator delete`).
 * 
 * Modding & Codegen Notes:
 * The `if (0) ... else if (2) ... else if (1)` branch order matches the exact comparison sequence (`test eax,eax`, `cmp eax,2`, `cmp eax,1`) and inline epilogues emitted by MSVC 7.1. Relevant for NWScript engine-structure extension mods.
 */

#include "je_common.h"

class CGameEffect {
public:
    ~CGameEffect();
};

class CScriptLocation {
public:
    ~CScriptLocation();
};

class CScriptEvent {
public:
    ~CScriptEvent();
};

class CScriptEngineStructManager {
public:
    void DestroyEngineStructure(int nStructType, void* pStructure);
};

void CScriptEngineStructManager::DestroyEngineStructure(int nStructType, void* pStructure) {
    if (nStructType == 0) {
        delete (CGameEffect*)pStructure;
    } else if (nStructType == 2) {
        delete (CScriptLocation*)pStructure;
    } else if (nStructType == 1) {
        delete (CScriptEvent*)pStructure;
    }
}

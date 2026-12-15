// Function: je_game_004c66a0
// Address:  0x004c66a0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:15:09.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c66a0
/*
 * Notes:
 * CCreature::GetScript (VA 0x004c66a0, 73 bytes, BioWare_GameLogic.cpp / CCreature.h line 1059) retrieves a script identifier from a creature's static resource object table by event slot index.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CCreature*`): Creature entity instance. Offset `0x1c` holds `CCreatureStaticResObject* m_pStaticResObject`, pointing to the shared static template/resource record for the creature.
 * - `nScriptIndex` (`[esp+0x8]`, `int`): Zero-based index into the creature's script table at `m_pStaticResObject + 0x11c` (`uint32_t m_aScripts[]`), where each 4-byte entry stores a script resource/handle ID.
 * - Global `g_pAppManager` (`0x0076c588`): Application/engine manager singleton; offset `0x08` holds `CDebugSystem* m_pDebug`, whose `Assert(int nLine, const char* sFile, const char* sMessage)` method (`0x006531f0`) reports diagnostic assertions.
 * 
 * Algorithm & Edge Cases:
 * - Checks `m_pStaticResObject == NULL`. If null, logs a debug assertion (`"CCreature::GetScript() Static CResObject NULL"` at `c:\backup\bioware\jadepc\warriors\CCreature.h`, line `0x423` / 1059). Note that the check does not early-return on null; execution continues to dereference `m_pStaticResObject->m_aScripts[nScriptIndex]`, so callers must ensure static resource binding has completed before querying creature scripts.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) saves `this` in `esi` across the conditional `Assert` call and tail-duplicates the 5-instruction epilogue (`mov / mov / mov / pop esi / ret 4`) on both the fallthrough (post-assert) and `jne` (non-null fast) paths, using `ecx`/`edx` after the call and `eax`/`ecx` on the fast path.
 */

#include "je_common.h"

class CDebugSystem {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CAppManager {
public:
    unsigned char m_pad00[0x8];
    CDebugSystem* m_pDebug;
};

extern CAppManager* g_pAppManager;

struct CCreatureStaticResObject {
    unsigned char m_pad00[0x11c];
    uint32_t m_aScripts[16];
};

class CCreature {
public:
    unsigned char m_pad00[0x1c];
    CCreatureStaticResObject* m_pStaticResObject;

    uint32_t GetScript(int nScriptIndex);
};

uint32_t CCreature::GetScript(int nScriptIndex) {
    if (m_pStaticResObject == 0) {
        g_pAppManager->m_pDebug->Assert(
            0x423,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetScript() Static CResObject NULL"
        );
    }
    return m_pStaticResObject->m_aScripts[nScriptIndex];
}

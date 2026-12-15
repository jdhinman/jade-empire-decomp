// Function: je_game_004b2c80
// Address:  0x004b2c80 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:15:10.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2c80
/*
 * Notes:
 * Subsystem & Role:
 * Area script-slot accessor in BioWare_GameLogic.cpp (`CArea::GetScript`, defined inline in BioWare header `c:\backup\bioware\jadepc\warriors\carea.h` at line 321). Retrieves a 32-bit script handle/ID from the area's static resource object (`CResAreaObject`) by script slot index, asserting via `CExoDebug` if the backing resource object pointer is NULL.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` (`CArea*`) passed in ECX and one 32-bit stack argument `int32_t nScriptIndex` (`[esp+0x04]` on entry, cleaned via `ret 0x4`). Returns a `uint32_t` script resource/ID value in EAX.
 * 
 * Key Struct Offsets & Fields:
 * - `CArea + 0x1C`: `CResAreaObject* m_pResObject` — pointer to the area's static `CResObject` backing store.
 * - `CResAreaObject + 0xA0`: `uint32_t m_aScripts[]` — contiguous 4-byte-strided array of area event script identifiers indexed by `nScriptIndex`.
 * - Global `g_pExoBase`: Aurora engine base singleton; `g_pExoBase + 0x08` holds `CExoDebug* m_pExoDebug`.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Checks `m_pResObject == NULL`. If NULL, calls `g_pExoBase->m_pExoDebug->Assert(321, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetScript() Static CResObject NULL")`.
 * 2. Reloads `m_pResObject` and returns `m_pResObject->m_aScripts[nScriptIndex]` (`[m_pResObject + nScriptIndex*4 + 0xA0]`).
 * Note that the assertion does not early-return on NULL, so continuing past a triggered assertion with a still-NULL `m_pResObject` would dereference `NULL + 0xA0 + nScriptIndex*4`. No bounds check is performed on `nScriptIndex`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) preserves `this` in `esi` across the conditional `Assert` call and duplicates the 5-instruction return sequence (`mov reg1, [esi+0x1c]; mov reg2, [esp+0x8]; mov eax, [reg1+reg2*4+0xa0]; pop esi; ret 0x4`) into both the post-assert fallthrough path (using `ecx`/`edx`) and the fast non-NULL branch (using `eax`/`ecx`), avoiding a jump back from the slow assert path.
 */

#include <stddef.h>

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* pFileName, const char* pMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CResAreaObject {
    unsigned char m_pad00[0xA0];
    uint32_t m_aScripts[16];
};

class CArea {
public:
    unsigned char m_pad00[0x1C];
    CResAreaObject* m_pResObject;

    uint32_t GetScript(int32_t nScriptIndex);
};

uint32_t CArea::GetScript(int32_t nScriptIndex) {
    if (m_pResObject == NULL) {
        g_pExoBase->m_pExoDebug->Assert(
            321,
            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
            "CArea::GetScript() Static CResObject NULL");
    }
    return m_pResObject->m_aScripts[nScriptIndex];
}

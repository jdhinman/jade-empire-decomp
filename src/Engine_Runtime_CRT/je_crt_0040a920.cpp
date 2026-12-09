// Function: je_crt_0040a920
// Address:  0x0040a920 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:29:38.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a920
/*
 * Notes:
 * Maps an input control identifier (`0..43`) to its input control category (`CExoInputClass::GetControlType`), logging an error and returning `-1` for unrecognized identifiers.
 * 
 * Subsystem & Signature:
 * - Part of the BioWare Aurora input layer (`Engine_Runtime_CRT.cpp` / `c:\backup\bioware\jadepc\commoninclude\../exoinput/inputclass.h`, line `266` / `0x10a`), called across input binding helpers (`0x00667020`..`0x006671b0`).
 * - `__thiscall int CExoInputClass::GetControlType(int nControlId)` (`ret 0x4`).
 * - Reports unrecognized IDs via `g_pExoBase->m_pDebug->WriteToErrorFile(266, file, "Unrecognized control_id")` (`0x005a3290`, `g_pExoBase` at `0x0076c588`, `m_pDebug` at `+0x8`).
 * 
 * Mapping Table:
 * - Cases `0..3`: returns `1`.
 * - Cases `4..11`, `14..15`, `20..43`: returns `4`.
 * - Cases `12..13`: returns `3`.
 * - Cases `16..19`: returns `0`.
 * - Any other value (`> 43` or `< 0`): sets `nResult = -1`, logs the debug error, and returns `-1`.
 * 
 * Compiler Codegen Notes:
 * - Declaring `int nResult;` uninitialized and setting `nResult = -1;` inside `default:` before `WriteToErrorFile` shrink-wraps `push esi; or esi, 0xffffffff` into the default block and produces the exact 44-byte indirect lookup table (`0x0040a98c`) + 4-entry jump table (`0x0040a97c`) (24/24 exact).
 */

#include "je_common.h"

struct CExoDebug {
    void WriteToErrorFile(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoInputClass {
    int GetControlType(int nControlId);
};

int CExoInputClass::GetControlType(int nControlId) {
    int nResult;
    switch (nControlId) {
    case 0:
    case 1:
    case 2:
    case 3:
        nResult = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 14:
    case 15:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        nResult = 4;
        break;
    case 12:
    case 13:
        nResult = 3;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
        nResult = 0;
        break;
    default:
        nResult = -1;
        g_pExoBase->m_pDebug->WriteToErrorFile(
            266,
            "c:\\backup\\bioware\\jadepc\\commoninclude\\../exoinput/inputclass.h",
            "Unrecognized control_id"
        );
        break;
    }
    return nResult;
}

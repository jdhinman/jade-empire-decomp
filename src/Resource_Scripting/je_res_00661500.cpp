// Function: je_res_00661500
// Address:  0x00661500 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:26:20.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661500
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CExoEncapsulatedFile::LoadHeader` in the BioWare Aurora resource file subsystem (`exoresfile.cpp`). Because encapsulated ERF/MOD/SAV archives load their headers inside `OpenFile()`, calling `LoadHeader()` directly triggers a BioWare engine assertion and returns failure (`0`).
 * 
 * Parameters and globals:
 * Uses `__thiscall` with `this` (`CExoEncapsulatedFile*`) in `ecx` (unused) and no stack parameters (`ret`).
 * - `g_pExoBase` (VA 0x0076C588): global `CExoBase*` singleton pointer.
 * - `g_pExoBase + 0x08`: `CExoDebug* m_pDebug` (engine debug/assertion logger).
 * 
 * Algorithm and side effects:
 * 1. Loads `g_pExoBase` from global memory and fetches `m_pDebug` at offset `+0x08` into `ecx`.
 * 2. Calls `CExoDebug::Assert(4058, ".\exoresfile.cpp", "Don't call LoadHeader().  Call OpenFile()")` (at VA 0x005A3290), where `0xFDA` (4058) is the source line number in `exoresfile.cpp`.
 * 3. Zeroes `eax` (`xor eax, eax`) and returns `0` (FALSE).
 * 
 * Edge cases and compiler codegen:
 * Assumes `g_pExoBase` and `m_pDebug` are initialized. Under MSVC 7.1 `/O2 /Oy`, the method is frameless and emits 8 instructions cleanly.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoEncapsulatedFile {
public:
    int LoadHeader();
};

int CExoEncapsulatedFile::LoadHeader() {
    g_pExoBase->m_pDebug->Assert(0xFDA, ".\exoresfile.cpp", "Don't call LoadHeader().  Call OpenFile()");
    return 0;
}

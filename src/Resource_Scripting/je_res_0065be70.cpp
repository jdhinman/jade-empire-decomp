// Function: je_res_0065be70
// Address:  0x0065be70 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:29.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065be70
/*
 * Notes:
 * Destructor `CExoStringData::~CExoStringData()` (`0x0065be70`) in `Resource_Scripting.cpp` (also shared via `/OPT:ICF` with any trivial single-buffer owning container such as `CExoString` or `CExoArrayList<POD>`), releasing the heap-allocated character/element buffer at offset `+0x0`.
 * 
 * ABI and layout: `__thiscall` destructor taking `this` in `ecx` and zero stack arguments (`ret`). Expects the owned heap pointer `m_sString` at `[this+0x0]` (followed by `m_nBufferLength` at `+0x4`).
 * 
 * Algorithm and edge cases: Loads `m_sString` from `[ecx]` and passes it to `operator delete[]` / CRT `free` (`0x006b450d`). Safe when `m_sString == NULL` because CRT `free` checks for null before freeing; does not zero `m_sString` or `m_nBufferLength` since the object's lifetime ends upon return.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, `delete[] m_sString` compiles to a 5-instruction, 10-byte sequence (`mov eax, [ecx]`, `push eax`, `call`, `pop ecx`, `ret`), using the 1-byte `pop ecx` to clean the single `__cdecl` stack argument instead of a 3-byte `add esp, 4`.
 */

#include "je_common.h"

class CExoStringData {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    ~CExoStringData();
};

CExoStringData::~CExoStringData() {
    delete[] m_sString;
}

// Function: je_crt_0065e690
// Address:  0x0065e690 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:19:27.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e690
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCExo2DAExcelWorkbook@@UAEPAXI@Z`) occupying vtable slot 0 (`0x00710ae4`) for the Aurora 2DA/Excel workbook reader object (`CExo2DAExcelWorkbook`, associated with `..\commoninclude\exobase.h` and 2DA strings `2DAs`, `UseExcel`, `Workbook`, `Worksheet`, `File`) in `Engine_Runtime_CRT.cpp`.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CExo2DAExcelWorkbook::~CExo2DAExcelWorkbook()` (`0x0065e5f0`), releasing owned workbook/table handles and member buffers.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or stack/embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CExo2DAExcelWorkbook()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CExo2DAExcelWorkbook {
public:
    ~CExo2DAExcelWorkbook();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CExo2DAExcelWorkbook::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CExo2DAExcelWorkbook();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}

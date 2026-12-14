// Function: je_crt_006b4ed7
// Address:  0x006b4ed7 (13 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:25:51.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b4ed7
/*
 * Notes:
 * CRuntimeException::what (VA 0x006b4ed7, 13 bytes) is the MSVC 7.1 C++ runtime implementation of `std::exception::what() const` in `Engine_Runtime_CRT.cpp`. It returns the diagnostic message string attached to an exception object, falling back to `"Unknown exception"` when no message pointer is stored.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the `std::exception` (modeled as `CRuntimeException`) instance.
 * - `this + 0x00`: Virtual table pointer (slot 0: scalar deleting destructor, slot 1: `what()`).
 * - `this + 0x04`: `const char* m_pWhat` (`_m_what`), optional null-terminated exception description string.
 * - `this + 0x08`: `int m_bDoFree` (`_m_dofree`), ownership flag indicating whether `~exception()` should free `m_pWhat`.
 * 
 * Algorithm and Side Effects:
 * 1. Loads `m_pWhat` from `[ecx+0x4]` into `eax`.
 * 2. Tests `eax` for null (`test eax, eax; jne ret`).
 * 3. If null, loads the address of the read-only string literal `"Unknown exception"` (VA 0x007375f8) into `eax`.
 * 4. Returns `eax` with no side effects.
 * 
 * Compiler Codegen:
 * - The ternary `return m_pWhat ? m_pWhat : "Unknown exception";` compiles under MSVC 7.1 `/O2` into a 5-instruction, 13-byte leaf function directly matching the CRT binary layout.
 */

class CRuntimeException {
public:
    virtual ~CRuntimeException();
    virtual const char* what() const;

private:
    const char* m_pWhat;
    int m_bDoFree;
};

const char* CRuntimeException::what() const {
    return m_pWhat ? m_pWhat : "Unknown exception";
}

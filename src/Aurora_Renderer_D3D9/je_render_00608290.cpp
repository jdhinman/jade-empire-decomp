// Function: je_render_00608290
// Address:  0x00608290 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:00:15.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00608290
/*
 * Notes:
 * Subsystem / Role:
 * Compiler-generated scalar deleting destructor (`CAuroraRenderObject::`scalar deleting destructor'`) in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`), installed at vtable slot 0 (`0x0070c0bc`). Tears down the owned internal render implementation pointer and optionally frees `this` via global `::operator delete`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `__thiscall`): pointer to `CAuroraRenderObject`:
 *   - `+0x00`: vtable pointer (restored to `CAuroraRenderObject` vtable during destruction).
 *   - `+0x04`: `int m_nReserved04`.
 *   - `+0x08`: `CAuroraRenderInternal* m_pInternal` — owned internal render object with a non-trivial destructor and class-specific `operator delete`.
 * - `nFlags` (`[esp+0x4]`, callee-cleaned `ret 0x4`): MSVC deleting-destructor bitmask; bit 0 (`0x1`) requests deallocation of `this`.
 * 
 * Algorithm & Side Effects:
 * 1. Restores the `CAuroraRenderObject` vtable pointer at `[this+0x00]`.
 * 2. Loads `m_pInternal` (`[this+0x08]`); if non-null, calls `CAuroraRenderInternal::~CAuroraRenderInternal()` and then `CAuroraRenderInternal::operator delete(m_pInternal)`.
 * 3. If `nFlags & 1` is set, calls global `::operator delete(this)`.
 * 4. Returns `this` in `EAX`.
 * 
 * Edge Cases & Codegen Notes:
 * - Null `m_pInternal` is safely skipped before invoking the internal destructor and custom deallocator.
 * - Marking `virtual __forceinline ~CAuroraRenderObject()` makes MSVC 7.1 `/O2` inline the destructor body directly into the synthesized scalar deleting destructor, reproducing the exact 21-instruction sequence and register allocation (`ESI = this`, `EDI = m_pInternal`).
 */

class CAuroraRenderInternal {
public:
    ~CAuroraRenderInternal();
    static void operator delete(void* pMem);
};

class CAuroraRenderObject {
public:
    int m_nReserved04;
    CAuroraRenderInternal* m_pInternal;

    CAuroraRenderObject() {}
    virtual __forceinline ~CAuroraRenderObject() {
        delete m_pInternal;
    }
};

CAuroraRenderObject* CreateRenderObject() {
    return new CAuroraRenderObject();
}

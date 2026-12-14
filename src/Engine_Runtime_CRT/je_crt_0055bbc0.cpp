// Function: je_crt_0055bbc0
// Address:  0x0055bbc0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:03:37.271Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bbc0
/*
 * Notes:
 * Function Role & Subsystem:
 * CRuntimePanel::ClearResourceSlot (Engine_Runtime_CRT.cpp) clears the embedded resource reference slot on a runtime panel object by assigning an empty 16-byte Aurora CResRef.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX with no stack arguments, no return value, and a 16-byte local stack frame (`sub esp, 0x10`).
 * Key offset accessed:
 * - +0x160C (CResourceSlot m_resourceSlot): embedded resource holder whose SetResRef(const CResRef& resRef, int bForceReload) method compares the incoming CResRef against its stored CResRef at +0x40 and updates/reloads its resource pointer at +0x50 when changed or forced.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. Constructs a temporary 16-byte CResRef on the stack using CResRef::CResRef("") with an empty string literal.
 * 2. Calls m_resourceSlot.SetResRef(emptyRef, 0) on the subobject at `this + 0x160C`.
 * Because bForceReload is 0, SetResRef becomes a no-op if the slot already holds an empty resource reference, avoiding unnecessary resource teardown or reload work.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /GS) allocates the 16-byte CResRef stack temporary (`sub esp, 0x10`), saves `this` in ESI, invokes CResRef::CResRef("") with `lea ecx, [esp+0x8]`, then pushes 0 and `&emptyRef`, loads `lea ecx, [esi+0x160c]`, and calls SetResRef without emitting a /GS security cookie or SEH frame.
 */

class CResRef {
public:
    uint32_t m_nData[4];
    CResRef(const char* szResRef);
};

class CResourceSlot {
public:
    void SetResRef(const CResRef& resRef, int bForceReload);
};

class CRuntimePanel {
public:
    uint8_t m_pad00[0x160C];
    CResourceSlot m_resourceSlot;

    void ClearResourceSlot();
};

void CRuntimePanel::ClearResourceSlot() {
    CResRef emptyRef("");
    m_resourceSlot.SetResRef(emptyRef, 0);
}

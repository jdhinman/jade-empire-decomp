// Function: je_crt_004f96d0
// Address:  0x004f96d0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:49:03.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f96d0
/*
 * Notes:
 * Role & Subsystem:
 * Derived controller teardown method (CRuntimeController::ShutdownController) in the BioWare Aurora engine runtime subsystem (Engine_Runtime_CRT.cpp). Invokes the base class shutdown routine (0x4d8d00) and then safely deletes and clears an owned polymorphic sub-resource pointer stored at offset +0x23c.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CRuntimeController instance (derived from CBaseController).
 *   - Offset +0x23c (m_pSubResource): Owned pointer to a polymorphic CSubResource instance with a virtual destructor in vtable slot 0 (may be NULL).
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, calls CBaseController::Shutdown() (0x4d8d00) to release base-class state, then loads m_pSubResource from [this + 0x23c]. If non-null, invokes its virtual deleting destructor (vtable slot 0 with flag 1) to destroy and free the object, and zeroes [this + 0x23c] to prevent dangling references.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves ESI, calls 0x4d8d00, checks [esi+0x23c] via mov ecx,[esi+0x23c] / test ecx,ecx / je, emits the virtual delete sequence (mov eax,[ecx]; push 1; call DWORD PTR [eax]), clears [esi+0x23c] to 0, pops ESI, and returns.
 */

class CSubResource {
public:
    virtual ~CSubResource();
};

class CBaseController {
public:
    unsigned char m_pad00[0x23c];

    void Shutdown();
};

class CRuntimeController : public CBaseController {
public:
    CSubResource* m_pSubResource;

    void ShutdownController();
};

void CRuntimeController::ShutdownController() {
    CBaseController::Shutdown();
    if (m_pSubResource != 0) {
        delete m_pSubResource;
        m_pSubResource = 0;
    }
}

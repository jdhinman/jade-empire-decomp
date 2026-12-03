// Function: je_crt_006428f0
// Address:  0x006428f0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:21.241Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006428f0
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall derived resource-helper constructor (VA 0x006428F0, 131 bytes, ret 0x14, called by je_render_005d7330), following BioWare's Aurora/Odyssey CResHelper hierarchy. Object layout: +0x00 vtable pointer (initialized to ResHelperBase vtable during inlined base construction, then overwritten with the derived vtable once the base subobject completes), +0x04 m_bAutoRequest (uint32_t, cleared to 0 after assigning the default empty resref), +0x08 m_pRes (void*, cleared to 0 prior to the assignment call), and +0x0C m_cResRef (16-byte resource reference constructed via je_res_00654d20 and reset via je_res_00655210). ABI and codegen rationale: the constructor receives a 16-byte CResRef by value plus a 4-byte autoRequest flag (20 bytes total, ret 0x14) and returns this in EAX. Inlining ResHelperBase() produces an /EHsc fs:0 frame with /Oy frame-pointer omission that spills this (ESI) to [esp+0x8] for the unwind funclet; ResRefObj::operator=(const char*) returns a 16-byte ResRefObj by value into a hidden 16-byte stack temporary (yielding sub esp, 0x14 total with no /GS cookie since m_data is uint32_t[4]). Edge cases: transitioning the EH state from -1 to 0 right before je_crt_00642730 (SetResRef) guarantees ~ResHelperBase() runs if SetResRef throws, while passing &resRef directly from the by-value parameter stack slot avoids an extra 16-byte copy.
 */

#include "je_common.h"

struct ResRefObj {
    char m_resRef[16];
    ResRefObj();
    ResRefObj operator=(const char *sz);
};

struct CResHelperBase {
    uint32_t m_bAutoRequest;
    void *m_pRes;
    ResRefObj m_cResRef;

    CResHelperBase() {
        m_pRes = 0;
        m_cResRef = "";
        m_bAutoRequest = 0;
    }
    virtual ~CResHelperBase();
};

struct sub_006428f0 : public CResHelperBase {
    sub_006428f0(CResRef resRef, uint32_t bAutoRequest);
    virtual ~sub_006428f0();
    void SetResRef(const CResRef &resRef, uint32_t bAutoRequest);
};

sub_006428f0::sub_006428f0(CResRef resRef, uint32_t bAutoRequest)
    : CResHelperBase()
{
    SetResRef(resRef, bAutoRequest);
}

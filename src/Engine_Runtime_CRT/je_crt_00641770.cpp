// Function: je_crt_00641770
// Address:  0x00641770 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:50.199Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641770
/*
 * Notes:
 * Purpose: sub_00641770 (je_crt_00641770, 131 bytes) is the two-argument constructor of a derived BioWare Odyssey resource-helper class invoked by renderer setup routines (je_render_005d6d30, je_render_005d71d0, je_render_005d7330). It constructs the base CResHelperBase subobject in place and binds the requested 16-byte resource reference via SetResRef (je_crt_006415b0).
 * 
 * Struct layout (28 bytes total): +0x00 vtable pointer (set first to CResHelperBase vftable, then overwritten with the derived vftable once base construction completes); +0x04 uint32_t m_bAutoRequest (initialized to 0 after clearing m_cResRef); +0x08 void* m_pRes (initialized to NULL before clearing m_cResRef); +0x0C ResRefData m_cResRef (16-byte resource name).
 * 
 * ABI and MSVC .NET 2003 codegen rationale: Uses implicit __thiscall (this in ECX, returned in EAX) with callee cleanup ret 0x14 for the 16-byte by-value ResRefArg plus 4-byte bAutoRequest flag. CResHelperBase::CResHelperBase() is inlined, calling ResRefData::ResRefData() (je_res_00654d20) on [this+0x0C] and ResRefData::operator=(const char*) (je_res_00655210) with an empty string literal; because operator= returns a 16-byte struct by value, MSVC allocates a hidden sret buffer at [esp+0x0C] (0x14-byte local frame together with the saved this pointer at [esp+0x08]). Representing the 16-byte ResRef storage with uint32_t[4] avoids triggering VC7.1 /GS stack cookies that would otherwise fire on local char[16] buffers. Under /EHsc, virtual ~CResHelperBase() produces an fs:0x0 SEH frame transitioning unwind state from -1 to 0 right before installing the derived vtable and calling SetResRef(&resRef, bAutoRequest).
 * 
 * Edge cases and modding considerations: If SetResRef throws, the SEH unwind handler automatically destroys CResHelperBase using the saved this slot at [esp+0x08]. Modders hooking or calling this constructor must pass the 16-byte ResRef by value on the stack and preserve the callee-cleanup ret 0x14 convention.
 */

#include "je_common.h"

struct ResRefData {
    uint32_t words[4];
    ResRefData();
    ResRefData operator=(const char* name);
};

struct ResRefArg {
    uint32_t words[4];
};

class CResHelperBase {
public:
    uint32_t m_bAutoRequest;
    void* m_pRes;
    ResRefData m_cResRef;

    CResHelperBase() {
        m_pRes = 0;
        m_cResRef = "";
        m_bAutoRequest = 0;
    }
    virtual ~CResHelperBase();
};

class sub_00641770 : public CResHelperBase {
public:
    sub_00641770(ResRefArg resRef, uint32_t bAutoRequest);
    virtual ~sub_00641770();
    void SetResRef(const ResRefArg& resRef, uint32_t bAutoRequest);
};

sub_00641770::sub_00641770(ResRefArg resRef, uint32_t bAutoRequest)
    : CResHelperBase()
{
    SetResRef(resRef, bAutoRequest);
}

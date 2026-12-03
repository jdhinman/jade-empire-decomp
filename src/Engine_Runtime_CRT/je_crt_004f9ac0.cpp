// Function: je_crt_004f9ac0
// Address:  0x004f9ac0 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:25.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9ac0
/*
 * Notes:
 * Purpose: Lazy resource lookup and instantiation helper for Jade Empire resource type 0x7f2 (2034) via the global BioWare resource manager (g_pExoResMan). It queries g_pExoResMan->GetResObject (je_res_006559c0) using this->m_cResRef and type 0x7f2, caching the result in this->m_pRes. On a cache miss (NULL), it allocates a 0xa0-byte derived CRes object via operator new (je_crt_006b27aa), invokes the base constructor CResBase::CResBase (je_res_00650120), installs the derived vtable pointer, copies a 4-byte file-type tag into offset +0x8d using strncpy (je_crt_006b2db0), and registers the new object with g_pExoResMan->SetResObject (je_res_00655a10). Regardless of hit or miss, it ends by calling virtual method slot 1 ([vtable+0x4]) on this->m_pRes.
 * 
 * Struct Offsets:
 * - CResHelper (this in ECX): +0x00..+0x0b header/padding (12 bytes), +0x0c..+0x1b CResRef m_cResRef (16 bytes, passed by const reference), +0x1c CResDerived* m_pRes (4 bytes).
 * - CResBase / CResDerived (sizeof == 0xa0): +0x00 vtable pointer (slot 1 at +0x04 called on exit), +0x8d..+0x90 char m_szFileType[4].
 * 
 * ABI and Codegen Rationale: Compiled as a __thiscall member function with 0 stack arguments under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-). Because CResBase::CResBase is external and may throw, MSVC generates the standard fs:0x0 SEH frame around operator new + base construction (saving the allocated pointer in the 4-byte stack slot from push ecx, setting EH state 0 before construction and resetting to -1 immediately prior to the strncpy call). Register ebx is shrink-wrapped exclusively inside the miss branch. Using strncpy rather than memcpy prevents /Oi intrinsic inlining of the 4-byte copy and emits the exact __cdecl call with add esp, 0xc.
 * 
 * Edge Cases: Assumes g_pExoResMan is already initialized. If operator new returns NULL, construction is bypassed and m_pRes is set to NULL, after which the subsequent strncpy to (char*)m_pRes + 0x8d (address 0x8d) will fault, mirroring the original binary.
 */

#include "je_common.h"

extern "C" char* strncpy(char* dst, const char* src, size_t count);

class CResBase {
public:
    CResBase();
    virtual void VFunc0();
    virtual void VFunc1();
    uint8_t m_pad[0x89];
    char m_szFileType[4];
    uint8_t m_tail[0x0f];
};

class CResDerived : public CResBase {
public:
    CResDerived() {}
    virtual void VFunc0();
    virtual void VFunc1();
};

class CExoResMan {
public:
    CResDerived* GetResObject(const CResRef& cResRef, uint16_t nType);
    void SetResObject(const CResRef& cResRef, uint16_t nType, CResDerived* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    uint32_t m_pad[3];
    CResRef m_cResRef;
    CResDerived* m_pRes;

    void sub_004f9ac0();
};

void CResHelper::sub_004f9ac0() {
    m_pRes = g_pExoResMan->GetResObject(m_cResRef, 0x7f2);
    if (!m_pRes) {
        m_pRes = new CResDerived();
        strncpy(m_pRes->m_szFileType, "GFF ", 4);
        g_pExoResMan->SetResObject(m_cResRef, 0x7f2, m_pRes);
    }
    m_pRes->VFunc1();
}

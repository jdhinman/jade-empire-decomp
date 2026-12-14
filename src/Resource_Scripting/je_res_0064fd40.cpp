// Function: je_res_0064fd40
// Address:  0x0064fd40 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:53:08.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fd40
/*
 * Notes:
 * Subsystem & Role:
 * CResScript::CResScript() is the default constructor for a derived BioWare Aurora resource wrapper class in Resource_Scripting.cpp. It initializes its CExoResourceBase base class, clears its three derived bytecode/load-state fields to zero, installs the derived vtable pointer, and sets the base resource mode flag at offset +0x24 to 1.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall constructor (this pointer in ECX, 0 stack arguments, returns this in EAX, plain ret).
 * - Base class CExoResourceBase: 0x28 bytes (vftable at +0x00, m_nResourceMode at +0x24), initialized via CExoResourceBase::CExoResourceBase().
 * - Derived class CResScript fields:
 *   - +0x28: void* m_pByteCode (zeroed).
 *   - +0x2c: int m_nByteCodeSize (zeroed).
 *   - +0x30: int m_bLoaded (zeroed).
 * 
 * Algorithm & Side Effects:
 * Preserves ESI, saves this in ESI, calls the base constructor CExoResourceBase::CExoResourceBase(), zeroes [this+0x28], [this+0x2c], and [this+0x30], installs the CResScript vtable pointer at [this+0x00], sets this->m_nResourceMode (+0x24) to 1, and returns this in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) uses xor eax, eax once after the base constructor call to zero the three derived dwords via register-to-memory stores, schedules the vtable store at [esi] ahead of the immediate store mov dword ptr [esi+0x24], 1, and omits any SEH frame since the derived field initializers cannot throw.
 */

class CExoResourceBase {
public:
    CExoResourceBase();
    virtual ~CExoResourceBase();

    unsigned char m_pad04[0x20];
    int m_nResourceMode;
};

class CResScript : public CExoResourceBase {
public:
    CResScript();
    virtual ~CResScript();

    void* m_pByteCode;
    int m_nByteCodeSize;
    int m_bLoaded;
};

CResScript::CResScript() {
    m_pByteCode = 0;
    m_nByteCodeSize = 0;
    m_bLoaded = 0;
    m_nResourceMode = 1;
}

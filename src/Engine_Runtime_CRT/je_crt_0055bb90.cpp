// Function: je_crt_0055bb90
// Address:  0x0055bb90 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:02:33.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bb90
/*
 * Notes:
 * Subsystem & Role:
 * CExoStreamObject::HasActiveBuffer() is a boolean query method in Engine_Runtime_CRT.cpp. It checks whether the object's internal data block (fetched through virtual slot +0x7c) exists and holds a positive unsigned buffer/element count at offset +0x90.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, 32-bit int boolean 0/1 returned in EAX, plain ret).
 * - CExoStreamObject vtable: slot 31 (byte offset 0x7c) is GetInternalData(), returning a nullable CExoStreamInternal*.
 * - CExoStreamInternal layout:
 *   - +0x90: unsigned int m_nBufferCount.
 * 
 * Algorithm & Side Effects:
 * 1. Calls this->GetInternalData() via vtable slot +0x7c.
 * 2. If null, returns 0.
 * 3. Otherwise invokes this->GetInternalData() a second time and returns 1 if m_nBufferCount > 0 (unsigned), else 0.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) saves this in ESI across the two virtual calls (because GetInternalData() is not cached in a local), then lowers the unsigned comparison (m_nBufferCount > 0) into a branchless carry-flag sequence (xor ecx, ecx; cmp ecx, [eax+0x90]; pop esi; sbb eax, eax; neg eax; ret), with a separate xor eax, eax; pop esi; ret epilogue for the null path.
 */

struct CExoStreamInternal {
    unsigned char m_pad00[0x90];
    unsigned int m_nBufferCount;
};

class CExoStreamObject {
public:
    virtual void VSlot00() = 0; virtual void VSlot01() = 0; virtual void VSlot02() = 0; virtual void VSlot03() = 0;
    virtual void VSlot04() = 0; virtual void VSlot05() = 0; virtual void VSlot06() = 0; virtual void VSlot07() = 0;
    virtual void VSlot08() = 0; virtual void VSlot09() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0;
    virtual CExoStreamInternal* GetInternalData() = 0;

    int HasActiveBuffer();
};

int CExoStreamObject::HasActiveBuffer() {
    if (GetInternalData() != 0) {
        return GetInternalData()->m_nBufferCount > 0;
    }
    return 0;
}

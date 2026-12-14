// Function: je_crt_0065e5c0
// Address:  0x0065e5c0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:46:33.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e5c0
/*
 * Notes:
 * Subsystem & Role:
 * CExoStreamBuffer::CExoStreamBuffer() is the default constructor for a derived polymorphic resource/stream-buffer class in Engine_Runtime_CRT.cpp. It initializes its base class CExoResourceBase, zeroes five 32-bit derived buffer-state fields, and installs the derived class vtable pointer.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall constructor (this pointer in ECX, 0 stack arguments, returns this in EAX, plain ret).
 * - Base class CExoResourceBase: 0x28 bytes (vftable at +0x00 followed by 0x24 bytes of base fields), initialized via an out-of-line base constructor call.
 * - Derived class CExoStreamBuffer fields:
 *   - +0x28: void* m_pData (zeroed).
 *   - +0x2c: int m_nSize (zeroed).
 *   - +0x30: int m_nPosition (zeroed).
 *   - +0x34: int m_nCapacity (zeroed).
 *   - +0x38: int m_nFlags (zeroed).
 * 
 * Algorithm & Side Effects:
 * Preserves ESI, saves this in ESI, invokes CExoResourceBase::CExoResourceBase(), zeroes the five consecutive 32-bit derived fields at [this+0x28..+0x38], writes the derived CExoStreamBuffer vtable pointer into [this+0x00], and returns this in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) hoists xor eax, eax once after the base constructor call to zero all five derived dwords via compact register-to-memory stores, schedules the vftable store at [esi] after the non-aliasing field stores, and emits no SEH frame because the derived member initializations cannot throw.
 */

class CExoResourceBase {
public:
    CExoResourceBase();
    virtual ~CExoResourceBase();

    unsigned char m_pad04[0x24];
};

class CExoStreamBuffer : public CExoResourceBase {
public:
    CExoStreamBuffer();
    virtual ~CExoStreamBuffer();

    void* m_pData;
    int m_nSize;
    int m_nPosition;
    int m_nCapacity;
    int m_nFlags;
};

CExoStreamBuffer::CExoStreamBuffer() {
    m_pData = 0;
    m_nSize = 0;
    m_nPosition = 0;
    m_nCapacity = 0;
    m_nFlags = 0;
}

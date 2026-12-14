// Function: je_res_0069c500
// Address:  0x0069c500 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:50:07.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c500
/*
 * Notes:
 * Default constructor for a BioWare Aurora CRes-derived resource wrapper (CResSoundBank::CResSoundBank) in the resource subsystem.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI and returned in EAX per MSVC __thiscall constructor ABI): pointer to the derived CRes object.
 * - Base class CRes occupies bytes +0x00..+0x27 with its vtable pointer at +0x00.
 * - Offset +0x28 (m_bLoaded): 32-bit loaded-status flag initialized to 0.
 * - Offset +0x2C (m_pBuffer): pointer to the raw or decoded resource payload initialized to nullptr.
 * - Offset +0x30 (m_nBufferSize): 32-bit byte size of the resource payload initialized to 0.
 * 
 * Algorithm and codegen:
 * - Preserves ESI, saves this in ESI, and invokes the base CRes::CRes() constructor.
 * - Zeroes EAX with xor eax, eax and stores 0 into offsets +0x28, +0x2C, and +0x30.
 * - Writes the derived class vtable pointer to [esi], returns this in EAX, and pops ESI. MSVC schedules the vtable write after the zeroing stores since the derived member offsets do not alias the base vtable slot.
 */

class CRes {
public:
    unsigned char m_pad04[0x24];

    CRes();
    virtual ~CRes();
};

class CResSoundBank : public CRes {
public:
    int m_bLoaded;
    void* m_pBuffer;
    unsigned int m_nBufferSize;

    CResSoundBank();
    virtual ~CResSoundBank();
};

CResSoundBank::CResSoundBank()
{
    m_bLoaded = 0;
    m_pBuffer = 0;
    m_nBufferSize = 0;
}

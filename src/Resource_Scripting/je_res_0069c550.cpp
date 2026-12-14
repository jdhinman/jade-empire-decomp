// Function: je_res_0069c550
// Address:  0x0069c550 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:50:24.770Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c550
/*
 * Notes:
 * Default constructor for a BioWare Aurora CRes-derived resource handler (CResLipSync::CResLipSync) in the resource subsystem.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI and returned in EAX per MSVC __thiscall constructor ABI): pointer to the derived CRes instance.
 * - Base class CRes occupies bytes +0x00..+0x27 with its vtable pointer at +0x00.
 * - Offset +0x28 (m_bLoaded): 32-bit loaded-state flag cleared to 0.
 * - Offset +0x2C (m_pFrameData): pointer to the loaded resource payload cleared to nullptr.
 * - Offset +0x30 (m_nDataSize): 32-bit byte size of the loaded payload cleared to 0.
 * 
 * Algorithm and codegen:
 * - Preserves ESI, copies this into ESI, and invokes the base CRes::CRes() constructor.
 * - Zeroes EAX with xor eax, eax and writes 0 to offsets +0x28, +0x2C, and +0x30.
 * - Installs the derived class vtable pointer at [esi], returns this in EAX, and restores ESI. MSVC schedules the vtable assignment after the three member zeroing stores because the derived fields do not alias offset +0x00.
 */

class CRes {
public:
    unsigned char m_pad04[0x24];

    CRes();
    virtual ~CRes();
};

class CResLipSync : public CRes {
public:
    int m_bLoaded;
    void* m_pFrameData;
    unsigned int m_nDataSize;

    CResLipSync();
    virtual ~CResLipSync();
};

CResLipSync::CResLipSync()
{
    m_bLoaded = 0;
    m_pFrameData = 0;
    m_nDataSize = 0;
}

// Function: je_res_00697b80
// Address:  0x00697b80 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:49:48.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697b80
/*
 * Notes:
 * Default constructor for a BioWare Aurora CRes-derived resource handler (CResScriptBinary::CResScriptBinary) in the resource/scripting subsystem.
 * 
 * Parameters and struct layout:
 * - this (ECX, preserved in ESI and returned in EAX per MSVC __thiscall constructor ABI): pointer to the derived CRes instance.
 * - Base class CRes occupies bytes +0x00..+0x27 (with vtable pointer at +0x00).
 * - Offset +0x28 (m_bLoaded): 32-bit loaded-state flag cleared to 0.
 * - Offset +0x2C (m_pData): pointer to parsed/loaded resource payload cleared to nullptr.
 * - Offset +0x30 (m_nDataSize): byte length of the resource payload cleared to 0.
 * 
 * Algorithm and codegen:
 * - Saves ESI, copies this to ESI, and calls the base CRes::CRes() constructor.
 * - Zeroes EAX once with xor eax, eax and writes 0 to offsets +0x28, +0x2C, and +0x30.
 * - Installs the derived class vtable pointer into [esi], returns this in EAX, and restores ESI. MSVC schedules the vtable store after the three member zeroing writes because the derived fields do not alias offset +0x00.
 */

class CRes {
public:
    unsigned char m_pad04[0x24];

    CRes();
    virtual ~CRes();
};

class CResScriptBinary : public CRes {
public:
    int m_bLoaded;
    void* m_pData;
    unsigned int m_nDataSize;

    CResScriptBinary();
    virtual ~CResScriptBinary();
};

CResScriptBinary::CResScriptBinary()
{
    m_bLoaded = 0;
    m_pData = 0;
    m_nDataSize = 0;
}

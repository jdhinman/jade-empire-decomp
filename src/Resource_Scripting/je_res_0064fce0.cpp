// Function: je_res_0064fce0
// Address:  0x0064fce0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:54:08.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fce0
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor for a BioWare Aurora resource subclass (CResMetadataAsset::CResMetadataAsset, vtable 0x70f6f4) in Resource_Scripting.cpp, one of four sibling CRes-derived resource handlers (alongside 0x64fba0, 0x64fc20, and 0x64fc60). Initializes the base CRes subobject via CRes::CRes (0x6554a0), clears three derived 32-bit fields, installs the derived vtable, and sets the base resource flag at +0x20 to 1.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the 52-byte (0x34) CResMetadataAsset instance.
 *   - Offset +0x00: Virtual table pointer (set to 0x70f6f4).
 *   - Offset +0x20 (m_nResFlags): Base CRes flag field set to 1 in the constructor body.
 *   - Offsets +0x28, +0x2c, +0x30 (m_pDataBuffer, m_nDataSize, m_bDataLoaded): Derived 32-bit buffer/size/loaded state fields zero-initialized.
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, delegates base initialization to CRes::CRes() (0x6554a0), zeroes m_pDataBuffer, m_nDataSize, and m_bDataLoaded, installs vtable 0x70f6f4, sets m_nResFlags = 1, and returns this in EAX.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy /EHsc) omits SEH fs:[0] unwinding because CResBase::CResBase() is non-throwing, zeroes +0x28/+0x2c/+0x30 via xor eax,eax prior to storing the vtable pointer at [esi], writes immediate 1 to [esi+0x20], and returns ESI in EAX.
 */

class CResBase {
public:
    unsigned char m_pad04[0x1c];
    unsigned int m_nResFlags;
    unsigned int m_nResReserved;

    CResBase() throw();
    virtual ~CResBase() throw();
};

class CResMetadataAsset : public CResBase {
public:
    unsigned int m_pDataBuffer;
    unsigned int m_nDataSize;
    unsigned int m_bDataLoaded;

    CResMetadataAsset();
    virtual ~CResMetadataAsset() throw();
};

CResMetadataAsset::CResMetadataAsset()
    : m_pDataBuffer(0)
    , m_nDataSize(0)
    , m_bDataLoaded(0)
{
    m_nResFlags = 1;
}

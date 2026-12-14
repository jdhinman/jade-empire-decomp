// Function: je_crt_00459a00
// Address:  0x00459a00 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:48.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459a00
/*
 * Notes:
 * Role & Subsystem:
 * Record copy setter (CRuntimeEntryHolder::SetEntry) in the BioWare Aurora engine runtime subsystem (Engine_Runtime_CRT.cpp). Copies an SEntryRecord payload (containing an embedded CExoString at +0x00 and two 32-bit metadata fields at +0x0c and +0x10) into the holder's embedded m_entry subobject located at offset +0x14.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CRuntimeEntryHolder instance.
 *   - Offset +0x14 (m_entry): Embedded SEntryRecord destination subobject.
 * - pEntry ([esp+0x4]): Const pointer to the source SEntryRecord.
 *   - Offset +0x00 (m_sName): Embedded CExoString copied via CExoString::operator= (0x653700).
 *   - Offset +0x0c (m_nPrimaryId): 32-bit field copied prior to the string assignment.
 *   - Offset +0x10 (m_nSecondaryId): 32-bit field copied after the string assignment.
 * 
 * Algorithm & Side Effects:
 * Delegates to the inline SEntryRecord::CopyFrom helper on this->m_entry, which copies m_nPrimaryId, deep-copies m_sName via CExoString::operator= (which may reallocate the destination string buffer), and copies m_nSecondaryId.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) preserves ESI and EDI, computes lea esi,[ecx+0x14] for &m_entry so all subobject accesses use compact [esi+disp8] addressing, pipelines the load/store of m_nPrimaryId around pushing pEntry and setting ECX = ESI for call 0x653700, then copies m_nSecondaryId before popping EDI/ESI and returning via ret 0x4.
 */

class CGameString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CGameString& operator=(const CGameString& other);
};

struct SEntryRecord {
    CGameString m_sName;
    unsigned int m_nReserved08;
    unsigned int m_nPrimaryId;
    unsigned int m_nSecondaryId;

    void CopyFrom(const SEntryRecord* pSrc) {
        m_nPrimaryId = pSrc->m_nPrimaryId;
        m_sName = pSrc->m_sName;
        m_nSecondaryId = pSrc->m_nSecondaryId;
    }
};

class CRuntimeEntryHolder {
public:
    unsigned char m_pad00[0x14];
    SEntryRecord m_entry;

    void SetEntry(const SEntryRecord* pEntry);
};

void CRuntimeEntryHolder::SetEntry(const SEntryRecord* pEntry) {
    m_entry.CopyFrom(pEntry);
}

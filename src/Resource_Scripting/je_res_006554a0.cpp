// Function: je_res_006554a0
// Address:  0x006554a0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:51:58.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006554a0
/*
 * Notes:
 * Default constructor CRes::CRes() for the BioWare Aurora Engine base resource handle class managed by ExoResMan (Resource_Scripting / ExoResMan subsystem).
 * 
 * Parameters & Layout:
 * Takes implicit __thiscall pointer in ECX and returns this in EAX. Initializes a 40-byte (0x28) CRes instance:
 * - 0x00: vftable pointer (set to CRes vtable at 0x0070fda4, 7 virtual slots starting with scalar deleting destructor).
 * - 0x04: uint16_t m_nDemands (0) - active demand reference count.
 * - 0x06: uint16_t m_nRequests (0) - active asynchronous request count.
 * - 0x08: uint32_t m_nID (0xFFFFFFFF) - invalid/unassigned resource table ID sentinel.
 * - 0x0c: uint32_t m_nStatus (0) - resource load/service state.
 * - 0x10: void* m_pResource (NULL) - pointer to loaded resource payload buffer.
 * - 0x14: uint32_t m_nSize (0) - byte size of the loaded payload.
 * - 0x18: void* m_pKeyEntry (NULL) - associated key-table entry pointer.
 * - 0x1c: uint32_t m_nFlags (0) - resource management flags.
 * - 0x20 / 0x24: void* m_pPrev / m_pNext (NULL) - intrusive resource manager list links.
 * 
 * Invariants & Codegen:
 * Performs no heap allocation or I/O. CRes::~CRes() asserts m_nDemands == 0 (logging m_nID on failure via ExoResMan.cpp). Under MSVC 7.1 /O2 /Oy, the compiler moves this from ECX into EAX, clears ECX via xor ecx, ecx, writes all zeroed 16-bit and 32-bit fields using cx/ecx in source assignment order, writes 0xFFFFFFFF to m_nID, and returns this in EAX.
 */

class CRes {
public:
    virtual ~CRes();

    uint16_t m_nDemands;      // 0x04
    uint16_t m_nRequests;     // 0x06
    uint32_t m_nID;           // 0x08
    uint32_t m_nStatus;       // 0x0c
    void*    m_pResource;     // 0x10
    uint32_t m_nSize;         // 0x14
    void*    m_pKeyEntry;     // 0x18
    uint32_t m_nFlags;        // 0x1c
    void*    m_pPrev;         // 0x20
    void*    m_pNext;         // 0x24

    CRes();
};

CRes::CRes() {
    m_nDemands  = 0;
    m_nID       = 0xFFFFFFFF;
    m_nRequests = 0;
    m_pKeyEntry = 0;
    m_pResource = 0;
    m_nSize     = 0;
    m_nFlags    = 0;
    m_pPrev     = 0;
    m_pNext     = 0;
    m_nStatus   = 0;
}

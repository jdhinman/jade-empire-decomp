// Function: je_crt_00511c70
// Address:  0x00511c70 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:49:57.163Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511c70
/*
 * Notes:
 * Role & Subsystem:
 * Compound readiness predicate (CRuntimeSession::IsReadyForUpdate) in the BioWare Aurora engine runtime subsystem (Engine_Runtime_CRT.cpp). Evaluates four internal session state fields to determine whether the runtime session is currently eligible for processing/updating.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Const pointer to the CRuntimeSession instance.
 *   - Offset +0x60 (m_pPrimaryContext): Required non-null 32-bit pointer/handle.
 *   - Offset +0x6c (m_pSecondaryContext): Required non-null 32-bit pointer/handle.
 *   - Offset +0x72 (m_bSuspended): 8-bit boolean flag that must be 0 (not suspended).
 *   - Offset +0x114 (m_pBlockingState): 32-bit pointer/flag that must be 0 (no active blocker).
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate with no side effects. Short-circuit evaluates m_pBlockingState == 0, m_pPrimaryContext != 0, m_pSecondaryContext != 0, and m_bSuspended == 0 in exact order. Returns 1 in EAX if all four conditions hold, or 0 immediately upon any failure.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) emits a leaf function with four direct memory comparisons against immediate 0 (cmp DWORD PTR [ecx+0x114],0 / jne; cmp DWORD PTR [ecx+0x60],0 / je; cmp DWORD PTR [ecx+0x6c],0 / je; cmp BYTE PTR [ecx+0x72],0 / jne), falling through to mov eax,1 / ret on success and branching to xor eax,eax / ret on failure.
 */

class CRuntimeSession {
public:
    unsigned char m_pad00[0x60];
    void* m_pPrimaryContext;
    unsigned char m_pad64[0x08];
    void* m_pSecondaryContext;
    unsigned char m_pad70[0x02];
    unsigned char m_bSuspended;
    unsigned char m_pad73[0xa1];
    void* m_pBlockingState;

    int IsReadyForUpdate() const;
};

int CRuntimeSession::IsReadyForUpdate() const {
    if (m_pBlockingState == 0 &&
        m_pPrimaryContext != 0 &&
        m_pSecondaryContext != 0 &&
        m_bSuspended == 0) {
        return 1;
    }
    return 0;
}

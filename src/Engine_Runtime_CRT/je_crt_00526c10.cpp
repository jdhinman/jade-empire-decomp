// Function: je_crt_00526c10
// Address:  0x00526c10 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:03:22.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00526c10
/*
 * Notes:
 * Target resolution accessor (CControlNode::ResolveTarget) in the BioWare Aurora Engine UI/runtime subsystem (Engine_Runtime_CRT). Returns a cached direct target pointer if present, otherwise delegates to the owner's polymorphic provider via virtual slot 2 when the owner, provider, and enabled flag are all non-null/non-zero.
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 0 stack arguments, returns void* in EAX):
 * - 0x00: void* m_pTarget - cached direct target pointer; returned immediately when non-null.
 * - 0x50: CControlOwner* m_pOwner - owning controller/panel object:
 *   - +0xb4: CTargetProvider* m_pProvider - polymorphic object whose vtable slot 2 (+0x8) returns void*.
 *   - +0xb8: int32_t m_bEnabled - guard flag requiring non-zero state before querying m_pProvider.
 * 
 * Algorithm & Codegen:
 * Initializes local pResult = NULL at entry, emitting xor eax, eax up front so the three null-guard branches (m_pOwner == NULL, m_pProvider == NULL, m_bEnabled == 0) all jump directly back to the mid-function ret instruction with EAX already zeroed. When all guards pass, MSVC 7.1 /O2 /Oy copies m_pOwner into EAX, loads m_pProvider into ECX, fetches its vtable into EDX, and tail-calls slot 2 via jmp DWORD PTR [edx+0x8].
 */

class CTargetProvider {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void* GetTarget();
};

struct CControlOwner {
    uint8_t          m_pad00[0xb4];
    CTargetProvider* m_pProvider; // 0xb4
    int32_t          m_bEnabled;  // 0xb8
};

class CControlNode {
public:
    void*          m_pTarget;     // 0x00
    uint8_t        m_pad04[0x4c];
    CControlOwner* m_pOwner;      // 0x50

    void* ResolveTarget();
};

void* CControlNode::ResolveTarget() {
    void* pResult = 0;
    if (m_pTarget != 0) {
        pResult = m_pTarget;
    } else if (m_pOwner != 0 && m_pOwner->m_pProvider != 0 && m_pOwner->m_bEnabled != 0) {
        return m_pOwner->m_pProvider->GetTarget();
    }
    return pResult;
}

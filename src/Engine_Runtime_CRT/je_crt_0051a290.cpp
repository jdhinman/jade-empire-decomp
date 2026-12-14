// Function: je_crt_0051a290
// Address:  0x0051a290 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:55:19.947Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051a290
/*
 * Notes:
 * Conditional action dispatch wrapper in the BioWare Aurora Engine runtime subsystem (Engine_Runtime_CRT). Guards invocation of ProcessAction (0x0051c9c0) behind an override flag check and a component table lookup for index 0x2c (44).
 * 
 * Parameters & Layout:
 * Uses __thiscall (this in ECX, 1 stack argument nParam cleaned via ret 0x4, void return):
 * - 0x28: CComponentProvider* m_pProvider - polymorphic interface whose vtable slot 0 (call DWORD PTR [eax]) returns a CComponentTable* with no stack arguments.
 * - 0xd4: int32_t m_bBypassCheck - non-zero flag that bypasses the component table query and forces ProcessAction to execute.
 * 
 * Algorithm & Side Effects:
 * Checks m_bBypassCheck != 0. If zero, calls m_pProvider->GetTable()->GetEntry(0x2c) (direct callee at 0x0055d9f0, which indexes [ecx+0x8c] by the argument unless index == 0x6d). If that lookup returns non-zero, the function returns early without side effects; otherwise (or when m_bBypassCheck != 0), it forwards nParam to ProcessAction(nParam) at 0x0051c9c0.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, because CComponentTable::GetEntry(int) takes one stack argument (0x2c) while the virtual GetTable() call takes none, MSVC pushes 0x2c onto the stack before invoking the virtual call [eax], then moves the returned pointer from EAX into ECX for the chained __thiscall to 0x0055d9f0.
 */

class CComponentTable {
public:
    int GetEntry(int nIndex);
};

class CComponentProvider {
public:
    virtual CComponentTable* GetTable();
};

class CGameController {
public:
    uint8_t             m_pad00[0x28];
    CComponentProvider* m_pProvider;     // 0x28
    uint8_t             m_pad2C[0xA8];
    int32_t             m_bBypassCheck;  // 0xd4

    void ProcessAction(int nParam);
    void DispatchAction(int nParam);
};

void CGameController::DispatchAction(int nParam) {
    if (m_bBypassCheck != 0 || m_pProvider->GetTable()->GetEntry(0x2c) == 0) {
        ProcessAction(nParam);
    }
}

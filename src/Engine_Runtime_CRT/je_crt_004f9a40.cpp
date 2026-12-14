// Function: je_crt_004f9a40
// Address:  0x004f9a40 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:58.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9a40
/*
 * Notes:
 * Task update method in `Engine_Runtime_CRT.cpp` (`CExoTimedTask::UpdateAndCheckComplete`) that runs `BaseUpdate()`, checks whether the signed integer field at offset +0x38 is non-negative, and if so sets the completion flag at offset +0x1c8 to `1` and tail-calls virtual vtable slot 4 (+0x10).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns `void`.
 * 
 * Algorithm and side effects:
 * 1. Saves ESI on the stack and caches `this` from ECX in ESI.
 * 2. Calls `CExoTimedTask::BaseUpdate()` (`__thiscall`).
 * 3. Compares signed `this->m_nStateValue` at `[esi+0x38]` against `0` (`cmp dword ptr [esi+0x38], 0; jl done`).
 * 4. When `m_nStateValue >= 0`, loads the vtable pointer `[esi]` into EAX, sets `this->m_bCompleted` at `[esi+0x1c8]` to `1`, restores ECX = `this` and pops ESI, and tail-calls `OnComplete()` via `jmp dword ptr [eax+0x10]`.
 * 5. When negative, restores ESI and returns.
 * 
 * Edge cases and codegen notes:
 * - Uses signed `jl` for `m_nStateValue >= 0`, and MSVC 7.1 `/O2` hoists `mov eax, [esi]` before `mov dword ptr [esi+0x1c8], 1` and tail-calls virtual slot 4.
 * - Exact 34-byte, 12-instruction match (`stack_delta=0`).
 */

class CExoTimedTask {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void OnComplete();

    unsigned char m_pad04[0x34];
    int m_nStateValue;
    unsigned char m_pad3c[0x18c];
    int m_bCompleted;

    void BaseUpdate();
    void UpdateAndCheckComplete();
};

void CExoTimedTask::UpdateAndCheckComplete() {
    BaseUpdate();
    if (m_nStateValue >= 0) {
        m_bCompleted = 1;
        OnComplete();
    }
}

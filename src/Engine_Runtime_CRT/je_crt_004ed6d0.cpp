// Function: je_crt_004ed6d0
// Address:  0x004ed6d0 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:34:53.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed6d0
/*
 * Notes:
 * CPartyController::DispatchMemberAction (0x004ed6d0) looks up the currently active party member creature by its byte index, verifies the creature is neither in blocking states 9 or 8 and is ready, and dispatches an action parameter to its action handler sub-object.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CPartyController*): m_nActiveMemberIndex (+0x1144, uint8_t) zero-extended and passed to `GetMemberByIndex` (0x4e8220, `__thiscall`) to resolve the active `CCreatureObject*`.
 * - nParam (int, `[esp+0x8]` after `push esi`): forwarded to `CActionHandler::Execute(nParam)` (0x4e35b0).
 * - CCreatureObject: `HasState(int)` (0x4b81f0) checks blocking state flags 9 and 8; virtual `GetActionHandler()` at vtable +0x88 returns `CActionHandler*`; virtual `IsReady()` at vtable +0x94 gates dispatch.
 * 
 * Algorithm & Side Effects:
 * Resolves `pMember = GetMemberByIndex(m_nActiveMemberIndex)`. If `pMember` is non-null, `!pMember->HasState(9)`, `!pMember->HasState(8)`, and `pMember->IsReady()` is non-zero, calls `pMember->GetActionHandler()->Execute(nParam)`. Otherwise returns without side effects.
 * 
 * Compiler Codegen Notes:
 * With `GetActionHandler()` declared directly as a `virtual` method at vtable +0x88 taking no parameters and `Execute(int)` taking `nParam`, MSVC 7.1 (/O2) schedules `mov eax, [esp+0x8]; mov edx, [esi]; push eax; mov ecx, esi; call [edx+0x88]; mov ecx, eax; call Execute`, matching all 31 instructions byte-for-byte with `stack_delta == 0`.
 */

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

class CActionHandler {
public:
    void Execute(int nParam);
};

class CCreatureObject {
public:
    int HasState(int nState);
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0A(); virtual void V0B();
    virtual void V0C(); virtual void V0D(); virtual void V0E(); virtual void V0F();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1A(); virtual void V1B();
    virtual void V1C(); virtual void V1D(); virtual void V1E(); virtual void V1F();
    virtual void V20(); virtual void V21();
    virtual CActionHandler* GetActionHandler();
    virtual void V23(); virtual void V24();
    virtual int IsReady();
};

class CPartyController {
public:
    uint8_t m_pad00[0x1144];
    uint8_t m_nActiveMemberIndex;

    CCreatureObject* GetMemberByIndex(uint32_t nIndex);
    void DispatchMemberAction(int nParam);
};

void CPartyController::DispatchMemberAction(int nParam)
{
    CCreatureObject* pMember = GetMemberByIndex(m_nActiveMemberIndex);
    if (pMember != 0 && !pMember->HasState(9) && !pMember->HasState(8) && pMember->IsReady()) {
        pMember->GetActionHandler()->Execute(nParam);
    }
}

// Function: je_game_004d9910
// Address:  0x004d9910 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:45.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d9910
/*
 * Notes:
 * Purpose: CActionHandler::sub_004d9910 handles an incoming gameplay resource/value event (CEventPayload*) for an active action or effect handler in BioWare_GameLogic.cpp. First, it queries the owning CGameObject's state via vtable slot 41 (offset 0xa4). If the state equals 1 (e.g., cancelled/interrupted/dead), it calls je_game_004d95c0 with a global parameter and returns status code 3. Otherwise it reads the signed 32-bit amount from pEvent+0x34 and compares m_oidTarget (this+0x78) against the owner's object ID m_pOwner+0x08. When targeting self, positive amounts are clamped against the unsigned pool at this+0x90 (preventing underflow) and subtracted in place. When targeting another object, it looks up the remote object via g_pAppManager+0xa0 (je_game_00461950 taking const uint32_t&) and, if non-null, forwards the signed amount via je_crt_004d8ed0, returning status code 2 on both paths.
 * 
 * ABI & Codegen: Non-static __thiscall method with one stack parameter (ret 0x4) and zero local frame allocation. Because pEvent dies after loading pEvent->m_nAmount into edi before the branch, MSVC 2003 reuses the dead parameter stack slot [esp+0xc] as the address-taken storage for local oidTarget in the else branch. Staging pApp, oidTarget, and pArray reproduces the exact mov edx / mov [esp+0xc],eax / mov ecx,[edx+0xa0] / lea eax,[esp+0xc] sequence and MSVC's tail-duplicated return-2 epilogue.
 * 
 * Edge Cases: Non-positive amounts (nAmount <= 0) are ignored on the self-target path but still forwarded on the remote-target path; unsigned comparison (jae) guarantees m_nPool saturates cleanly at 0; a null return from LookupObject safely skips the remote call and returns 2.
 */

#include "je_common.h"

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual int32_t GetState();

    uint32_t m_nObjectType;
    uint32_t m_oidSelf;
};

struct CTargetHandler {
    void ApplyAmount(int32_t nAmount);
};

struct CObjectArray {
    CTargetHandler* LookupObject(const uint32_t& oid);
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CObjectArray* m_pObjectArray;
};

struct CEventPayload {
    uint8_t m_pad00[0x34];
    int32_t m_nAmount;
};

extern uint32_t g_nCancelParam;
extern CAppManager* g_pAppManager;

struct CActionHandler {
    CGameObject* m_pOwner;
    uint8_t m_pad04[0x74];
    uint32_t m_oidTarget;
    uint8_t m_pad7c[0x14];
    uint32_t m_nPool;

    void CancelAction(uint32_t nParam);
    int32_t sub_004d9910(CEventPayload* pEvent);
};

int32_t CActionHandler::sub_004d9910(CEventPayload* pEvent) {
    if (m_pOwner->GetState() == 1) {
        CancelAction(g_nCancelParam);
        return 3;
    }

    int32_t nAmount = pEvent->m_nAmount;
    if (m_oidTarget == m_pOwner->m_oidSelf) {
        if (nAmount > 0) {
            if (m_nPool < static_cast<uint32_t>(nAmount)) {
                nAmount = static_cast<int32_t>(m_nPool);
            }
            m_nPool -= nAmount;
        }
    } else {
        CAppManager* pApp = g_pAppManager;
        uint32_t oidTarget = m_oidTarget;
        CObjectArray* pArray = pApp->m_pObjectArray;
        CTargetHandler* pTarget = pArray->LookupObject(oidTarget);
        if (pTarget != 0) {
            pTarget->ApplyAmount(nAmount);
        }
    }
    return 2;
}

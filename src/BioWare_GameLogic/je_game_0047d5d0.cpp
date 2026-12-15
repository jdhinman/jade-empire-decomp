// Function: je_game_0047d5d0
// Address:  0x0047d5d0 (490 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:29:19.301Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047d5d0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandApplyEffectAtLocation(int nCommandId, int nParameters) implements the NWScript VM command that applies a CGameEffect to all objects within a spherical radius around a target location.
 * 
 * Parameters & Layout:
 * - this (ECX): CNWVirtualMachineCommands holding m_oidObjectSelf at +0x08.
 * - nCommandId, nParameters: standard VM command handler signature (unused in body).
 * - CGameEffect (0x100 bytes): m_nType at +0x08 (uint16), m_nFlags at +0x0A (uint16; low 3 bits store duration type), m_fDuration at +0x0C (float).
 * - Returns: 0 on success, -100 (VM_ERROR_STACK_UNDERFLOW) if any stack pop fails.
 * 
 * Behavior:
 * 1. Pops 6 arguments from g_pAppManager->m_pVirtualMachine (+0x9C): location (engine struct 2), nDurationType (int), effect (engine struct 0), fDuration (float), fRadius (float), and bIgnoreSelf (int).
 * 2. Writes nDurationType into the low 3 bits of pEffect->m_nFlags and stores fDuration at +0x0C.
 * 3. Queries g_pAppManager->GetServerExoApp()->GetAreaObjectQuery()->GetObjectsInRadius(pLocation, 2, fRadius, &pObjectIds, 1).
 * 4. For each returned object ID (skipping m_oidObjectSelf when bIgnoreSelf is non-zero), looks up CGameObject*, constructs a 0x100-byte CGameEffect copy, sets the effect flag if pEffect->m_nType matches g_nEffectTriggerType, calls ApplyEffect(pEffect, 0, 1), and clears the effect flag.
 * 5. Deletes pEffect and returns 0.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) keeps pEffect in edi (omitting a null check on delete) via separate void* pEffectStruct; inline GetServerExoApp() reproduces the exact push scheduling and eax/edx phase.
 */

#include <stddef.h>

struct CGameEffect {
    unsigned char m_pad00[0x08];
    unsigned short m_nType;
    unsigned short m_nFlags;
    float m_fDuration;
    unsigned char m_pad10[0xf0];

    CGameEffect(CGameEffect* pSource, int bCopy);
    ~CGameEffect();
}; // size = 0x100

extern int g_nEffectTriggerType;
extern unsigned int g_oidInvalid;

struct CGameObject {
    void ApplyEffect(CGameEffect* pEffect, int nArg1, int nArg2);
    void SetEffectFlag(int bFlag);
};

struct CAreaObjectQuery {
    int GetObjectsInRadius(void* pLocation, int nShapeType, float fRadius, unsigned int** ppObjectIds, int bFlag);
};

struct CServerExoApp {
    CAreaObjectQuery* GetAreaObjectQuery();
    CGameObject* GetGameObject(unsigned int* pObjectId);
};

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPopFloat(float* pValue);
    int StackPopEngineStructure(int nStructType, void** ppStruct);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    unsigned int m_oidObjectSelf;

    int ExecuteCommandApplyEffectAtLocation(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandApplyEffectAtLocation(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    void* pLocation;
    int nDurationType;
    void* pEffectStruct;
    float fDuration;
    float fRadius;
    int bIgnoreSelf;

    if (!pVM->StackPopEngineStructure(2, &pLocation) ||
        !pVM->StackPopInteger(&nDurationType) ||
        !pVM->StackPopEngineStructure(0, &pEffectStruct) ||
        !pVM->StackPopFloat(&fDuration) ||
        !pVM->StackPopFloat(&fRadius) ||
        !pVM->StackPopInteger(&bIgnoreSelf)) {
        return -100;
    }

    CGameEffect* pEffect = (CGameEffect*)pEffectStruct;
    pEffect->m_nFlags = (unsigned short)((pEffect->m_nFlags & 0xfff8) | nDurationType);
    pEffect->m_fDuration = fDuration;

    unsigned int oidTarget = g_oidInvalid;
    unsigned int* pObjectIds = NULL;
    int nCount = g_pAppManager->GetServerExoApp()->GetAreaObjectQuery()->GetObjectsInRadius(pLocation, 2, fRadius, &pObjectIds, 1);

    for (int i = 0; i < nCount; ++i) {
        oidTarget = pObjectIds[i];
        if (bIgnoreSelf != 0 && oidTarget == m_oidObjectSelf) {
            continue;
        }
        CGameObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(&oidTarget);
        if (pTarget != NULL) {
            new CGameEffect(pEffect, 1);
            if (pEffect->m_nType == g_nEffectTriggerType) {
                pTarget->SetEffectFlag(1);
            }
            pTarget->ApplyEffect(pEffect, 0, 1);
            pTarget->SetEffectFlag(0);
        }
    }

    delete pEffect;
    return 0;
}

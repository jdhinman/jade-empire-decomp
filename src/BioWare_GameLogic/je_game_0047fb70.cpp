// Function: je_game_0047fb70
// Address:  0x0047fb70 (269 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:31:12.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047fb70
/*
 * Notes:
 * Implements the NWScript EffectLinkEffects(effect eChildEffect, effect eParentEffect) built-in command handler. It allocates a 0x100-byte CEffect object via operator new (je_crt_006b27aa) and je_game_0050f480(1), writes the link-effect type constant to offset +0x8, and pops two engine-structure effect pointers (type 0) from g_pEngine->m_pVM (+0x9c) via je_crt_00694bd0, returning -100 (0xffffff9c) on stack underflow. It then links the two effects via je_game_00510950, sets bit flags 0x18 on byte +0xa, assigns the executing script object ID from this+0x8 as the creator via je_game_0050fe80, and finalizes the effect via je_game_0050ff00. Finally, it pushes the linked effect onto the VM stack via je_crt_00694c40 (recording -99 / 0xffffff9d if the push fails), destroys and frees the local CEffect via je_game_0050f7d0 and operator delete (je_crt_006b2306), and returns the status code. Note that a pop failure returns -100 without freeing the newly allocated CEffect.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct CId {
    uint32_t m_nVal;
    CId(uint32_t n) : m_nVal(n) {}
};

struct CEffect {
    char m_pad0[0x8];
    uint16_t m_wType;
    uint8_t m_bFlags;
    char m_padB[0x100 - 0xb];

    CEffect(int32_t nFlag);
    ~CEffect();
    void Link(CEffect* p1, CEffect* p2);
    void SetCreator(const CId& id);
    void Finalize();
};

struct CVirtualMachine {
    int32_t StackPopEngineStructure(int32_t nType, void** ppData);
    int32_t StackPushEngineStructure(int32_t nType, void* pData);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
};

extern CEngine* g_pEngine;
extern uint16_t g_wEffectType;

struct CScriptCmds {
    char m_pad0[0x8];
    uint32_t m_id08;

    int32_t ExecuteCommandEffectLinkEffects(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandEffectLinkEffects(int32_t nCmdId, int32_t nNumParams) {
    CEffect* pEff = new CEffect(1);
    pEff->m_wType = g_wEffectType;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CEffect* pChild;
    CEffect* pParent;
    if (!pVM->StackPopEngineStructure(0, (void**)&pChild)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(0, (void**)&pParent)) {
        return -100;
    }
    pEff->Link(pChild, pParent);
    pEff->m_bFlags |= 0x18;
    pEff->SetCreator(CId(m_id08));
    pEff->Finalize();
    int32_t nRet = 0;
    if (!pVM->StackPushEngineStructure(0, pEff)) {
        nRet = -99;
    }
    delete pEff;
    return nRet;
}

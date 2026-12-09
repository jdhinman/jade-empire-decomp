// Function: je_game_0048ff20
// Address:  0x0048ff20 (779 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:16:31.386Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ff20
/*
 * Notes:
 * CNWScriptCommands::ExecuteCommandSetStyleEffect (0x0048ff20, 779 B) is an NWScript virtual machine command handler in the combat/style scripting subsystem (__thiscall, 2 unused integer stack parameters nCommandId and nParameters, ret 0x8).
 * 
 * Parameters & Key Offsets:
 * - Pops five arguments from g_pAppManager->m_pVirtualMachine (+0x9c): an object ID (oidTarget), bClearMode, nStyleId, bKeepExisting, and nDuration (default -1).
 * - Resolves the target creature via g_pAppManager->GetObjectArray()->GetGameObject(CGameObjectId(oidTarget)) (+0xa0).
 * - Requires non-null pCreature, pCreature->m_pCombatData (+0x588), and pCreature->m_pEffectManager (+0x358).
 * - Uses CGameRules (+0xac) and its style controller (+0x0c) as well as virtual slots +0x11c (GetCombatCategory) and +0x124 (IsStyleActive) on CGameCreature.
 * - Updates pCreature->m_nStyleTimer (+0x5c4) and copies a 0x40-byte CStyleEffectData struct into pCreature->m_ActiveStyle (+0x5c8) before passing it to m_pEffectManager->ApplyStyleEffect(&data, 0).
 * 
 * Algorithm & Side Effects:
 * - If any StackPop call fails, returns -100 (VM stack underflow error).
 * - When the creature is valid and bKeepExisting == 0, zeroes m_nStyleTimer and calls ClearStyleEffects(0, 0).
 * - Sets nResult = 1. If bClearMode != 0, delegates to RemoveStyle(nStyleId, pCreature). Otherwise constructs CStyleEffectData, queries GetStyleType(nStyleId, nObjectType), maps the raw style type through an 18-entry indirect jump table (0->4, 1..3->1, 4->2, 6->3, 14->6, 15->10, 16->11, 11..13/17/default->0), populates m_fWeight = 1.0f, sets m_nStyleTimer and m_nHasTimer = 1 for nDuration == -1 or nDuration > 0 (otherwise timer 0), copies the 64-byte struct into m_ActiveStyle, and invokes ApplyStyleEffect.
 * - Pushes nResult onto the VM stack and returns 0 on success or -99 on push failure.
 * 
 * Compiler Codegen Notes:
 * - Inline GetObjectArray() and GetRules() getters on CAppManager cause MSVC 7.1 to load the receiver into ecx before arguments into edx.
 * - Separating cases 11/12/13/17 from default with an explicit break preserves the 0x11 range check and distinct jump-table slot pointing to xor esi, esi.
 * - Avoiding embedded char arrays inside CStyleEffectData prevents /GS cookie insertion and yields the exact 0x60-byte stack frame.
 */

struct CGameObjectId {
    unsigned long m_nId;
    CGameObjectId() {}
    CGameObjectId(unsigned long nId) : m_nId(nId) {}
};

struct CStyleEffectData {
    int m_nStyleId;          // +0x00
    int m_nPad04;            // +0x04
    int m_nObjectType;       // +0x08
    unsigned char m_bFlag;   // +0x0c
    unsigned char m_bPad0d;  // +0x0d
    unsigned char m_bPad0e;  // +0x0e
    unsigned char m_bPad0f;  // +0x0f
    float m_fWeight;         // +0x10
    int m_nPad14;            // +0x14
    int m_nPad18;            // +0x18
    int m_nHasTimer;         // +0x1c
    int m_nMappedCategory;   // +0x20
    int m_nPad24;            // +0x24
    int m_nPad28;            // +0x28
    int m_nPad2c;            // +0x2c
    int m_nPad30;            // +0x30
    int m_nPad34;            // +0x34
    int m_nPad38;            // +0x38
    int m_nPad3c;            // +0x3c (total 0x40 = 64 bytes)

    CStyleEffectData();
};

struct CStyleEffectManager {
    void ClearStyleEffects(int nParam1, int nParam2);
    void ApplyStyleEffect(CStyleEffectData* pData, int nFlag);
};

struct CGameCreature {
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
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual int GetCombatCategory();      // +0x11c (slot 71)
    virtual void VFunc72();               // +0x120 (slot 72)
    virtual unsigned char IsStyleActive();// +0x124 (slot 73)

    unsigned char m_pad004[0x354];
    CStyleEffectManager* m_pEffectManager; // +0x358
    unsigned char m_pad35c[0x22c];
    void* m_pCombatData;                   // +0x588
    unsigned char m_pad58c[0x38];
    int m_nStyleTimer;                     // +0x5c4
    CStyleEffectData m_ActiveStyle;        // +0x5c8 (0x40 bytes)
};

struct CVirtualMachine {
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CGameObjectArray {
    CGameCreature* GetGameObject(const CGameObjectId& rId);
};

struct CStyleController {
    void RemoveStyle(int nStyleId, CGameCreature* pCreature);
};

struct CGameRules {
    unsigned char m_pad00[0x0c];
    CStyleController* m_pStyleController; // +0x0c

    int GetStyleType(int nStyleId, int nObjectType);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;  // +0x9c
    CGameObjectArray* m_pObjectArray;    // +0xa0
    unsigned char m_padA4[0x08];
    CGameRules* m_pRules;                // +0xac
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
    CGameRules* GetRules() { return m_pRules; }
};

extern CAppManager* g_pAppManager;

struct CNWScriptCommands {
    int ExecuteCommandSetStyleEffect(int nCommandId, int nParameters);
};

int CNWScriptCommands::ExecuteCommandSetStyleEffect(int nCommandId, int nParameters)
{
    unsigned long oidTarget;
    int nStyleId = 0;
    int bClearMode = 0;
    int bKeepExisting = 0;
    int nDuration = -1;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;

    if (pVM->StackPopObject(&oidTarget) &&
        pVM->StackPopInteger(&bClearMode) &&
        pVM->StackPopInteger(&nStyleId) &&
        pVM->StackPopInteger(&bKeepExisting) &&
        pVM->StackPopInteger(&nDuration))
    {
        CGameCreature* pCreature = g_pAppManager->GetObjectArray()->GetGameObject(CGameObjectId(oidTarget));
        if (pCreature != 0 && pCreature->m_pCombatData != 0 && pCreature->m_pEffectManager != 0) {
            if (bKeepExisting == 0) {
                pCreature->m_nStyleTimer = 0;
                pCreature->m_pEffectManager->ClearStyleEffects(0, 0);
            }

            nResult = 1;
            if (bClearMode != 0) {
                g_pAppManager->m_pRules->m_pStyleController->RemoveStyle(nStyleId, pCreature);
            } else {
                CStyleEffectData data;
                int nObjectType = pCreature->GetCombatCategory();
                int nStyleType = g_pAppManager->GetRules()->GetStyleType(nStyleId, nObjectType);
                int nMappedCategory;
                switch (nStyleType) {
                case 4:
                    nMappedCategory = 2;
                    break;
                case 0:
                    nMappedCategory = 4;
                    break;
                case 1:
                case 2:
                case 3:
                    nMappedCategory = 1;
                    break;
                case 14:
                    nMappedCategory = 6;
                    break;
                case 15:
                    nMappedCategory = 10;
                    break;
                case 16:
                    nMappedCategory = 11;
                    break;
                case 6:
                    nMappedCategory = 3;
                    break;
                case 11:
                case 12:
                case 13:
                case 17:
                    nMappedCategory = 0;
                    break;
                default:
                    nMappedCategory = 0;
                    break;
                }

                data.m_nStyleId = nStyleId;
                data.m_nObjectType = nObjectType;
                data.m_bFlag = pCreature->IsStyleActive();
                data.m_nMappedCategory = nMappedCategory;
                data.m_fWeight = 1.0f;

                if (nDuration == -1) {
                    pCreature->m_nStyleTimer = nDuration;
                    data.m_nHasTimer = 1;
                } else if (nDuration > 0) {
                    pCreature->m_nStyleTimer = nDuration;
                    data.m_nHasTimer = 1;
                } else {
                    pCreature->m_nStyleTimer = 0;
                }

                pCreature->m_ActiveStyle = data;
                pCreature->m_pEffectManager->ApplyStyleEffect(&data, 0);
            }
        }

        return pVM->StackPushInteger(nResult) ? 0 : -99;
    }

    return -100;
}

// Function: je_game_00508300
// Address:  0x00508300 (345 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:56:02.928Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00508300
/*
 * Notes:
 * Combat rule effect handler (CCombatRuleEffectHandler::ApplyToTarget) in the BioWare Aurora game logic subsystem.
 * 
 * Parameters & Key Offsets:
 * - pTarget (CGameObject*): target object; virtual slot +0x18 (AsCreature) resolves it to a CGameCreature*.
 * - pContext (void*): non-null effect/action context guard.
 * - CGameCreature::m_actionStack at +0x698 provides GetTop() -> CActionEntry*, with virtual IsComplete() at +0x04 and m_nActionId at +0x0c.
 * - CGameCreature virtual NotifyActionResult at vtable +0x128; rule-state helpers HasRuleState, GetRuleStateValue, and SetRuleState operate on state IDs 0x2a and 0x60.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pTarget, pTarget->AsCreature(), pContext, and the top action entry on m_actionStack.
 * 2. Checks rule state 0x2a exists and equals 1; if so, fetches the top action's m_nActionId, calls NotifyActionResult(nActionId, 0, 1), and clears state 0x2a via SetRuleState(0x2a, 0, -1, 2.0f).
 * 3. If !pTopAction->IsComplete() and rule state 0x60 is set, switches on GetRuleStateValue(0x60): case 2 displays CFeedbackDialog::ShowMessage(pCreature, 0xf, 0x126a6) and case 1 displays (pCreature, 0xe, 0x1bb42), then clears state 0x60.
 * 4. Returns g_nEffectApplyResult.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /EHsc) reuses the two dead parameter stack slots ([esp+0x1c], [esp+0x20]) for the two temporary CFeedbackDialog objects with SEH states 0 (case 2) and 1 (case 1), avoiding any stack frame allocation.
 */

struct CActionEntry {
    virtual ~CActionEntry();
    virtual int IsComplete();
    unsigned char m_pad04[0x08];
    int m_nActionId;
};

struct CActionStack {
    CActionEntry* GetTop();
    unsigned char m_pad[0x10];
};

class CFeedbackDialog {
public:
    CFeedbackDialog() {}
    virtual ~CFeedbackDialog() {}
    void ShowMessage(void* pCreature, int nType, int nStrRef);
};

struct CGameCreature {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void VFunca8();
    virtual void VFuncac();
    virtual void VFuncb0();
    virtual void VFuncb4();
    virtual void VFuncb8();
    virtual void VFuncbc();
    virtual void VFuncc0();
    virtual void VFuncc4();
    virtual void VFuncc8();
    virtual void VFunccc();
    virtual void VFuncd0();
    virtual void VFuncd4();
    virtual void VFuncd8();
    virtual void VFuncdc();
    virtual void VFunce0();
    virtual void VFunce4();
    virtual void VFunce8();
    virtual void VFuncec();
    virtual void VFuncf0();
    virtual void VFuncf4();
    virtual void VFuncf8();
    virtual void VFuncfc();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10c();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11c();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void NotifyActionResult(int nActionId, int nArg1, int nArg2);

    int HasRuleState(int nStateId);
    int GetRuleStateValue(int nStateId);
    void SetRuleState(int nStateId, int nValue, int nFlags, float fDuration);

    unsigned char m_pad04[0x694];
    CActionStack m_actionStack;
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CGameCreature* AsCreature();
};

extern int g_nEffectApplyResult;

class CCombatRuleEffectHandler {
public:
    int ApplyToTarget(CGameObject* pTarget, void* pContext);
};

int CCombatRuleEffectHandler::ApplyToTarget(CGameObject* pTarget, void* pContext) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pContext != 0) {
        CGameCreature* pCreature = pTarget->AsCreature();
        CActionEntry* pTopAction = pCreature->m_actionStack.GetTop();
        if (pTopAction != 0) {
            if (pCreature->HasRuleState(0x2a) && pCreature->GetRuleStateValue(0x2a) == 1) {
                int nActionId = pCreature->m_actionStack.GetTop()->m_nActionId;
                pCreature->NotifyActionResult(nActionId, 0, 1);
                pCreature->SetRuleState(0x2a, 0, -1, 2.0f);
                if (!pTopAction->IsComplete()) {
                    if (pCreature->HasRuleState(0x60)) {
                        switch (pCreature->GetRuleStateValue(0x60)) {
                        case 2:
                            CFeedbackDialog().ShowMessage(pCreature, 0xf, 0x126a6);
                            break;
                        case 1:
                            CFeedbackDialog().ShowMessage(pCreature, 0xe, 0x1bb42);
                            break;
                        }
                        pCreature->SetRuleState(0x60, 0, -1, 2.0f);
                    }
                }
            }
        }
    }
    return g_nEffectApplyResult;
}

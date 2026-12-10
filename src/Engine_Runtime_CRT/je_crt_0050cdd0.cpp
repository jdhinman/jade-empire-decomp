// Function: je_crt_0050cdd0
// Address:  0x0050cdd0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:16:03.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cdd0
/*
 * Notes:
 * CGuiPropertySetter::SetTargetFlag evaluates a GUI binding float expression and sets a widget target's boolean flag at +0x4AC to 1 if the expression evaluates strictly greater than 0.0f, or 0 otherwise.
 * 
 * Parameters: CWidget* pWidget (UI widget whose target object is queried via vtable +0x18), CFloatExpression* pExpr (expression evaluator taking context 0), int nUnused (unused interface argument, 0x0C-byte callee cleanup). Always returns g_nPropertySetResult.
 * 
 * Key globals and fields: g_nPropertySetResult (global status integer, 1), CWidget::GetTarget() (vtable +0x18), and CWidgetTarget::m_bFlagA (flag at +0x4AC).
 * 
 * Algorithm: Validates that pWidget is non-null, pWidget->GetTarget() is non-null, and pExpr is non-null. If all checks pass, fetches pTarget = pWidget->GetTarget(), evaluates pExpr->Evaluate(0) on the x87 FPU, compares against 0.0f, and stores 1 if > 0.0f or 0 otherwise into pTarget->m_bFlagA. Returns g_nPropertySetResult across all paths.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push/pop edi inside the pWidget && GetTarget() check, emits fcomp 0.0f; fnstsw ax; test ah, 0x41; jne for the strict > 0.0f test, and tail-duplicates the return epilogue across all three exit paths.
 */

class CWidgetTarget {
public:
    int m_nPad0[299];
    int m_bFlagA;
};

class CWidget {
public:
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual void V0C(); virtual void V10(); virtual void V14();
    virtual CWidgetTarget* GetTarget();
};

class CFloatExpression {
public:
    float Evaluate(int nContext);
};

extern int g_nPropertySetResult;

class CGuiPropertySetter {
public:
    int SetTargetFlag(CWidget* pWidget, CFloatExpression* pExpr, int nUnused);
};

int CGuiPropertySetter::SetTargetFlag(CWidget* pWidget, CFloatExpression* pExpr, int nUnused) {
    if (pWidget != 0 && pWidget->GetTarget() != 0) {
        if (pExpr != 0) {
            CWidgetTarget* pTarget = pWidget->GetTarget();
            pTarget->m_bFlagA = (pExpr->Evaluate(0) > 0.0f) ? 1 : 0;
            return g_nPropertySetResult;
        }
        return g_nPropertySetResult;
    }
    return g_nPropertySetResult;
}

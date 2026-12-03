// Function: je_game_00480700
// Address:  0x00480700 (577 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:06:34.196Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480700
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp that sets the visual opacity/alpha and fade duration on a placeable or creature game object. It pops three arguments from the VM stack (object ID, target alpha float, and fade time float), looks up the target CGameObject, validates and clamps alpha to [0.0f, 1.0f] while logging a formatted script warning on out-of-range inputs, updates the object's visual representation, and pushes integer 0 back onto the VM stack.
 * 
 * Struct & Vtable Offsets:
 * - CAppManager: +0x9c = CVirtualMachine* m_pVirtualMachine; +0xa0 = CGameObjectArray* m_pObjectArray.
 * - CVirtualMachine: +0x0c = int32_t m_nRecursionLevel; +0x28 = CVirtualMachineScript m_Scripts[8] (0x28-byte stride, CExoString script name at +0x00).
 * - CGameObject: +0x20 = CExoString m_sTag; vtable +0x18 (slot 6) = AsCreature(); vtable +0x3c (slot 15) = AsPlaceable().
 * - CPlaceable / CCreature: vtable +0xcc (slot 51) = GetVisual().
 * - CCreature: +0x748 = int32_t m_bHasCustomAlpha (set to 1 when alpha is applied); +0x790 = float m_fAlpha (cached target alpha).
 * - CVisualObject: vtable +0x7c (slot 31) = SetAlpha(float fAlpha, float fFadeTime).
 * - CErrorSystem: +0x08 = CDebugLogger* m_pLogger (called with line/code 0x19f8, file string, and 256-byte formatted message).
 * 
 * ABI & Codegen Rationale: Member function on CNWVirtualMachineCommands taking two unused int32_t command/param stack args (ret 0x8) with VC7.1 /GS stack cookie guarding the 256-byte sprintf buffer at [esp+0x14..0x113] (frame size 0x118). Wrapping the body inside `if (StackPopObject && StackPopFloat && StackPopFloat)` places the -100 (stack underflow) epilogue at the end of the function. Using an inline `CGameObjectArray::GetGameObject(uint32_t nId)` forwarding `&nId` matches the copy to the temporary stack slot and the `edx`/`eax` register allocation at the lookup call. Writing `!(0.0f <= fAlpha && fAlpha <= 1.0f)` emits the exact `fld 0.0f; fcomp fAlpha; test ah, 0x41; jp` and `fld fAlpha; fcomp 1.0f; test ah, 0x41; jnp` x87 checks. Reading `m_nRecursionLevel` into a local before `sprintf` allocates `edi` inside the warning branch and forces `ebx` for `pVM`. Calling the inline setter `CCreature::SetTargetAlpha(fAlpha)` preserves the pre-call load and spill of `fAlpha` across `AsCreature()`.
 * 
 * Edge Cases: Any VM stack pop failure immediately returns -100 (stack underflow). If the object ID resolves to NULL, no visual update or warning occurs, and the command still pushes 0 onto the VM stack. Values outside [0.0f, 1.0f] are clamped to 0.0f or 1.0f after formatting both raw and clamped values into the warning log. Placeables take priority over creatures and do not write the creature-only +0x748/+0x790 fields. StackPushInteger(0) failure returns -99 (stack overflow); success returns 0.
 */

#include "je_common.h"

extern "C" int sprintf(char *buffer, const char *format, ...);

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *msg);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

struct VisualModel {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78();
    virtual void SetFade(float alpha, float duration);
};

struct SubObjectA {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8();
    virtual VisualModel *GetVisualModel();
};

struct SubObjectB : public SubObjectA {
    uint8_t pad04[0x744];
    int32_t m_bFadeEnabled;
    uint8_t pad74c[0x44];
    float m_fTargetFade;

    void SetFadeEnabled(int32_t bEnabled) { m_bFadeEnabled = bEnabled; }
    void SetTargetFade(float fFade) { m_fTargetFade = fFade; }
};

struct ScriptString {
    char *m_sString;
    uint32_t m_nBufferLength;
    const char *CStr();
};

struct GameObject {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14();
    virtual SubObjectB *AsSubObjectB();
    virtual void vfn_1c(); virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28();
    virtual void vfn_2c(); virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38();
    virtual SubObjectA *AsSubObjectA();

    uint8_t pad04[0x1c];
    ScriptString m_sTag;
};

struct VMScriptSlot {
    ScriptString m_sScriptName;
    uint32_t pad08[8];
};

struct VirtualMachine {
    uint32_t pad00[3];
    int32_t m_nRecursionLevel;
    uint32_t pad10[6];
    VMScriptSlot m_Scripts[8];

    int32_t StackPopObject(int32_t *pObjectId);
    int32_t StackPopFloat(float *pValue);
    int32_t StackPushInteger(int32_t nValue);
};

struct ObjectManager {
    GameObject *GetObjectById(const uint32_t *objectId);
    GameObject *Lookup(uint32_t objectId) {
        return GetObjectById(&objectId);
    }
};

struct GameApp {
    uint8_t pad00[0x9c];
    VirtualMachine *m_pVirtualMachine;
    ObjectManager *m_pObjectManager;
};

extern GameApp *g_pGameApp;
extern AssertSystem *g_pAssertSystem;
extern const char g_szFormat[];
extern const char g_szSourceFile[];

int32_t __stdcall sub_00480700(int32_t nCommandId, int32_t nParameters) {
    VirtualMachine *pVM = g_pGameApp->m_pVirtualMachine;
    int32_t nObjectId;
    float fAlpha;
    float fDuration;

    if (!pVM->StackPopObject(&nObjectId) ||
        !pVM->StackPopFloat(&fAlpha) ||
        !pVM->StackPopFloat(&fDuration)) {
        return -100;
    }

    GameObject *pObj = g_pGameApp->m_pObjectManager->Lookup((uint32_t)nObjectId);

    if (pObj != 0) {
        if (!(0.0f <= fAlpha && fAlpha <= 1.0f)) {
            float fClamped;
            if (fAlpha < 0.0f) {
                fClamped = 0.0f;
            } else if (fAlpha > 1.0f) {
                fClamped = 1.0f;
            } else {
                fClamped = fAlpha;
            }
            char szMsg[256];
            int32_t nLevel = pVM->m_nRecursionLevel;
            sprintf(
                szMsg,
                g_szFormat,
                pVM->m_Scripts[nLevel].m_sScriptName.CStr(),
                pObj->m_sTag.CStr(),
                (double)fAlpha,
                (double)fClamped
            );
            fAlpha = fClamped;
            g_pAssertSystem->logger->Report(0x19f8, g_szSourceFile, szMsg);
        }

        if (pObj->AsSubObjectA() != 0) {
            if (pObj->AsSubObjectA()->GetVisualModel() != 0) {
                pObj->AsSubObjectA()->GetVisualModel()->SetFade(fAlpha, fDuration);
            }
        } else if (pObj->AsSubObjectB() != 0) {
            if (pObj->AsSubObjectB()->GetVisualModel() != 0) {
                pObj->AsSubObjectB()->SetFadeEnabled(1);
                pObj->AsSubObjectB()->GetVisualModel()->SetFade(fAlpha, fDuration);
                pObj->AsSubObjectB()->SetTargetFade(fAlpha);
            }
        }
    }

    if (!pVM->StackPushInteger(0)) {
        return -99;
    }
    return 0;
}

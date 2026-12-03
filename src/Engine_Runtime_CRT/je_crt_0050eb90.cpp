// Function: je_crt_0050eb90
// Address:  0x0050eb90 (1208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:18.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050eb90
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall visual/status effect spawn helper (VA 0x0050EB90, 1208 bytes, 302 instructions, ret 0xC, local frame 0x9C, full MSVC /EHsc SEH states 0..13). Validates the target object (`pTarget` != null), its model interface via vtable slot +0x18 (`GetModel()` != null and `IsValid()` != 0), the effect parameter block (`pParams` != null), and ensures the global subsystem counter at `g_pApp->m_pSubA0` (+0xA0) -> `+0x1EC` is 0 (`<= 0` unsigned). When all guards pass, constructs an 88-byte (`0x58`) `EffectDesc` descriptor on the stack, binds `desc.m_pTarget` (+0x18), and looks up 2DA table 0x3B (59) via `*g_pTableMgr->Get2DA(0x3B)` using row index `pParams->m_nRow` (+0xD8). Populates `desc.m_fVal1` (+0x08) from column 4 and `desc.m_fVal2` (+0x0C) from column 5; if column 14 (`0x0E`) returns a non-zero integer, adds `(rand() % 100) * 0.01f` (x87 `fild`/`fmul`/`fadd`) to `fVal2` and stores it into `desc.m_fVal2`. Reads eight named columns via implicit 12-byte string temporaries (`const ExoString12&`), including conditional tag assignment from `pParams->GetTag(0)` into `desc.m_sField30` (+0x30), conditional integer field at +0x1C, 3D offset `Vector3` into `desc.m_vOffset` (+0x4C..+0x54), an integer setter, and a 12-byte string parameter passed by value (`sub esp, 0xC` + copy ctor). Branches on the final mode flag: if 0, resolves duration (`desc.m_fDuration` at +0x04) from `pParams->m_fDuration` (+0xF0) when `> 0.0f` or falls back to one of two 2DA float columns depending on `g_pApp->m_pSubA0` -> `+0x1F0 > 0`, sets `desc.m_nFlag14` (+0x14) = 1, and invokes `EffectApplierA::Apply(&desc)`; otherwise invokes `EffectApplierB::Apply(&desc)` (both 4-byte polymorphic helpers with inlined virtual destructors). Codegen notes: wrapping the body inside the guard `if` merges early-exit and post-destructor returns into a single trailing `mov eax, ds:<addr>` (`g_nDefaultRet`); implicit `const char*` -> `const ExoString12&` conversion emits explicit `lea reg, [esp+0x14]` reloads and places the temporary string at `-0xA8`; scoping `nRandomize` in an inner block lets it share stack slot `-0x9C` with `fDur` and `applierB`; inline getter `GetSubA0()` preserves `mov eax, [eax+0xA0]` register reuse at L31 and L245, aligning the entire round-robin register schedule to a 100% (302/302) exact match.
 */

#include "je_common.h"

extern "C" int __cdecl rand(void);

struct ExoString12 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    ExoString12();
    ExoString12(const char *s);
    ExoString12(const ExoString12 &other);
    ~ExoString12();
    ExoString12 &operator=(const ExoString12 &other);
};

struct ModelObj {
    int32_t IsValid();
};

struct TargetObj {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual ModelObj *GetModel();
};

struct EffectParams {
    uint8_t pad00[0xd8];
    int32_t m_nRow;
    uint8_t padDC[0x14];
    float m_fDuration;
    const ExoString12 &GetTag(int32_t idx);
};

struct SubSystemA0 {
    uint8_t pad00[0x1ec];
    uint32_t m_nField1EC;
    uint32_t m_nField1F0;
    uint32_t Get1EC() const { return m_nField1EC; }
    uint32_t Get1F0() const { return m_nField1F0; }
};

struct AppSystem {
    uint8_t pad00[0xa0];
    SubSystemA0 *m_pSubA0;
    SubSystemA0 *GetSubA0() const { return m_pSubA0; }
};

struct Table2DA {
    int32_t GetFLOATEntry(int32_t row, int32_t col, float *out);
    int32_t GetFLOATEntry(int32_t row, const ExoString12 &col, float *out);
    int32_t GetINTEntry(int32_t row, int32_t col, int32_t *out);
    int32_t GetINTEntry(int32_t row, const ExoString12 &col, int32_t *out);
    int32_t GetCExoStringEntry(int32_t row, const ExoString12 &col, ExoString12 *out);
};

struct TableManager {
    Table2DA *Get2DA(int32_t index);
};

struct TableManagerHolder {
    TableManager *m_pMgr;
};

struct EffectDesc {
    uint32_t m_nField00;
    float m_fDuration;
    float m_fVal1;
    float m_fVal2;
    uint32_t m_nField10;
    int32_t m_nFlag14;
    TargetObj *m_pTarget;
    int32_t m_nVal5;
    uint32_t m_pad20[4];
    ExoString12 m_sField30;
    uint32_t m_pad3C[4];
    Vector3 m_vOffset;

    EffectDesc();
    ~EffectDesc();
    void SetIntParam(int32_t val);
    void SetStringParam(ExoString12 str);
};

struct EffectApplierA {
    virtual ~EffectApplierA() {}
    void Apply(EffectDesc *desc);
};

struct EffectApplierB {
    virtual ~EffectApplierB() {}
    void Apply(EffectDesc *desc);
};

extern AppSystem *g_pApp;
extern TableManagerHolder *g_pTableMgr;
extern uint32_t g_nDefaultRet;


struct EffectSystem {
    uint32_t sub_0050eb90(TargetObj *pTarget, EffectParams *pParams, uint32_t nUnused);
};

uint32_t EffectSystem::sub_0050eb90(TargetObj *pTarget, EffectParams *pParams, uint32_t nUnused) {
    if (pTarget != 0 && pTarget->GetModel() != 0 && pParams != 0 && pTarget->GetModel()->IsValid() && g_pApp->GetSubA0()->Get1EC() <= 0) {
        EffectDesc desc;
        desc.m_pTarget = pTarget;
        Table2DA *p2DA = g_pTableMgr->m_pMgr->Get2DA(0x3b);
        int32_t nRow = pParams->m_nRow;

        float fVal1 = 0.0f;
        p2DA->GetFLOATEntry(nRow, 4, &fVal1);
        desc.m_fVal1 = fVal1;

        float fVal2 = 0.0f;
        p2DA->GetFLOATEntry(nRow, 5, &fVal2);
        desc.m_fVal2 = fVal2;

        {
            int32_t nRandomize;
            if (p2DA->GetINTEntry(nRow, 0xe, &nRandomize) && nRandomize != 0) {
                desc.m_fVal2 = (float)(rand() % 100) * 0.01f + fVal2;
            }
        }

        int32_t nVal4 = 0;
        p2DA->GetINTEntry(nRow, "Col1", &nVal4);
        if (nVal4 == 1) {
            desc.m_sField30 = pParams->GetTag(0);
        }

        int32_t nVal5 = 0;
        p2DA->GetINTEntry(nRow, "Col2", &nVal5);
        if (nVal5 != 0) {
            desc.m_nVal5 = nVal5;
        }

        Vector3 vOffset;
        vOffset.x = 0.0f;
        vOffset.y = 0.0f;
        vOffset.z = 0.0f;
        p2DA->GetFLOATEntry(nRow, "Col3", &vOffset.x);
        p2DA->GetFLOATEntry(nRow, "Col4", &vOffset.y);
        p2DA->GetFLOATEntry(nRow, "Col5", &vOffset.z);
        desc.m_vOffset = vOffset;

        int32_t nVal6 = 0;
        p2DA->GetINTEntry(nRow, "Col6", &nVal6);
        desc.SetIntParam(nVal6);

        ExoString12 sParam;
        p2DA->GetCExoStringEntry(nRow, "Col7", &sParam);
        desc.SetStringParam(sParam);

        int32_t nVal7 = 0;
        p2DA->GetINTEntry(nRow, "Col8", &nVal7);
        if (nVal7 == 0) {
            float fDur = 0.0f;
            if (pParams->m_fDuration > 0.0f) {
                fDur = pParams->m_fDuration;
            } else if (g_pApp->GetSubA0()->Get1F0() > 0) {
                p2DA->GetFLOATEntry(nRow, "Col9a", &fDur);
            } else {
                p2DA->GetFLOATEntry(nRow, "Col9b", &fDur);
            }
            desc.m_fDuration = fDur;
            desc.m_nFlag14 = 1;
            EffectApplierA applierA;
            applierA.Apply(&desc);
        } else {
            EffectApplierB applierB;
            applierB.Apply(&desc);
        }
    }
    return g_nDefaultRet;
}

// Function: je_crt_004b9460
// Address:  0x004b9460 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:12:34.897Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b9460
/*
 * Notes:
 * CCreature::ResetModelLayerAlpha resets the alpha opacity of a creature's primary and secondary model layers (layer IDs 0xFF and 0xFE) back to fully opaque (1.0f).
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): pointer to a `CCreature` object whose vtable exposes `GetModelController()` at slot 51 (+0xCC).
 * - `CModelController` exposes `GetLayer(int nLayerId)` at vtable slot 3 (+0x0C), returning a `CModelMesh*` for a given layer index.
 * - `CModelMesh` exposes `SetAlpha(float fAlpha, int bImmediate)` at vtable slot 82 (+0x148).
 * 
 * Algorithm and Side Effects:
 * 1. Queries `GetModelController()` and checks that both the controller and layer `0xFF` (`GetLayer(0xFF)`) are non-null.
 * 2. If present, invokes `SetAlpha(1.0f, 1)` on layer `0xFF` to immediately restore full opacity (`0x3f800000`).
 * 3. Nested inside that branch, re-queries `GetModelController()` and checks layer `0xFE` (`GetLayer(0xFE)`). If both are non-null, invokes `SetAlpha(1.0f, 1)` on layer `0xFE`.
 * 
 * Edge Cases and Compiler Details:
 * - Because the second layer check is nested inside the first `if`, layer `0xFE` is not modified if layer `0xFF` is absent.
 * - Every getter is re-invoked directly without caching in locals, causing MSVC 7.1 to emit six virtual calls to `+0xCC` and four to `+0x0C` while preserving `this` in `esi` across all 12 virtual dispatches in a zero-frame leaf-like body.
 */

#include "je_common.h"

struct CModelMesh {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63();
    virtual void V64(); virtual void V65(); virtual void V66(); virtual void V67();
    virtual void V68(); virtual void V69(); virtual void V70(); virtual void V71();
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81();
    virtual void SetAlpha(float fAlpha, int bImmediate); // +0x148
};

struct CModelController {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual CModelMesh* GetLayer(int nLayerId); // +0x0C
};

struct CCreature {
    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50();
    virtual CModelController* GetModelController(); // +0xCC

    void ResetModelLayerAlpha();
};

void CCreature::ResetModelLayerAlpha() {
    if (GetModelController() != 0 && GetModelController()->GetLayer(0xFF) != 0) {
        GetModelController()->GetLayer(0xFF)->SetAlpha(1.0f, 1);
        if (GetModelController() != 0 && GetModelController()->GetLayer(0xFE) != 0) {
            GetModelController()->GetLayer(0xFE)->SetAlpha(1.0f, 1);
        }
    }
}

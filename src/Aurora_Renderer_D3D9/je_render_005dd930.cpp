// Function: je_render_005dd930
// Address:  0x005dd930 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:43:13.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dd930
/*
 * Notes:
 * Role & Subsystem:
 * `CopySceneNodeFloatProperty` (VA 0x005dd930, 35 bytes) in `Aurora_Renderer_D3D9.cpp`. Copies a single-precision floating-point property from a source Aurora scene/renderer node to a destination node via paired virtual getter/setter methods (`+0x1d4` and `+0x1d0`). Called from `je_render_005dd9c0` as part of scene node state cloning/synchronization.
 * 
 * Parameters & Key Offsets:
 * - `pSrc` (`[esp+0x4]`, `CAuroraSceneNode*`): Source node whose float property is queried via vtable slot 117 (`+0x1d4`, `GetFloatProperty()`).
 * - `pDst` (`[esp+0x8]`, `CAuroraSceneNode*`): Destination node whose float property is updated via vtable slot 116 (`+0x1d0`, `SetFloatProperty(float)`).
 * - Both pointers must be non-null; no null validation is performed.
 * 
 * Algorithm & Side Effects:
 * - Reads `pSrc->GetFloatProperty()` via virtual dispatch (`call [eax+0x1d4]`), returning a `float` in `st(0)`.
 * - Reserves a 4-byte stack argument slot (`push ecx`), stores the returned `float` with `fstp DWORD PTR [esp]`, loads `pDst` into `ecx`, and invokes `pDst->SetFloatProperty(fValue)` via virtual dispatch (`call [edi+0x1d0]`, callee cleans 4 bytes).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Writing `pDst->SetFloatProperty(pSrc->GetFloatProperty());` causes MSVC 7.1 to hoist `pDst` into `esi` and its vtable pointer into `edi` before the getter call, then emit `push ecx; mov ecx, esi; fstp DWORD PTR [esp]; call [edi+0x1d0]` for an exact instruction-for-instruction match.
 */

#include "je_common.h"

class CAuroraSceneNode {
public:
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011();
    virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035();
    virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051();
    virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075();
    virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091();
    virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void SetFloatProperty(float fValue);   // +0x1d0 (slot 116)
    virtual float GetFloatProperty();              // +0x1d4 (slot 117)
};

void CopySceneNodeFloatProperty(CAuroraSceneNode* pSrc, CAuroraSceneNode* pDst) {
    pDst->SetFloatProperty(pSrc->GetFloatProperty());
}

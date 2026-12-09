// Function: je_render_005a8eb0
// Address:  0x005a8eb0 (221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:58:29.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a8eb0
/*
 * Notes:
 * Updates a scene model instance's position (`CSceneModelInstance::SetPosition`), shifting attached follow-parent particle emitters by the displacement delta, invalidating child mesh controller transforms, and storing/returning the new position.
 * 
 * Subsystem & Key Offsets:
 * - Part of the Aurora D3D9 scene graph (`Aurora_Renderer_D3D9.cpp`), `__thiscall Vector3 CSceneModelInstance::SetPosition(Vector3 vNewPos)` (`ret 0x10`, taking hidden `sret` pointer + 12-byte `Vector3` by value).
 * - Fields on `this`: `+0x5c` `CSceneChildNode** m_ppChildren`, `+0x60` `int m_nNumChildren`, `+0x78` `Vector3 m_vPosition`, `+0x94` `Vector3 m_vWorldPosition`, `+0x17c` `CParticleEmitter** m_ppEmitters`, `+0x180` `int m_nNumEmitters`.
 * - `CParticleEmitter` holds `uint8_t m_bFollowParent` at `+0xb4` and exposes `TranslateParticles(const Vector3*)` (`0x0059d5d0`).
 * - `CSceneChildNode` exposes virtual `GetMeshController()` at vtable `+0x58` (slot 22); `CMeshController` exposes virtual `InvalidateTransform()` at vtable `+0xe4` (slot 57).
 * 
 * Algorithm & Side Effects:
 * 1. Computes `Vector3 vDelta = vNewPos - m_vPosition`.
 * 2. Loops over all `m_nNumEmitters` emitters and invokes `TranslateParticles(&vDelta)` on each emitter with `m_bFollowParent != 0`.
 * 3. Loops over all `m_nNumChildren` child nodes, fetches each node's `CMeshController*`, and calls `InvalidateTransform()` when non-null.
 * 4. Copies `vNewPos` to `m_vPosition`, `m_vWorldPosition`, and the hidden return value slot, returning the `sret` pointer in `eax`.
 * 
 * Compiler Codegen Notes:
 * - Returning a temporary `Vector3` from inline `operator-` before assigning to `vDelta` produces the exact 0x18-byte local stack frame (`[esp+0x8..0x10]` temporary copied to `[esp+0x14..0x1c]` `vDelta`) and 68/68 exact match.
 */

#include "je_common.h"

inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

struct CParticleEmitter {
    uint8_t m_pad00[0xb4];
    uint8_t m_bFollowParent;

    void TranslateParticles(const Vector3* pDelta);
};

struct CMeshController {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual void Method33();
    virtual void Method34();
    virtual void Method35();
    virtual void Method36();
    virtual void Method37();
    virtual void Method38();
    virtual void Method39();
    virtual void Method40();
    virtual void Method41();
    virtual void Method42();
    virtual void Method43();
    virtual void Method44();
    virtual void Method45();
    virtual void Method46();
    virtual void Method47();
    virtual void Method48();
    virtual void Method49();
    virtual void Method50();
    virtual void Method51();
    virtual void Method52();
    virtual void Method53();
    virtual void Method54();
    virtual void Method55();
    virtual void Method56();
    virtual void InvalidateTransform();
};

struct CSceneChildNode {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual CMeshController* GetMeshController();
};

struct CSceneModelInstance {
    uint8_t m_pad000[0x5c];
    CSceneChildNode** m_ppChildren;
    int m_nNumChildren;
    uint8_t m_pad064[0x14];
    Vector3 m_vPosition;
    uint8_t m_pad084[0x10];
    Vector3 m_vWorldPosition;
    uint8_t m_pad0a0[0xdc];
    CParticleEmitter** m_ppEmitters;
    int m_nNumEmitters;

    Vector3 SetPosition(Vector3 vNewPos);
};

Vector3 CSceneModelInstance::SetPosition(Vector3 vNewPos) {
    Vector3 vDelta = vNewPos - m_vPosition;

    for (int i = 0; i < m_nNumEmitters; ++i) {
        CParticleEmitter* pEmitter = m_ppEmitters[i];
        if (pEmitter->m_bFollowParent) {
            pEmitter->TranslateParticles(&vDelta);
        }
    }

    for (int i = 0; i < m_nNumChildren; ++i) {
        CMeshController* pCtrl = m_ppChildren[i]->GetMeshController();
        if (pCtrl) {
            pCtrl->InvalidateTransform();
        }
    }

    m_vPosition = vNewPos;
    m_vWorldPosition = vNewPos;
    return vNewPos;
}

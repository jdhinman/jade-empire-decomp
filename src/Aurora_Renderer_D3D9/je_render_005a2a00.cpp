// Function: je_render_005a2a00
// Address:  0x005a2a00 (536 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:48:08.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2a00
/*
 * Notes:
 * `CAuroraNode::DispatchUpdate` (VA `0x005a2a00`, 621 bytes, `Aurora_Renderer_D3D9.cpp`) is a manual RTTI-style type-tag dispatcher that routes model scene-graph node update/lifecycle events to the appropriate derived node subclass without using C++ virtual dispatch.
 * 
 * ### Parameters & Struct Layout
 * - ABI: `__thiscall` (`this` in `ecx`, 2 stack arguments `pVisitor` and `nPass`, callee cleanup `ret 0x8`).
 * - `this+0x00`: `unsigned int m_uNodeType` — Aurora model node bitmask type tag (all valid node types include base bit `0x0001`).
 * 
 * ### Dispatch Table & Subclass Targets
 * Switches across 18 Aurora node type bitmasks:
 * - Dense jump table (`0x5a2c18`, 9 entries covering `0x1`–`0x9`):
 *   - `0x00001` (Base node): direct tail jump to `CAuroraNode::UpdateBase` (`0x61dd40`)
 *   - `0x00003` (Light): `CAuroraLightNode::UpdateLight` (`0x6224f0`)
 *   - `0x00005` (Emitter): `CAuroraEmitterNode::UpdateEmitter` (`0x61e5b0`)
 *   - `0x00009` (Camera): `UpdateBase` (`0x61dd40`)
 * - Binary decision tree for sparse higher bitmasks:
 *   - `0x00011`, `0x00401`, `0x01001`, `0x02001`, `0x06001`, `0x0A001`, `0x22001`, `0x40001`: `UpdateBase` (`0x61dd40`)
 *   - `0x00021` (Trimesh) & `0x00221` (Danglymesh): `CAuroraTrimeshNode::UpdateTrimesh` (`0x626e60`)
 *   - `0x00061` (Skinmesh): `CAuroraSkinmeshNode::UpdateSkinmesh` (`0x62f3a0`)
 *   - `0x00821` (Animmesh): `CAuroraAnimmeshNode::UpdateAnimmesh` (`0x626090`)
 *   - `0x04021` (Blendmesh): `CAuroraBlendmeshNode::UpdateBlendmesh` (`0x626f60`)
 *   - `0x20001` (Cloth/Physics): `CAuroraClothNode::UpdateCloth` (`0x5a11f0`)
 * - Unknown type tags fall through directly to `ret 0x8` as a safe no-op.
 * 
 * ### Compiler Codegen
 * Compiled with MSVC 7.1 `/O2 /Oy /G7`: each derived accessor (`AsLight()`, etc.) uses `if (IsType(MASK)) return (TDerived*)this; return 0;` where `IsType` returns `bool`. This preserves `this` in `ecx`, keeps `m_uNodeType` in `eax` (copied to `edx` for the switch), emits the branchless `and/sub/neg/sbb/not/and eax, ecx; mov ecx, eax` safe-downcast sequence (8-bit `al` for masks <= `0xFF`, 32-bit `eax` otherwise), uses `/G7` `sub edx, 0x1` for the jump-table bias, and tail-calls every target method directly with `jmp`.
 */

struct CRenderVisitor;
class CAuroraLightNode;
class CAuroraEmitterNode;
class CAuroraTrimeshNode;
class CAuroraSkinmeshNode;
class CAuroraAnimmeshNode;
class CAuroraBlendmeshNode;
class CAuroraClothNode;

class CAuroraNode {
public:
    unsigned int m_uNodeType;

    void DispatchUpdate(CRenderVisitor* pVisitor, int nPass);
    void UpdateBase(CRenderVisitor* pVisitor, int nPass);

    bool IsType(unsigned int uMask) const { return (m_uNodeType & uMask) == uMask; }

    CAuroraLightNode* AsLight() { if (IsType(0x3)) return (CAuroraLightNode*)this; return 0; }
    CAuroraEmitterNode* AsEmitter() { if (IsType(0x5)) return (CAuroraEmitterNode*)this; return 0; }
    CAuroraNode* AsCamera() { if (IsType(0x9)) return this; return 0; }
    CAuroraNode* AsReference() { if (IsType(0x11)) return this; return 0; }
    CAuroraTrimeshNode* AsTrimesh() { if (IsType(0x21)) return (CAuroraTrimeshNode*)this; return 0; }
    CAuroraSkinmeshNode* AsSkinmesh() { if (IsType(0x61)) return (CAuroraSkinmeshNode*)this; return 0; }
    CAuroraTrimeshNode* AsDanglymesh() { if (IsType(0x221)) return (CAuroraTrimeshNode*)this; return 0; }
    CAuroraNode* AsAabb() { if (IsType(0x401)) return this; return 0; }
    CAuroraAnimmeshNode* AsAnimmesh() { if (IsType(0x821)) return (CAuroraAnimmeshNode*)this; return 0; }
    CAuroraNode* AsHelperNode() { if (IsType(0x1001)) return this; return 0; }
    CAuroraNode* AsCollisionNode() { if (IsType(0x2001)) return this; return 0; }
    CAuroraBlendmeshNode* AsBlendmesh() { if (IsType(0x4021)) return (CAuroraBlendmeshNode*)this; return 0; }
    CAuroraNode* AsPortalNode() { if (IsType(0x6001)) return this; return 0; }
    CAuroraNode* AsOccluderNode() { if (IsType(0xA001)) return this; return 0; }
    CAuroraClothNode* AsCloth() { if (IsType(0x20001)) return (CAuroraClothNode*)this; return 0; }
    CAuroraNode* AsEffectAnchorNode() { if (IsType(0x22001)) return this; return 0; }
    CAuroraNode* AsDummyNode() { if (IsType(0x40001)) return this; return 0; }
};

class CAuroraLightNode : public CAuroraNode { public: void UpdateLight(CRenderVisitor* pVisitor, int nPass); };
class CAuroraEmitterNode : public CAuroraNode { public: void UpdateEmitter(CRenderVisitor* pVisitor, int nPass); };
class CAuroraTrimeshNode : public CAuroraNode { public: void UpdateTrimesh(CRenderVisitor* pVisitor, int nPass); };
class CAuroraSkinmeshNode : public CAuroraNode { public: void UpdateSkinmesh(CRenderVisitor* pVisitor, int nPass); };
class CAuroraAnimmeshNode : public CAuroraNode { public: void UpdateAnimmesh(CRenderVisitor* pVisitor, int nPass); };
class CAuroraBlendmeshNode : public CAuroraNode { public: void UpdateBlendmesh(CRenderVisitor* pVisitor, int nPass); };
class CAuroraClothNode : public CAuroraNode { public: void UpdateCloth(CRenderVisitor* pVisitor, int nPass); };

void CAuroraNode::DispatchUpdate(CRenderVisitor* pVisitor, int nPass) {
    switch (m_uNodeType) {
        case 0x00001: UpdateBase(pVisitor, nPass); break;
        case 0x00003: AsLight()->UpdateLight(pVisitor, nPass); break;
        case 0x00005: AsEmitter()->UpdateEmitter(pVisitor, nPass); break;
        case 0x00009: AsCamera()->UpdateBase(pVisitor, nPass); break;
        case 0x00011: AsReference()->UpdateBase(pVisitor, nPass); break;
        case 0x00021: AsTrimesh()->UpdateTrimesh(pVisitor, nPass); break;
        case 0x00061: AsSkinmesh()->UpdateSkinmesh(pVisitor, nPass); break;
        case 0x00221: AsDanglymesh()->UpdateTrimesh(pVisitor, nPass); break;
        case 0x00401: AsAabb()->UpdateBase(pVisitor, nPass); break;
        case 0x00821: AsAnimmesh()->UpdateAnimmesh(pVisitor, nPass); break;
        case 0x01001: AsHelperNode()->UpdateBase(pVisitor, nPass); break;
        case 0x02001: AsCollisionNode()->UpdateBase(pVisitor, nPass); break;
        case 0x04021: AsBlendmesh()->UpdateBlendmesh(pVisitor, nPass); break;
        case 0x06001: AsPortalNode()->UpdateBase(pVisitor, nPass); break;
        case 0x0A001: AsOccluderNode()->UpdateBase(pVisitor, nPass); break;
        case 0x20001: AsCloth()->UpdateCloth(pVisitor, nPass); break;
        case 0x22001: AsEffectAnchorNode()->UpdateBase(pVisitor, nPass); break;
        case 0x40001: AsDummyNode()->UpdateBase(pVisitor, nPass); break;
    }
}

// Function: je_crt_004ffc40
// Address:  0x004ffc40 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:45:45.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffc40
/*
 * Notes:
 * Subsystem & Role:
 * Vector property forwarding method (`CVisualEffectNode::SetPositionVector`, `__thiscall`, 55 bytes) in `Engine_Runtime_CRT.cpp`. Guards access to an attached polymorphic render entity at offset `+0x40`, copies the incoming 3D vector into a 12-byte local stack copy, and forwards it to virtual slot 120 (`vtable+0x1e0`).
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX`): pointer to `CVisualEffectNode` containing `IRenderableEntity* m_pRenderEntity` at byte offset `+0x40`.
 * - `vPosition` (`[esp+0x10]` after `sub esp, 0xc`): `const Vector3&` reference to a 12-byte `(float x, float y, float z)` vector.
 * - `IRenderableEntity`: exposes virtual method `SetVectorProperty(int32_t nPropertyId, const Vector3* pVector)` at vtable slot 120 (`+0x1e0`).
 * 
 * Algorithm & Edge Cases:
 * 1. Checks whether `m_pRenderEntity` (`[ecx+0x40]`) is non-null; if null, exits immediately after releasing the 12-byte stack frame.
 * 2. Copies all three 32-bit components of `vPosition` (`x`, `y`, `z`) into a local stack `Vector3 vTemp` (`[esp+0x0]..[esp+0x8]`), isolating the callee from mutating or aliasing the caller's input vector.
 * 3. Invokes `m_pRenderEntity->SetVectorProperty(1, &vTemp)` via virtual dispatch (`call DWORD PTR [edx+0x1e0]`).
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy` without saving any callee-saved registers (`ESI`/`EDI`/`EBX` unused), allocating the 12-byte `Vector3` local via `sub esp, 0xc`, interleaving the store of `vTemp.y` (`mov DWORD PTR [esp+0x8], edx`) after `push eax`, and cleaning up with `add esp, 0xc; ret 0x4`.
 */

#include "je_common.h"

class IRenderableEntity {
public:
    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003();
    virtual void Slot004(); virtual void Slot005(); virtual void Slot006(); virtual void Slot007();
    virtual void Slot008(); virtual void Slot009(); virtual void Slot010(); virtual void Slot011();
    virtual void Slot012(); virtual void Slot013(); virtual void Slot014(); virtual void Slot015();
    virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023();
    virtual void Slot024(); virtual void Slot025(); virtual void Slot026(); virtual void Slot027();
    virtual void Slot028(); virtual void Slot029(); virtual void Slot030(); virtual void Slot031();
    virtual void Slot032(); virtual void Slot033(); virtual void Slot034(); virtual void Slot035();
    virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043();
    virtual void Slot044(); virtual void Slot045(); virtual void Slot046(); virtual void Slot047();
    virtual void Slot048(); virtual void Slot049(); virtual void Slot050(); virtual void Slot051();
    virtual void Slot052(); virtual void Slot053(); virtual void Slot054(); virtual void Slot055();
    virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063();
    virtual void Slot064(); virtual void Slot065(); virtual void Slot066(); virtual void Slot067();
    virtual void Slot068(); virtual void Slot069(); virtual void Slot070(); virtual void Slot071();
    virtual void Slot072(); virtual void Slot073(); virtual void Slot074(); virtual void Slot075();
    virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083();
    virtual void Slot084(); virtual void Slot085(); virtual void Slot086(); virtual void Slot087();
    virtual void Slot088(); virtual void Slot089(); virtual void Slot090(); virtual void Slot091();
    virtual void Slot092(); virtual void Slot093(); virtual void Slot094(); virtual void Slot095();
    virtual void Slot096(); virtual void Slot097(); virtual void Slot098(); virtual void Slot099();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103();
    virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107();
    virtual void Slot108(); virtual void Slot109(); virtual void Slot110(); virtual void Slot111();
    virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115();
    virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119();
    virtual void SetVectorProperty(int32_t nPropertyId, const Vector3* pVector);
};

class CVisualEffectNode {
public:
    unsigned char m_pad00[0x40];
    IRenderableEntity* m_pRenderEntity;

    void SetPositionVector(const Vector3& vPosition);
};

void CVisualEffectNode::SetPositionVector(const Vector3& vPosition) {
    if (m_pRenderEntity != 0) {
        Vector3 vTemp = vPosition;
        m_pRenderEntity->SetVectorProperty(1, &vTemp);
    }
}

// Function: je_render_0059f620
// Address:  0x0059f620 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:04:24.478Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059f620
/*
 * Notes:
 * CAurSceneNode::SetTargetPosition (VA 0x0059F620, 57 bytes, Aurora_Renderer_D3D9.cpp) updates a 3-component vector property (`m_vTargetPosition` at `+0x14C`) on an Aurora scene node, marks the node's 16-bit transform/state dirty flag (`m_bTransformDirty` at `+0x12E`), and optionally dispatches a virtual change notification.
 * 
 * Parameters & Struct Layout:
 * - `this` (`CAurSceneNode*`, ECX): Aurora scene/render node with vtable pointer at `+0x00`, `uint16_t m_bTransformDirty` at `+0x12E`, and `Vector3 m_vTargetPosition` (12 bytes) at `+0x14C`.
 * - `vPosition` (`Vector3`, `[esp+4..+0xF]`): 12-byte 3D vector passed by value.
 * - `bNotify` (`int32_t`, `[esp+0x10]`): Non-zero flag requesting notification via virtual slot 140 (`vtable+0x230`).
 * 
 * Algorithm & Side Effects:
 * 1. Sets `this->m_bTransformDirty = 1`.
 * 2. Copies the 12-byte `vPosition` into `this->m_vTargetPosition`.
 * 3. If `bNotify != 0`, invokes `this->NotifyPropertyChanged(3, 0)` through `vtable+0x230`.
 * 
 * Codegen Notes:
 * MSVC 7.1 `/O2` hoists `cmp DWORD PTR [esp+0x10], 0` to the function entry (keeping EFLAGS live across the `mov`/`lea` stores), interleaves `mov WORD PTR [ecx+0x12e], 1` between loading and storing `vPosition.z` when `m_bTransformDirty = 1` precedes `m_vTargetPosition = vPosition`, and branches directly to `ret 0x10` when `bNotify == 0`.
 */

#include "je_common.h"

class CAurSceneNode {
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
    virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123();
    virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127();
    virtual void Slot128(); virtual void Slot129(); virtual void Slot130(); virtual void Slot131();
    virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135();
    virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139();
    virtual void NotifyPropertyChanged(int32_t nPropertyId, int32_t nFlags);

    uint8_t m_pad004[0x12A];
    uint16_t m_bTransformDirty;
    uint8_t m_pad130[0x1C];
    Vector3 m_vTargetPosition;

    void SetTargetPosition(Vector3 vPosition, int32_t bNotify);
};

void CAurSceneNode::SetTargetPosition(Vector3 vPosition, int32_t bNotify) {
    m_bTransformDirty = 1;
    m_vTargetPosition = vPosition;
    if (bNotify != 0) {
        NotifyPropertyChanged(3, 0);
    }
}

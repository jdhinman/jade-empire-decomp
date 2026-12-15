// Function: je_game_00469290
// Address:  0x00469290 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:03:59.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00469290
/*
 * Notes:
 * CGameObject::GetAttachmentWorldPos (BioWare_GameLogic.cpp, __thiscall, ECX=this, 1 hidden sret arg, ret 0x4) returns a 12-byte CVector3 world position for an attached transform node, or the zero vector when unattached.
 * 
 * Layout & Interfaces:
 * - this+0x00: vtable pointer; slot 31 (vtable+0x7C) is virtual CVector3 TransformPoint(const CVector3& vPoint), returning a 12-byte CVector3 via hidden sret pointer.
 * - this+0x4C (CAttachment* m_pAttachment): optional attachment pointer.
 * - m_pAttachment+0x48 (CTransformNode* m_pTransform): optional transform node pointer.
 * - m_pTransform+0x44 (CVector3 m_vPosition): 12-byte local position vector passed by const reference.
 * - Return value: 12-byte CVector3 written to the caller's hidden sret pointer ([esp+0x10] after sub esp, 0xC) and returned in EAX.
 * 
 * Algorithm & Codegen Notes:
 * Evaluates a single ternary expression checking m_pAttachment != 0 && m_pAttachment->m_pTransform != 0. MSVC 7.1 (/O2) allocates a 12-byte temporary on the stack (sub esp, 0xC); the true branch passes &temp as sret to vtable+0x7C (returning EAX=&temp), while the false branch zero-initializes temp via three immediate stores and loads lea eax, [esp]. Both paths converge on a shared 3-dword ESI copy into the caller's sret buffer.
 */

#include "je_common.h"

struct CVector3
{
    float x;
    float y;
    float z;

    CVector3(float fx, float fy, float fz)
        : x(fx), y(fy), z(fz)
    {
    }
};

struct CTransformNode
{
    uint8_t  m_pad00[0x44]; // 0x00 .. 0x43
    CVector3 m_vPosition;   // 0x44 .. 0x4F
};

struct CAttachment
{
    uint8_t         m_pad00[0x48]; // 0x00 .. 0x47
    CTransformNode* m_pTransform;  // 0x48
};

class CGameObject
{
public:
    uint8_t      m_pad04[0x48]; // 0x04 .. 0x4B
    CAttachment* m_pAttachment; // 0x4C

    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual CVector3 TransformPoint(const CVector3& vPoint) = 0;

    CVector3 GetAttachmentWorldPos();
};

CVector3 CGameObject::GetAttachmentWorldPos()
{
    return (m_pAttachment != 0 && m_pAttachment->m_pTransform != 0)
        ? TransformPoint(m_pAttachment->m_pTransform->m_vPosition)
        : CVector3(0.0f, 0.0f, 0.0f);
}

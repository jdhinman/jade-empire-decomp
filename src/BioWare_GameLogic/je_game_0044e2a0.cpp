// Function: je_game_0044e2a0
// Address:  0x0044e2a0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:02:40.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e2a0
/*
 * Notes:
 * CActorTargetBinding::BindTargetObject (0x0044E2A0, 101 bytes, BioWare_GameLogic.cpp) binds this actor component to a target game object ID and re-attaches the target's attachment controller to m_oidOwner.
 * 
 * Parameters & Layout:
 * - this (CActorTargetBinding*): actor binding object holding uint32_t m_oidOwner (+0x44) and uint32_t m_oidBoundTarget (+0x64).
 * - oidTarget (uint32_t): object ID of the target entity passed by value (ret 0x4).
 * - Global g_pAppManager (0x0076C924): provides inline GetClientExoApp() (+0xA0) with GetGameObject(const uint32_t&) (0x00461950).
 * - CGameWorldObject: vtable slot +0x7C (GetAttachmentController) returns CObjectAttachment* providing DetachCurrentTarget (0x004DAA30) and AttachToOwner(uint32_t) (0x004DA1D0).
 * 
 * Algorithm & Side Effects:
 * Stores oidTarget into m_oidBoundTarget (+0x64) and resolves the target object via g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget) (passing the address of the stack parameter). If the target object exists: first checks GetAttachmentController() and calls DetachCurrentTarget() if non-null; then reads m_oidOwner (+0x44) into a local, checks GetAttachmentController() again, and calls AttachToOwner(oidOwner) if non-null.
 * 
 * Modding & Codegen Notes:
 * Used when transferring or binding actor visual/gameplay attachments between world objects. Caching oidOwner = m_oidOwner before the second GetAttachmentController() call reproduces MSVC 7.1's exact load of [edi+0x44] into edi prior to vtable +0x7C.
 */

#include "je_common.h"

class CObjectAttachment {
public:
    void DetachCurrentTarget();
    void AttachToOwner(uint32_t oidOwner);
};

class CGameWorldObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void Pad30() = 0;
    virtual CObjectAttachment* GetAttachmentController() = 0;
};

class CClientExoApp {
public:
    CGameWorldObject* GetGameObject(const uint32_t& oidObject);
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CActorTargetBinding {
public:
    unsigned char m_pad00[0x44];
    uint32_t m_oidOwner;
    unsigned char m_pad48[0x1C];
    uint32_t m_oidBoundTarget;

    uint32_t GetBoundTarget() { return m_oidBoundTarget; }
    void BindTargetObject(uint32_t oidTarget);
};

void CActorTargetBinding::BindTargetObject(uint32_t oidTarget) {
    m_oidBoundTarget = oidTarget;
    CGameWorldObject* pTarget = g_pAppManager->GetClientExoApp()->GetGameObject(GetBoundTarget());
    if (pTarget) {
        if (pTarget->GetAttachmentController()) {
            pTarget->GetAttachmentController()->DetachCurrentTarget();
        }
        uint32_t oidOwner = m_oidOwner;
        if (pTarget->GetAttachmentController()) {
            pTarget->GetAttachmentController()->AttachToOwner(oidOwner);
        }
    }
}

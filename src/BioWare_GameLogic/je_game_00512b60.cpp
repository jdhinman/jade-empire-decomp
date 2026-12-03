// Function: je_game_00512b60
// Address:  0x00512b60 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:14.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00512b60
/*
 * Notes:
 * Purpose: Member function sub_00512b60 (BioWare_GameLogic.cpp, 190 bytes) resolves a target game object by its stored object ID, obtains its visual/rendering component, triggers a pre-update notification on the game object, and applies a resource-referenced visual effect with parameters (empty/tag resref, member resref, 0, 0xFF).
 * 
 * Struct Layouts & Offsets:
 * - VisualAction (this in ECX): offset +0x24 holds a 16-byte ResourceRef (copied via je_res_00656be0); offset +0x3C holds a 32-bit target object ID (uint32_t).
 * - GameAppManager (global pointer): offset +0xA0 holds ObjectArray* m_pObjectArray; lookup calls __thiscall je_game_00461950(uint32_t* pObjectId).
 * - GameObject (vtable): slot 6 (+0x18) is NotifyVisualUpdate(); slot 51 (+0xCC) is GetVisualComponent().
 * - VisualComponent (vtable): slot 7 (+0x1C) is ApplyVisualEffect(ResourceRef, ResourceRef, int, int) taking two 16-byte ResourceRef values by value (constructed directly onto the call stack via je_res_00656be0 and je_res_00656c00 with trivial destructor), followed by 0 and 0xFF.
 * 
 * ABI, SEH & Codegen Rationale:
 * - Standard MSVC 2003 /EHsc SEH frame (fs:0x0, local_frame=0x14) arises naturally from a 12-byte RAII ScopeGuard constructed via je_crt_00653480 and destroyed via je_render_005a1a50 at epilogue (stack slot [esp+0x14], EH state 0 during body and -1 on exit).
 * - The remaining 8 bytes of the 0x14 local frame hold nObjectId ([esp+0x0C]) and MSVC's hidden 4-byte parameter-construction pointer temporary ([esp+0x10]) written as mov [esp+0x28/0x38], esp before constructing the two by-value ResourceRef arguments.
 * - Assigning ObjectArray* pArray = g_pAppManager->m_pObjectArray after copying nObjectId = m_nTargetObjectId makes MSVC 2003 load g_pAppManager into ECX and dereference [ecx+0xA0] prior to pushing lea edx, [esp+0x0C].
 * 
 * Edge Cases:
 * - Early-out null guards skip all visual calls if GetGameObject returns NULL or if GetVisualComponent (+0xCC) returns NULL; in both paths the ScopeGuard destructor still runs cleanly before restoring fs:0x0.
 */

#include "je_common.h"

struct ResourceRef {
    char m_szResRef[16];
    ResourceRef(const ResourceRef& other);
    ResourceRef(const char* pszName);
};

struct ScopeGuard {
    uint32_t m_nData[3];
    ScopeGuard();
    ~ScopeGuard();
};

class VisualComponent {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void ApplyVisualEffect(ResourceRef resTag, ResourceRef resEffect, int nParam, int nFlags);
};

class GameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void NotifyVisualUpdate();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual VisualComponent* GetVisualComponent();
};

class ObjectArray {
public:
    GameObject* GetGameObject(uint32_t* pObjectId);
};

class GameAppManager {
public:
    uint8_t m_pad0[0xA0];
    ObjectArray* m_pObjectArray;
};

extern GameAppManager* g_pAppManager;

class VisualAction {
public:
    uint8_t m_pad0[0x24];
    ResourceRef m_resEffect;
    uint8_t m_pad1[0x08];
    uint32_t m_nTargetObjectId;

    void sub_00512b60();
};

void VisualAction::sub_00512b60() {
    ScopeGuard guard;
    uint32_t nObjectId = m_nTargetObjectId;
    ObjectArray* pArray = g_pAppManager->m_pObjectArray;
    GameObject* pObj = pArray->GetGameObject(&nObjectId);
    if (pObj != 0) {
        VisualComponent* pVis = pObj->GetVisualComponent();
        if (pVis != 0) {
            pObj->NotifyVisualUpdate();
            pVis->ApplyVisualEffect(ResourceRef(""), m_resEffect, 0, 0xFF);
        }
    }
}

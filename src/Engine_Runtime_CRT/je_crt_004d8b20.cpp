// Function: je_crt_004d8b20
// Address:  0x004d8b20 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:30:33.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8b20
/*
 * Notes:
 * CheckObjectInteraction resolves a source game object by its CObjectId and dispatches an interaction-capability check against a target CObjectId based on whether the source is a creature or a placeable.
 * 
 * Parameters: CObjectId nSourceId and CObjectId nTargetId (passed by value via cdecl; CObjectId has a user-defined copy constructor with a self-assignment guard).
 * 
 * Algorithm: looks up CGameObject* pObj via g_pAppManager->m_pClientExoApp->GetGameObject(&nSourceId) (m_pClientExoApp at +0xA0). If pObj->AsCreature() (vtable offset +0x18) is non-null, returns pObj->CanCreatureInteract(nTargetId). Otherwise, if pObj->AsPlaceable() (vtable offset +0x3C) is non-null, returns pObj->CanPlaceableInteract(nTargetId). If neither cast succeeds, returns 0.
 * 
 * Under MSVC 7.1 /O2, passing CObjectId by value with a guarded copy constructor emits push ecx / mov eax, esp / lea ecx, [esp+0x10] / cmp eax, ecx / je / mov edx, [esp+0x10] / mov [eax], edx at both call sites, matching all 42 instructions with zero stack delta.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual CGameObject* AsCreature();
    virtual void V1C(); virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38();
    virtual CGameObject* AsPlaceable();

    int CanCreatureInteract(CObjectId nTargetId);
    int CanPlaceableInteract(CObjectId nTargetId);
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(CObjectId* pObjId);
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

int CheckObjectInteraction(CObjectId nSourceId, CObjectId nTargetId) {
    CGameObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(&nSourceId);
    if (pObj->AsCreature() != 0) {
        return pObj->CanCreatureInteract(nTargetId);
    }
    if (pObj->AsPlaceable() != 0) {
        return pObj->CanPlaceableInteract(nTargetId);
    }
    return 0;
}

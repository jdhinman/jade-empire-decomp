// Function: je_game_004b7650
// Address:  0x004b7650 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:32.666Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b7650
/*
 * Notes:
 * CGameActor::ScaleOwnedObjectSpeeds iterates over all active game objects registered on CClientExoApp, scales the animation speed of every visual object owned by this actor, and propagates the updated speed to the object's underlying Aurora render object.
 * 
 * Subsystem & Parameters:
 * - Part of the game object / animation subsystem (CGameActor, __thiscall, cleans 4 bytes via ret 0x4).
 * - Takes float fMultiplier, a multiplicative factor applied to each owned visual object's animation speed.
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (+0xA0 -> CClientExoApp*).
 * - CClientExoApp::m_aObjects starts at +0xC4, with element count m_nCount at +0xCC (+0x08 within CGameObjectList).
 * - CGameActor::m_nObjectId resides at +0x08.
 * - CGameObject vtable slot +0x1C (AsVisualObject) returns CGameVisualObject* or null.
 * - CGameVisualObject stores CAurModel* m_pModel at +0x300, m_nOwnerId at +0x374, and float m_fAnimSpeed at +0x3A4.
 * - CAurModel vtable slot +0x0C (GetSubObject(0xFF)) returns CAurObject*; CAurObject vtable slot +0x1D0 sets the animation speed.
 * 
 * Algorithm & Side Effects:
 * - Caches CClientExoApp* and object count before entering the loop (skipping loop setup entirely when m_nCount <= 0).
 * - For each index i in [0, nCount), fetches the object via GetAt(i), checks non-null and AsVisualObject(), then matches pVisual->m_nOwnerId == m_nObjectId.
 * - Multiplies pVisual->m_fAnimSpeed by fMultiplier, stores the new value back, and if m_pModel and its 0xFF sub-object are non-null, calls SetAnimationSpeed(fNewSpeed).
 * 
 * Compiler Codegen Notes:
 * - Caching fMultiplier * pVisual->m_fAnimSpeed in a local float before storing to m_fAnimSpeed produces the exact fst [esp+0x14] / fstp [eax+0x3A4] sequence under MSVC 7.1 (/O2), matching all 58 instructions identically.
 */

class CAurObject {
public:
    virtual void Pad000(); virtual void Pad004(); virtual void Pad008(); virtual void Pad00C();
    virtual void Pad010(); virtual void Pad014(); virtual void Pad018(); virtual void Pad01C();
    virtual void Pad020(); virtual void Pad024(); virtual void Pad028(); virtual void Pad02C();
    virtual void Pad030(); virtual void Pad034(); virtual void Pad038(); virtual void Pad03C();
    virtual void Pad040(); virtual void Pad044(); virtual void Pad048(); virtual void Pad04C();
    virtual void Pad050(); virtual void Pad054(); virtual void Pad058(); virtual void Pad05C();
    virtual void Pad060(); virtual void Pad064(); virtual void Pad068(); virtual void Pad06C();
    virtual void Pad070(); virtual void Pad074(); virtual void Pad078(); virtual void Pad07C();
    virtual void Pad080(); virtual void Pad084(); virtual void Pad088(); virtual void Pad08C();
    virtual void Pad090(); virtual void Pad094(); virtual void Pad098(); virtual void Pad09C();
    virtual void Pad0A0(); virtual void Pad0A4(); virtual void Pad0A8(); virtual void Pad0AC();
    virtual void Pad0B0(); virtual void Pad0B4(); virtual void Pad0B8(); virtual void Pad0BC();
    virtual void Pad0C0(); virtual void Pad0C4(); virtual void Pad0C8(); virtual void Pad0CC();
    virtual void Pad0D0(); virtual void Pad0D4(); virtual void Pad0D8(); virtual void Pad0DC();
    virtual void Pad0E0(); virtual void Pad0E4(); virtual void Pad0E8(); virtual void Pad0EC();
    virtual void Pad0F0(); virtual void Pad0F4(); virtual void Pad0F8(); virtual void Pad0FC();
    virtual void Pad100(); virtual void Pad104(); virtual void Pad108(); virtual void Pad10C();
    virtual void Pad110(); virtual void Pad114(); virtual void Pad118(); virtual void Pad11C();
    virtual void Pad120(); virtual void Pad124(); virtual void Pad128(); virtual void Pad12C();
    virtual void Pad130(); virtual void Pad134(); virtual void Pad138(); virtual void Pad13C();
    virtual void Pad140(); virtual void Pad144(); virtual void Pad148(); virtual void Pad14C();
    virtual void Pad150(); virtual void Pad154(); virtual void Pad158(); virtual void Pad15C();
    virtual void Pad160(); virtual void Pad164(); virtual void Pad168(); virtual void Pad16C();
    virtual void Pad170(); virtual void Pad174(); virtual void Pad178(); virtual void Pad17C();
    virtual void Pad180(); virtual void Pad184(); virtual void Pad188(); virtual void Pad18C();
    virtual void Pad190(); virtual void Pad194(); virtual void Pad198(); virtual void Pad19C();
    virtual void Pad1A0(); virtual void Pad1A4(); virtual void Pad1A8(); virtual void Pad1AC();
    virtual void Pad1B0(); virtual void Pad1B4(); virtual void Pad1B8(); virtual void Pad1BC();
    virtual void Pad1C0(); virtual void Pad1C4(); virtual void Pad1C8(); virtual void Pad1CC();
    virtual void SetAnimationSpeed(float fSpeed);
};

class CAurModel {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CAurObject* GetSubObject(int nIndex);
};

class CGameVisualObject {
public:
    unsigned char m_pad00[0x300];
    CAurModel* m_pModel;
    unsigned char m_pad304[0x70];
    unsigned int m_nOwnerId;
    unsigned char m_pad378[0x2C];
    float m_fAnimSpeed;
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual CGameVisualObject* AsVisualObject();
};

class CGameObjectList {
public:
    unsigned char m_pad00[0x8];
    int m_nCount;

    CGameObject* GetAt(int nIndex);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xC4];
    CGameObjectList m_aObjects;
};

struct CAppManager {
    unsigned char m_pad00[0xA0];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CGameActor {
public:
    unsigned char m_pad00[0x8];
    unsigned int m_nObjectId;

    void ScaleOwnedObjectSpeeds(float fMultiplier);
};

void CGameActor::ScaleOwnedObjectSpeeds(float fMultiplier)
{
    CClientExoApp* pClient = g_pAppManager->m_pClientExoApp;
    int nCount = pClient->m_aObjects.m_nCount;
    for (int i = 0; i < nCount; ++i)
    {
        CGameObject* pObj = pClient->m_aObjects.GetAt(i);
        if (pObj != 0 && pObj->AsVisualObject() != 0)
        {
            CGameVisualObject* pVisual = pObj->AsVisualObject();
            if (pVisual->m_nOwnerId == m_nObjectId)
            {
                float fNewSpeed = fMultiplier * pVisual->m_fAnimSpeed;
                pVisual->m_fAnimSpeed = fNewSpeed;
                if (pVisual->m_pModel != 0)
                {
                    CAurObject* pAurObj = pVisual->m_pModel->GetSubObject(0xFF);
                    if (pAurObj != 0)
                    {
                        pAurObj->SetAnimationSpeed(fNewSpeed);
                    }
                }
            }
        }
    }
}

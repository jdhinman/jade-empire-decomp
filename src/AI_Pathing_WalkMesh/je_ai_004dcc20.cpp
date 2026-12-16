// Function: je_ai_004dcc20
// Address:  0x004dcc20 (906 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:39:53.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004dcc20
/*
 * Notes:
 * Subsystem & Purpose: CGameObject_AI::StartConversation(unsigned long oidObjectToDialog, const CResRef& resDialog, int bPlayHello, int bUseCamera) in Jade Empire AI_Pathing_WalkMesh / cgameobject_ai.cpp (VA 0x004dcc20, 906 bytes, 277 instructions). Initiates an interactive dialogue between the owning game object and a target object: validates that no conversation is already active, resets conversation timer/state fields, resolves `oidObjectToDialog` through `CObjectStorage::GetGameObject`, resolves the `.dlg` `CResRef` (falling back to `GetConversationResref()` when empty and asserting at `.\cgameobject_ai.cpp:0xc92`), loads the `CResGFF` (`0x7ed`, `"DLG "`), constructs and loads `CConversation`, enters cutscene/camera mode and triggers animation 8 when talking to the player, runs `CheckStart` + `HandleResponse`, clears Focus Mode flag `0x12`, and points the player creature's look-at controller toward the speaker or override target. Called from `CGameObject::StartConversation` wrapper at `0x00479ec0`.
 * 
 * Calling Convention & Registers: __thiscall member function (this = CGameObject_AI* in ECX, preserved in ESI; 4 stack arguments cleaned via `ret 0x10`; returns `int` status in EAX). Local frame is `0x48` bytes (plus `/GS` stack cookie at `[esp+0x54]` and 2-state MSVC SEH handler for `new CResGFF` and `new CConversation`). Preserves EBX (`oidObjectToDialog` at L18..L176, then `bPlayHello` at L217..L230), EBP (local zero at L15..L38/L80..L82, `resDialog` at L39..L59, `CResGFF*` at L90..L141), ESI (`this`), and EDI (`pTarget` then `bStarted`).
 * 
 * Struct Layouts, Offsets & Relationships:
 * - `CGameObject_AI`: `CGameObject* m_pObject` (+0x00, accessed via inline `GetObject()`), `CConversation* m_pDialog` (+0x74), `m_oidConversationOwner` (+0x78), state/timer fields (+0x7c, +0x80, +0x84=-1, +0x88, +0x90, +0x94), `m_oidSpeakerOverride` (+0x98).
 * - `CConversation` (0x7c bytes, ctor `0x0044d0c0`, `LoadConversation` `0x0044d300`, `SetSpeakerOverride` `0x0044e2a0`, `CheckStart` `0x0044e830`): `m_oidPlayer` (+0x2c), `m_nPlayerSpeaker` (+0x30), `m_nListenerSpeaker` (+0x3c), `m_oidListener` (+0x40), `m_oidOwner` (+0x44), `m_nField60` (+0x60), `CResRef m_resDialog` (+0x68).
 * - `CResGFF` (0xa0 bytes, ctor `0x006501b0`): `int m_bLoaded` at +0x94, virtual deleting destructor at vtable +0x00.
 * - `CGameObject`: `CObjectId m_idSelf` (+0x08), vtable `AsCCreature()` (+0x18), `IsPlayer()` (+0x28), `GetSpeakerIndex()` (+0xc4), `PlaySoundSet(6)` (`0x00408a40`), `SetConversationOwner` (`0x0044cf40`).
 * - `CAppManager` (+0xa0 `CObjectStorage*`): `GetGameObject` (`0x00461950`), `StartCutscene` (`0x0042a3b0`), `GetPlayerCreature` (`0x00424700`) -> `SetCombatStateFlag` (`0x004be030`), `LookAtObject` (`0x004ec6b0`).
 * - Same-TU callees: `GetConversationResref` (`0x004d9ca0`), `HandleResponse` (`0x004d9fc0`).
 * 
 * Edge Cases & Invariants: Immediately returns 0 if `m_pDialog != NULL` or `pTarget == NULL`. Forces `bPlayHello = 0` for non-player targets. If `sResRef` is still empty after fallback, plays sound set 6 when `bPlayHello != 0` and returns 0. Cleans up `pGff` (and `m_pDialog` on `LoadConversation` failure) before returning 0. Note that `m_oidSpeakerOverride` is reset to `0xffffffff` before `HandleResponse` and re-checked afterward against `g_nInvalidObjectId` for `LookAtObject`.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Three authentic BioWare inline methods produce the exact 277/277 match: (1) `CConversation::SetPlayer(oidObjectToDialog, pTarget->GetSpeakerIndex())` keeps `oidObjectToDialog` live across the virtual `GetSpeakerIndex()` call so MSVC promotes `oidObjectToDialog` to EBX (freeing dead arg1 slot `[esp+0x68]` for `CObjectId(oidObjectToDialog)` and shrinking the frame from `0x4c` to `0x48`), (2) `CConversation::ClearPlayer()` avoids aliasing-induced reloads of `[esi+0x74]` between `+0x2c` and `+0x30`, and (3) `CAppManager::GetObjectStorage()` + `CGameObject_AI::GetObject()` match every scratch-register phase (`eax`/`edx`/`ecx`) and prevent premature tail-merging of `delete pGff; return 0;` at L94.
 */

#include "je_common.h"

extern unsigned long g_nInvalidObjectId;

struct CObjectId {
    unsigned long m_nId;

    CObjectId(unsigned long nId) : m_nId(nId) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CExoResRef {
    char m_resRef[16];

    CExoResRef();
    int operator==(const char* szStr) const;
    CExoResRef operator=(const CExoResRef& other);
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResGFF {
    unsigned char m_pad04[0x90];
    int m_bLoaded; // +0x94
    unsigned char m_pad98[0x08];

    CResGFF(unsigned short nResType, const char* szType, const CExoResRef& resRef);
    virtual ~CResGFF();
};

struct CCreature {
    void PlayAnim(int nAnim, float fSpeed, float fA, float fB, float fC);
    void SetCombatStateFlag(unsigned short nFlagId, int bEnable, int nSourceId, float fUnused);
    void LookAtObject(CObjectId oidTarget);
};

struct CGameObject {
    unsigned char m_pad04[0x04];
    CObjectId m_idSelf; // +0x08

    virtual ~CGameObject();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual CCreature* AsCCreature(); // +0x18 (slot 6)
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual int IsPlayer(); // +0x28 (slot 10)
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot2A();
    virtual void VSlot2B();
    virtual void VSlot2C();
    virtual void VSlot2D();
    virtual void VSlot2E();
    virtual void VSlot2F();
    virtual void VSlot30();
    virtual unsigned char GetSpeakerIndex(); // +0xc4 (slot 49)

    void PlaySoundSet(int nEntry);
    void SetConversationOwner(unsigned long oidOwner);
};

struct CConversation {
    unsigned char m_pad04[0x28];
    unsigned long m_oidPlayer;          // +0x2c
    unsigned char m_nPlayerSpeaker;     // +0x30
    unsigned char m_pad31[0x0b];
    unsigned char m_nListenerSpeaker;   // +0x3c
    unsigned char m_pad3d[0x03];
    unsigned long m_oidListener;        // +0x40
    unsigned long m_oidOwner;           // +0x44
    unsigned char m_pad48[0x18];
    int m_nField60;                     // +0x60
    unsigned char m_pad64[0x04];
    CExoResRef m_resDialog;             // +0x68
    unsigned char m_pad78[0x04];

    CConversation();
    virtual ~CConversation();

    void SetPlayer(unsigned long oid, unsigned char spk) { m_nPlayerSpeaker = spk; m_oidPlayer = oid; }
    void ClearPlayer() { m_oidPlayer = 0xffffffff; m_nPlayerSpeaker = 0; }
    int LoadConversation(CResGFF* pGff, int bLoadReplies);
    void SetSpeakerOverride(unsigned long oidSpeaker);
    int CheckStart(CGameObject* pOwner, int bPlayHello);
};

struct CObjectStorage {
    CGameObject* GetGameObject(const CObjectId& oid);
    void StartCutscene(CObjectId oidSpeaker, int bFlag1, float fFlag2, float f1, float f2, float fFlag3);
    CCreature* GetPlayerCreature();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CObjectStorage* m_pObjectStorage;
    CObjectStorage* GetObjectStorage() { return m_pObjectStorage; }
};

extern CAppManager* g_pAppManager;

struct CGameObject_AI {
    CGameObject* m_pObject;
    CGameObject* GetObject() { return m_pObject; }
    unsigned char m_pad04[0x70];
    CConversation* m_pDialog;             // +0x74
    unsigned long m_oidConversationOwner; // +0x78
    int m_nField7C;                       // +0x7c
    int m_nField80;                       // +0x80
    int m_nField84;                       // +0x84
    int m_nField88;                       // +0x88
    unsigned char m_pad8C[0x04];
    int m_nField90;                       // +0x90
    int m_nField94;                       // +0x94
    unsigned long m_oidSpeakerOverride;   // +0x98

    CExoResRef GetConversationResref();
    int HandleResponse(int nResult);
    int StartConversation(unsigned long oidObjectToDialog, const CExoResRef& resDialog, int bPlayHello, int bUseCamera);
};

int CGameObject_AI::StartConversation(unsigned long oidObjectToDialog, const CExoResRef& resDialog, int bPlayHello, int bUseCamera) {
    CExoResRef sResRef;
    if (m_pDialog != 0) {
        return 0;
    }

    m_nField7C = 0;
    m_nField80 = 0;
    m_nField84 = -1;
    m_nField88 = 0;
    m_nField90 = 0;

    CGameObject* pTarget = g_pAppManager->GetObjectStorage()->GetGameObject(CObjectId(oidObjectToDialog));
    if (pTarget == 0) {
        return 0;
    }

    if (!pTarget->IsPlayer()) {
        bPlayHello = 0;
    }

    if (resDialog == "") {
        g_pExoBase->m_pDebug->Assert(0xc92, ".\\\\cgameobject_ai.cpp", "No dialog resref specified");
        sResRef = GetConversationResref();
    } else {
        sResRef = resDialog;
    }

    if (sResRef == "") {
        if (bPlayHello != 0) {
            GetObject()->PlaySoundSet(6);
        }
        return 0;
    }

    CResGFF* pGff = new CResGFF(0x7ed, "DLG ", sResRef);
    if (pGff->m_bLoaded == 0) {
        delete pGff;
        return 0;
    }

    m_pDialog = new CConversation();
    m_pDialog->m_resDialog = sResRef;
    if (!m_pDialog->LoadConversation(pGff, 1)) {
        if (m_pDialog != 0) {
            delete m_pDialog;
        }
        m_pDialog = 0;
        delete pGff;
        return 0;
    }
    delete pGff;

    if (pTarget->IsPlayer()) {
        m_pDialog->SetPlayer(oidObjectToDialog, pTarget->GetSpeakerIndex());
        g_pAppManager->m_pObjectStorage->StartCutscene(GetObject()->m_idSelf, bUseCamera, 0.0f, -1.0f, -1.0f, 0.0f);
    } else {
        m_pDialog->ClearPlayer();
    }

    m_pDialog->m_oidListener = oidObjectToDialog;
    m_pDialog->m_nListenerSpeaker = pTarget->GetSpeakerIndex();
    m_pDialog->m_nField60 = m_nField94;
    m_nField94 = 1;
    m_pDialog->SetSpeakerOverride(m_oidSpeakerOverride);
    m_oidSpeakerOverride = 0xffffffff;
    pTarget->SetConversationOwner(GetObject()->m_idSelf.m_nId);
    m_oidConversationOwner = GetObject()->m_idSelf.m_nId;

    if (pTarget->IsPlayer()) {
        pTarget->AsCCreature()->PlayAnim(8, 1.0f, 0.0f, 0.0f, 0.0f);
    }

    m_pDialog->m_oidOwner = GetObject()->m_idSelf.m_nId;
    int bStarted = HandleResponse(m_pDialog->CheckStart(GetObject(), bPlayHello));
    if (!bStarted && bPlayHello) {
        GetObject()->PlaySoundSet(6);
    }

    g_pAppManager->m_pObjectStorage->GetPlayerCreature()->SetCombatStateFlag(0x12, 0, -1, 2.0f);
    if (m_oidSpeakerOverride != g_nInvalidObjectId) {
        g_pAppManager->m_pObjectStorage->GetPlayerCreature()->LookAtObject(CObjectId(m_oidSpeakerOverride));
    } else {
        g_pAppManager->m_pObjectStorage->GetPlayerCreature()->LookAtObject(GetObject()->m_idSelf);
    }

    return bStarted;
}

// Function: je_game_00453770
// Address:  0x00453770 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:45:08.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453770
/*
 * Notes:
 * Subsystem: Game Cutscene / Animation Playback (`CAnimPlaybackController::PlayTargetAnimation`).
 * 
 * Role:
 * Looks up an animation target by ID when the active cutscene/app counter is non-zero, stops any currently playing animations on its primary model (`slot 0xff`), queries the clip duration into `pTarget->m_fDuration`, and starts playback of the named animation with looping (`0x02`) or one-shot (`0x43`) flags.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX`, `CAnimPlaybackController*`): calls `FindTarget(nTargetId)` (`0x4527c0`).
 * - `int nTargetId` (`[esp+0x8]`): target lookup ID; stack slot reused as a zeroed `int` out-parameter for `QueryAnimLength`.
 * - `const CExoString* pAnimName` (`[esp+0xc]`): animation clip name converted via `CExoString::CStr()` (`0x653f10`).
 * - `int bLoop` (`[esp+0x10]`): non-zero selects loop flags `0x02`, zero selects flags `0x43`.
 * - Global `g_pClientExoApp` (`0x76c924`): `+0xa0` -> `+0x1ec` holds `unsigned int m_nActiveCount`.
 * - `CAnimTarget`: `+0x04` = `CModelContainer*`, `+0x10` = `float m_fDuration`.
 * - `CModel` vtable: `+0x1b4` (`StopAnimations`), `+0x24` (`QueryAnimLength`), `+0x18` (`PlayAnimation`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bResult = 0` (`esi`) and returns `0` immediately if `g_pClientExoApp->m_pInternal->m_nActiveCount <= 0`.
 * 2. Resolves `pTarget = FindTarget(nTargetId)`; if found, fetches `pModel = pTarget->m_pModelContainer->GetModel(0xff)`.
 * 3. Calls `StopAnimations()`, zeros `nTargetId`, calls `QueryAnimLength(pAnimName->CStr(), &nTargetId, &pTarget->m_fDuration)`, invokes `PlayAnimation(pAnimName->CStr(), 1.0f, bLoop ? 2 : 0x43, 0, -1.0f, 0)`, and sets `bResult = 1`.
 * 4. Returns `bResult`.
 * 
 * Edge Cases & Codegen:
 * - Declaring `bResult = 0` before the `m_nActiveCount <= 0` guard and writing `PlayAnimation` in an `if (bLoop != 0) ... else ...` pair reproduces MSVC 7.1's `cmp [edx+0x1ec], esi; ja` and shared tail-call `je; push 2; jmp; push 0x43`.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr() const;
};

class CModel {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05();
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nFlags, int nArg3, float fBlendTime, int nArg5);
    virtual void Pad07(); virtual void Pad08();
    virtual void QueryAnimLength(const char* szAnim, int* pOutFlag, float* pOutLength);
    virtual void Pad0a(); virtual void Pad0b(); virtual void Pad0c(); virtual void Pad0d();
    virtual void Pad0e(); virtual void Pad0f(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad1a(); virtual void Pad1b(); virtual void Pad1c(); virtual void Pad1d();
    virtual void Pad1e(); virtual void Pad1f(); virtual void Pad20(); virtual void Pad21();
    virtual void Pad22(); virtual void Pad23(); virtual void Pad24(); virtual void Pad25();
    virtual void Pad26(); virtual void Pad27(); virtual void Pad28(); virtual void Pad29();
    virtual void Pad2a(); virtual void Pad2b(); virtual void Pad2c(); virtual void Pad2d();
    virtual void Pad2e(); virtual void Pad2f(); virtual void Pad30(); virtual void Pad31();
    virtual void Pad32(); virtual void Pad33(); virtual void Pad34(); virtual void Pad35();
    virtual void Pad36(); virtual void Pad37(); virtual void Pad38(); virtual void Pad39();
    virtual void Pad3a(); virtual void Pad3b(); virtual void Pad3c(); virtual void Pad3d();
    virtual void Pad3e(); virtual void Pad3f(); virtual void Pad40(); virtual void Pad41();
    virtual void Pad42(); virtual void Pad43(); virtual void Pad44(); virtual void Pad45();
    virtual void Pad46(); virtual void Pad47(); virtual void Pad48(); virtual void Pad49();
    virtual void Pad4a(); virtual void Pad4b(); virtual void Pad4c(); virtual void Pad4d();
    virtual void Pad4e(); virtual void Pad4f(); virtual void Pad50(); virtual void Pad51();
    virtual void Pad52(); virtual void Pad53(); virtual void Pad54(); virtual void Pad55();
    virtual void Pad56(); virtual void Pad57(); virtual void Pad58(); virtual void Pad59();
    virtual void Pad5a(); virtual void Pad5b(); virtual void Pad5c(); virtual void Pad5d();
    virtual void Pad5e(); virtual void Pad5f(); virtual void Pad60(); virtual void Pad61();
    virtual void Pad62(); virtual void Pad63(); virtual void Pad64(); virtual void Pad65();
    virtual void Pad66(); virtual void Pad67(); virtual void Pad68(); virtual void Pad69();
    virtual void Pad6a(); virtual void Pad6b(); virtual void Pad6c();
    virtual void StopAnimations();
};

class CModelContainer {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual CModel* GetModel(int nSlot);
};

struct CAnimTarget {
    unsigned char m_pad00[0x04];
    CModelContainer* m_pModelContainer;
    unsigned char m_pad08[0x08];
    float m_fDuration;
};

struct CClientExoAppInternal {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActiveCount;
};

struct CClientExoApp {
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
};

extern CClientExoApp* g_pClientExoApp;

class CAnimPlaybackController {
public:
    CAnimTarget* FindTarget(int nTargetId);
    int PlayTargetAnimation(int nTargetId, const CExoString* pAnimName, int bLoop);
};

int CAnimPlaybackController::PlayTargetAnimation(int nTargetId, const CExoString* pAnimName, int bLoop) {
    int bResult = 0;
    if (g_pClientExoApp->m_pInternal->m_nActiveCount <= 0) {
        return 0;
    }

    CAnimTarget* pTarget = this->FindTarget(nTargetId);
    if (pTarget != 0) {
        CModel* pModel = pTarget->m_pModelContainer->GetModel(0xff);
        pModel->StopAnimations();
        nTargetId = 0;
        pModel->QueryAnimLength(pAnimName->CStr(), &nTargetId, &pTarget->m_fDuration);
        if (bLoop != 0) {
            pModel->PlayAnimation(pAnimName->CStr(), 1.0f, 2, 0, -1.0f, 0);
        } else {
            pModel->PlayAnimation(pAnimName->CStr(), 1.0f, 0x43, 0, -1.0f, 0);
        }
        bResult = 1;
    }

    return bResult;
}

// Function: je_game_0068be30
// Address:  0x0068be30 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:11:19.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068be30
/*
 * Notes:
 * Initializes a flyer/shooter minigame enemy instance (`CMiniGameEnemy::InitEnemy`, 0x0068be30), binding its sub-configuration pointer from the global minigame manager, delegating base initialization to `InitBase` (0x00686340), resetting combat state fields, picking a randomized initial firing cooldown in `[90.0f, 359.0f]`, and making the enemy model opaque.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CMiniGameEnemy`.
 *   - `+0x10`: `CMiniGameModel* m_pModel` (virtual `SetAlpha(float, int)` at vtable `+0x148`).
 *   - `+0xd4`: `float m_fScale` (reset to `1.0f`).
 *   - `+0xd8`: `int m_nState` (reset to `0`).
 *   - `+0xdc`: `unsigned char m_bFlag` (reset to `0`).
 *   - `+0xe0`: `int m_nPhase` (reset to `0`).
 *   - `+0xe4`: `CMiniGameSubConfig* m_pConfig` (assigned `&g_pMiniGameManager->m_pData->m_SubConfig`, offset `+0x20dc4` -> `+0x2610`).
 *   - `+0x154`: `float m_fCooldown` (`(float)(rand() % 270) + 90.0f`).
 *   - `+0x158`: `int m_nCounter` (reset to `0`).
 * - `a0..a5`: six 32-bit parameters forwarded to `InitBase(a0, a1, a2, a3, a4, a5, 0)`.
 * 
 * Compiler codegen notes:
 * - Writing `if (InitBase(...)) { ... return 1; } return 0;` places the `xor eax, eax` failure return at the function tail (`je L48`). MSVC 7.1 reuses the dead stack slot of parameter `a5` (`[esp+0x28]`) as the integer-to-float `fild` spill for `rand() % 270`, avoiding any local stack frame allocation.
 */

extern "C" int rand();

struct CMiniGameModelBase {
    virtual void Destroy(); virtual void Init(); virtual void Shutdown(); virtual void Reset();
    virtual void Update(); virtual void Render(); virtual void PreRender(); virtual void PostRender();
    virtual void Bind(); virtual void Unbind(); virtual void Lock(); virtual void Unlock();
    virtual void Load(); virtual void Unload(); virtual void Validate(); virtual void Invalidate();
    virtual void Flush(); virtual void Clear(); virtual void Refresh(); virtual void Prepare();
    virtual void Acquire(); virtual void Release(); virtual void Enable(); virtual void Disable();
    virtual void Show(); virtual void Hide(); virtual void Activate(); virtual void Deactivate();
    virtual void Attach(); virtual void Detach(); virtual void GetParent(); virtual void SetParent();
    virtual void GetChildCount(); virtual void GetChild(); virtual void AddChild(); virtual void RemoveChild();
    virtual void GetBounds(); virtual void SetBounds(); virtual void GetWorldBounds(); virtual void GetLocalMatrix();
    virtual void SetLocalMatrix(); virtual void GetWorldMatrix(); virtual void UpdateTransform(); virtual void MarkDirty();
};

struct CMiniGameModel : public CMiniGameModelBase {
    virtual void IsDirty(); virtual void GetFlags(); virtual void SetFlags(); virtual void ClearFlags();
    virtual void TestFlags(); virtual void GetLayer(); virtual void SetLayer(); virtual void GetPriority();
    virtual void SetPriority(); virtual void GetColor(); virtual void SetColor(); virtual void GetScale();
    virtual void SetScale(); virtual void GetPosition(); virtual void SetPosition(); virtual void GetRotation();
    virtual void SetRotation(); virtual void GetVelocity(); virtual void SetVelocity(); virtual void GetHeading();
    virtual void SetHeading(); virtual void GetRadius(); virtual void SetRadius(); virtual void GetHeight();
    virtual void SetHeight(); virtual void GetMass(); virtual void SetMass(); virtual void GetOwner();
    virtual void SetOwner(); virtual void GetTarget(); virtual void SetTarget(); virtual void GetAnimState();
    virtual void SetAnimState(); virtual void GetAnimTime(); virtual void SetAnimTime(); virtual void GetAnimSpeed();
    virtual void SetAnimSpeed(); virtual void GetAlpha();
    virtual void SetAlpha(float fAlpha, int bImmediate);
};

struct CMiniGameSubConfig {
    int m_nDummy;
};

struct CMiniGameData {
    unsigned char m_pad00[0x2610];
    CMiniGameSubConfig m_SubConfig;
};

struct CMiniGameManager {
    unsigned char m_pad00[0x20dc4];
    CMiniGameData* m_pData;
};

extern CMiniGameManager* g_pMiniGameManager;

class CMiniGameEnemy {
public:
    unsigned char m_pad00[0x10];
    CMiniGameModel* m_pModel;
    unsigned char m_pad14[0xc0];
    float m_fScale;
    int m_nState;
    unsigned char m_bFlag;
    unsigned char m_padDD[0x3];
    int m_nPhase;
    CMiniGameSubConfig* m_pConfig;
    unsigned char m_padE8[0x6c];
    float m_fCooldown;
    int m_nCounter;

    int InitBase(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
    int InitEnemy(int a0, int a1, int a2, int a3, int a4, int a5);
};

int CMiniGameEnemy::InitEnemy(int a0, int a1, int a2, int a3, int a4, int a5) {
    m_pConfig = &g_pMiniGameManager->m_pData->m_SubConfig;
    if (InitBase(a0, a1, a2, a3, a4, a5, 0)) {
        m_bFlag = 0;
        m_fScale = 1.0f;
        m_nState = 0;
        m_nPhase = 0;
        m_nCounter = 0;
        m_fCooldown = (float)(rand() % 270) + 90.0f;
        m_pModel->SetAlpha(1.0f, 1);
        return 1;
    }
    return 0;
}

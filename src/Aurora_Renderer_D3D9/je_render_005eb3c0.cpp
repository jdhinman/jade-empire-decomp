// Function: je_render_005eb3c0
// Address:  0x005eb3c0 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:01:41.441Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb3c0
/*
 * Notes:
 * Propagates a floating-point render/alpha/fade parameter (`fState`) across a scene area (`CSceneArea::PropagateState`, 0x005eb3c0) and its associated scene actors according to a bitmask (`nMask`) and global-vs-local traversal flag (`bGlobal`).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CSceneArea` (derives from `CSceneNodeBaseB`, exposing virtual `ApplyAreaState(float)` at vtable `+0xf8`).
 *   - `+0x408`: `CActorList m_aLists[2]` (two 12-byte `{ m_pData, m_nNum, m_nAlloc }` actor lists).
 *   - `+0x4b4`: `float m_fLastState` (records the last propagated float value whenever bit 0 of `nMask` is set).
 * - `fState`: `float` parameter value forwarded to the area and each matching actor.
 * - `nMask`: `unsigned char` bitmask (`bit 1 / 0x2` updates the area itself; `bit 0 / 0x1` updates actors and saves `m_fLastState`).
 * - `bGlobal`: `bool`; when true, scans the global actor array (`g_pGlobalActors` / `g_nGlobalActorCount`) and updates actors whose `m_pArea` (`+0x68`) equals `this` or is null; when false, updates every actor in `m_aLists[0]` and `m_aLists[1]` via virtual `ApplyActorState(float, int)` at vtable `+0x1d8`.
 * 
 * Compiler codegen notes:
 * - Typing `fState` as `float` makes MSVC 7.1 load `ebp` as the raw 32-bit float bit pattern for argument pushes while copying `m_fLastState = fState` via `mov ecx, [esp+0x10]; mov [edi+0x4b4], ecx`, which also aligns both loops and scratch register assignments (`eax`/`ecx`/`edx`) to an exact 63/63 match.
 */

struct CSceneArea;

struct CSceneNodeBaseA {
    virtual void Destroy();
    virtual void Init();
    virtual void Shutdown();
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Bind();
    virtual void Unbind();
    virtual void Lock();
    virtual void Unlock();
    virtual void Load();
    virtual void Unload();
    virtual void Validate();
    virtual void Invalidate();
    virtual void Flush();
    virtual void Clear();
    virtual void Refresh();
    virtual void Prepare();
    virtual void Acquire();
    virtual void Release();
    virtual void Enable();
    virtual void Disable();
    virtual void Show();
    virtual void Hide();
    virtual void Activate();
    virtual void Deactivate();
    virtual void Attach();
    virtual void Detach();
    virtual void GetParent();
    virtual void SetParent();
};

struct CSceneNodeBaseB : public CSceneNodeBaseA {
    virtual void GetChildCount();
    virtual void GetChild();
    virtual void AddChild();
    virtual void RemoveChild();
    virtual void GetBounds();
    virtual void SetBounds();
    virtual void GetWorldBounds();
    virtual void GetLocalMatrix();
    virtual void SetLocalMatrix();
    virtual void GetWorldMatrix();
    virtual void UpdateTransform();
    virtual void MarkDirty();
    virtual void IsDirty();
    virtual void GetFlags();
    virtual void SetFlags();
    virtual void ClearFlags();
    virtual void TestFlags();
    virtual void GetLayer();
    virtual void SetLayer();
    virtual void GetPriority();
    virtual void SetPriority();
    virtual void GetAlpha();
    virtual void SetAlpha();
    virtual void GetColor();
    virtual void SetColor();
    virtual void GetScale();
    virtual void SetScale();
    virtual void GetPosition();
    virtual void SetPosition();
    virtual void GetRotation();
    virtual void ApplyAreaState(float fState);
};

struct CSceneActor : public CSceneNodeBaseB {
    virtual void SetRotation();
    virtual void GetVelocity();
    virtual void SetVelocity();
    virtual void GetHeading();
    virtual void SetHeading();
    virtual void GetRadius();
    virtual void SetRadius();
    virtual void GetHeight();
    virtual void SetHeight();
    virtual void GetMass();
    virtual void SetMass();
    virtual void GetFriction();
    virtual void SetFriction();
    virtual void GetRestitution();
    virtual void SetRestitution();
    virtual void GetGravity();
    virtual void SetGravity();
    virtual void GetOwner();
    virtual void SetOwner();
    virtual void GetTarget();
    virtual void SetTarget();
    virtual void GetAnimState();
    virtual void SetAnimState();
    virtual void GetAnimTime();
    virtual void SetAnimTime();
    virtual void GetAnimSpeed();
    virtual void SetAnimSpeed();
    virtual void GetSkeleton();
    virtual void SetSkeleton();
    virtual void GetMesh();
    virtual void SetMesh();
    virtual void GetMaterial();
    virtual void SetMaterial();
    virtual void GetShader();
    virtual void SetShader();
    virtual void GetTexture();
    virtual void SetTexture();
    virtual void GetLightMask();
    virtual void SetLightMask();
    virtual void GetShadowMode();
    virtual void SetShadowMode();
    virtual void GetFogMode();
    virtual void SetFogMode();
    virtual void GetClipMode();
    virtual void SetClipMode();
    virtual void GetBlendMode();
    virtual void SetBlendMode();
    virtual void GetCullMode();
    virtual void SetCullMode();
    virtual void GetSortKey();
    virtual void SetSortKey();
    virtual void GetLodBias();
    virtual void SetLodBias();
    virtual void GetVisibility();
    virtual void SetVisibility();
    virtual void ApplyActorState(float fState, int bForce);

    unsigned char m_pad04[0x64];
    CSceneArea* m_pArea;
};

struct CActorList {
    CSceneActor** m_pData;
    int m_nNum;
    int m_nAlloc;
};

extern CSceneActor** g_pGlobalActors;
extern int g_nGlobalActorCount;

struct CSceneArea : public CSceneNodeBaseB {
    unsigned char m_pad04[0x404];
    CActorList m_aLists[2];
    unsigned char m_pad420[0x94];
    float m_fLastState;

    void PropagateState(float fState, unsigned char nMask, bool bGlobal);
};

void CSceneArea::PropagateState(float fState, unsigned char nMask, bool bGlobal) {
    if (nMask & 2) {
        ApplyAreaState(fState);
    }
    if (nMask & 1) {
        m_fLastState = fState;
        if (bGlobal) {
            for (int i = 0; i < g_nGlobalActorCount; ++i) {
                CSceneActor* pActor = g_pGlobalActors[i];
                if (pActor->m_pArea == this || pActor->m_pArea == 0) {
                    pActor->ApplyActorState(fState, 0);
                }
            }
        } else {
            for (int j = 0; j < 2; ++j) {
                for (int i = 0; i < m_aLists[j].m_nNum; ++i) {
                    m_aLists[j].m_pData[i]->ApplyActorState(fState, 0);
                }
            }
        }
    }
}

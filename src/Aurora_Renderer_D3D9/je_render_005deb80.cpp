// Function: je_render_005deb80
// Address:  0x005deb80 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:52:07.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005deb80
/*
 * Notes:
 * CAuroraReflectionEffect::CAuroraReflectionEffect (Aurora_Renderer_D3D9.cpp, VA 0x005deb80, 296 bytes, __thiscall, 4 stack args, ret 0x10) constructs an Aurora scene-graph reflection/transform controller (also used as the 0x2c-byte base class for derived controllers at 0x005ded70, 0x005dedc0, and 0x005dee10, and instantiated by the controller factory at 0x005af430).
 * 
 * Calling Convention & Register Mapping:
 * - ECX (`this`, saved in `esi`) is returned in `eax` after constructing the base `CAuroraEffectBase` subobject and setting up the EH frame (`fs:[0]`, states 0 and 1 guarding base + `CAuroraSmartPtr`).
 * - Stack args: `pCamera` (`[esp+0x14]` on entry, stored at `this+0x10`), `pScene` (`[esp+0x28]`, registered via `RegisterScene` at 0x005ddf20 and assigned to `CAuroraSmartPtr` at `this+0x14` via 0x004227f0), `pTransform` (`[esp+0x2c]`, stored at `this+0x18`), and `nFlags` (`[esp+0x30]`, stored at `this+0x28`).
 * - `ebp` holds `&this->m_pScene` (`this+0x14`), `edi` holds `pCam = m_pCamera`, and `ebx` holds `0` during zero-initialization before caching `pScn = m_pScene` (`[ebp+0x0]`).
 * 
 * Struct Layout & Callee Relationships:
 * - `this+0x00`: vptr; `+0x04..+0x0f`: `CAuroraPtrArray` (`m_pElements`, `m_nCount`, `m_nCapacity`, zeroed); `+0x10`: `m_pCamera`; `+0x14`: `CAuroraSmartPtr<CAuroraScene> m_pScene`; `+0x18`: `m_pTransform`; `+0x1c/+0x20/+0x24`: zeroed fields (`m_nCallbackId` at `+0x24` populated by `RegisterCallback` vtable `+0x6c` with event `0xb`, priority `10.0f`, flag `1`); `+0x28`: `m_nFlags`.
 * - Detaches and rebinds `pCam` via `SetScene` (0x005a09c0) using `pScn->m_pRootNode` (`+0x68`) and `pScn->HasRenderPass()` (0x005aa8f0), applies `m_pTransform->ApplyToCamera` (vtable `+0x0c`) to `pCam->m_pos` (`+0x78`) and `pCam->m_orient` (`+0x84`), clears render flags (vtable `+0x230`), adds `pCam` to `pScn` (0x005b04c0), and synchronizes `pCam->m_fWidth` (`+0x238`) via vtable `+0x148` (`SetWidth`) whenever `pScn->m_fAspectRatio != pCam->m_fWidth / pCam->m_fHeight` (`+0x238` vs `+0x238/+0x23c`).
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * Writing the inequality with `pScn->m_fAspectRatio` on the left-hand side (`pScn->m_fAspectRatio != pCam->m_fWidth / pCam->m_fHeight`) causes MSVC 7.1 `c2.dll` to assign a lower value number to `pScn->m_fAspectRatio` (`[ebx+0x238]`) than `pCam->m_fHeight` (`[edi+0x23c]`) while still emitting `fld [edi+0x238]; fdiv [edi+0x23c]; fld [ebx+0x238]; fucompp` for the branch. That value-number order inverts `SymCmp` canonicalization on the subsequent commutative `OP_FMUL`, emitting `fld DWORD PTR [ebx+0x238]; mov edx, [edi]; fmul DWORD PTR [edi+0x23c]` and achieving a 100% (99/99 instructions, stack_delta=0) match.
 */

class CAuroraSceneNode;

class CAuroraCamera {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0a();
    virtual void VFunc0b();
    virtual void VFunc0c();
    virtual void VFunc0d();
    virtual void VFunc0e();
    virtual void VFunc0f();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1a();
    virtual void VFunc1b();
    virtual void VFunc1c();
    virtual void VFunc1d();
    virtual void VFunc1e();
    virtual void VFunc1f();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2a();
    virtual void VFunc2b();
    virtual void VFunc2c();
    virtual void VFunc2d();
    virtual void VFunc2e();
    virtual void VFunc2f();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc3a();
    virtual void VFunc3b();
    virtual void VFunc3c();
    virtual void VFunc3d();
    virtual void VFunc3e();
    virtual void VFunc3f();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc4a();
    virtual void VFunc4b();
    virtual void VFunc4c();
    virtual void VFunc4d();
    virtual void VFunc4e();
    virtual void VFunc4f();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void SetWidth(float fWidth, int bFlag); // 0x148 = slot 0x52 (82)
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc5a();
    virtual void VFunc5b();
    virtual void VFunc5c();
    virtual void VFunc5d();
    virtual void VFunc5e();
    virtual void VFunc5f();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc6a();
    virtual void VFunc6b();
    virtual void VFunc6c();
    virtual void VFunc6d();
    virtual void VFunc6e();
    virtual void VFunc6f();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc7a();
    virtual void VFunc7b();
    virtual void VFunc7c();
    virtual void VFunc7d();
    virtual void VFunc7e();
    virtual void VFunc7f();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual void VFunc83();
    virtual void VFunc84();
    virtual void VFunc85();
    virtual void VFunc86();
    virtual void VFunc87();
    virtual void VFunc88();
    virtual void VFunc89();
    virtual void VFunc8a();
    virtual void VFunc8b();
    virtual void SetRenderFlags(int a, int b); // 0x230 = slot 0x8c (140)

    void SetScene(CAuroraSceneNode* pRoot, int bFlag, int nMode);

    unsigned char m_pad04[0x74];
    float m_pos[3];      // 0x78
    float m_orient[3];   // 0x84
    unsigned char m_pad90[0x1a8];
    float m_fWidth;      // 0x238
    float m_fHeight;     // 0x23c
};

class CAuroraScene {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0a();
    virtual void VFunc0b();
    virtual void VFunc0c();
    virtual void VFunc0d();
    virtual void VFunc0e();
    virtual void VFunc0f();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1a();
    virtual int RegisterCallback(void* pCallback, int nEvent, void* pUserData, float fPriority, int bFlag); // 0x6c = slot 0x1b (27)

    int HasRenderPass();
    void AddCamera(CAuroraCamera* pCamera);

    unsigned char m_pad04[0x64];
    CAuroraSceneNode* m_pRootNode; // 0x68
    unsigned char m_pad6c[0x1cc];
    float m_fAspectRatio;          // 0x238
};

class CAuroraCameraTransform {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void ApplyToCamera(float* pPos, float* pOrient); // 0x0c = slot 3
};

template <class T>
class CAuroraSmartPtr {
public:
    CAuroraSmartPtr() : m_pObject(0) {}
    ~CAuroraSmartPtr();
    CAuroraSmartPtr& operator=(T* pObj);
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct CAuroraPtrArray {
    CAuroraPtrArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pElements = 0;
    }
    void* m_pElements;
    int m_nCount;
    int m_nCapacity;
};

class CAuroraEffectBase {
public:
    CAuroraEffectBase(CAuroraCamera* pCamera) : m_pCamera(pCamera) {}
    virtual ~CAuroraEffectBase();
    void RegisterScene(CAuroraScene* pScene);

    CAuroraPtrArray m_items;
    CAuroraCamera* m_pCamera;
};

extern void StaticSceneRenderCallback();

class CAuroraReflectionEffect : public CAuroraEffectBase {
public:
    CAuroraReflectionEffect(CAuroraCamera* pCamera, CAuroraScene* pScene, CAuroraCameraTransform* pTransform, int nFlags);

    CAuroraSmartPtr<CAuroraScene> m_pScene; // 0x14
    CAuroraCameraTransform* m_pTransform; // 0x18
    int m_nField1c;                       // 0x1c
    int m_nField20;                       // 0x20
    int m_nCallbackId;                    // 0x24
    int m_nFlags;                         // 0x28
};

CAuroraReflectionEffect::CAuroraReflectionEffect(CAuroraCamera* pCamera, CAuroraScene* pScene, CAuroraCameraTransform* pTransform, int nFlags)
    : CAuroraEffectBase(pCamera)
{
    RegisterScene(pScene);
    m_pScene = pScene;
    m_pTransform = pTransform;
    m_nCallbackId = 0;
    m_nField1c = 0;
    m_nField20 = 0;

    CAuroraCamera* pCam = m_pCamera;
    pCam->SetScene(0, 1, 3);
    CAuroraScene* pScn = m_pScene;
    pCam->SetScene(pScn->m_pRootNode, pScn->HasRenderPass(), 3);
    m_pTransform->ApplyToCamera(pCam->m_pos, pCam->m_orient);
    pCam->SetRenderFlags(0, 0);
    pScn->AddCamera(pCam);

    if (pScn->m_fAspectRatio != pCam->m_fWidth / pCam->m_fHeight) {
        float fAspect = pScn->m_fAspectRatio;
        pCam->SetWidth(fAspect * pCam->m_fHeight, 0);
    }

    m_nCallbackId = m_pScene->RegisterCallback((void*)&StaticSceneRenderCallback, 0xb, this, 10.0f, 1);
    m_nFlags = nFlags;
}

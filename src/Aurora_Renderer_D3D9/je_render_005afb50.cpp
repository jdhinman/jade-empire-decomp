// Function: je_render_005afb50
// Address:  0x005afb50 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:59:19.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005afb50
/*
 * Notes:
 * InstantiateReferenceNodeModel instantiates a referenced Aurora 3D model from a `CReferenceModelNode`, randomizes its initial animation playback speed and phase, applies its scale multiplier, and optionally overrides textures across the model hierarchy.
 * 
 * Parameters and struct layout:
 * - `pNode` (`CModelNode*`, `[esp+0x4]`): base model node checked for reference-node flags `(m_nNodeFlags & 0x11) == 0x11` before downcasting to `CReferenceModelNode*`.
 * - `CReferenceModelNode`: `+0x3C` `char m_szModelName[0x24]`, `+0x60` `char m_szAnimName[0x20]`, `+0x80` `float m_fAnimSpeedVariance`, `+0x84` `float m_fAnimStartPhase`, `+0x88` `float m_fScaleMultiplier`, `+0x8C` `char m_szTextureOverride[0x20]`.
 * - `CModelInstance`: virtual methods at `+0x18` (`PlayAnimation`), `+0x1C` (`GetAnimationLength`), and `+0x148` (`SetScale`); `CModelNode* m_pRootNode` at `+0x6C`, `float m_fScale` at `+0x23C`.
 * 
 * Algorithm and side effects:
 * 1. Downcasts `pNode` via `(m_nNodeFlags & 0x11) == 0x11` and calls `CreateModelFromName(pRefNode->m_szModelName, 0, 0, 0, 0)` (`0x5b61b0`). Returns null if instantiation fails.
 * 2. Computes `fSpeed = (((float)rand() / 32767.0f - 0.5f) * m_fAnimSpeedVariance) * 2.0f + 1.0f` and `fPhase = ((float)rand() / 32768.0f) * m_fAnimStartPhase`.
 * 3. Selects `m_szAnimName` if non-empty, otherwise `"default"`, queries `GetAnimationLength(sAnimName, &fAnimLength, 0)` (initialized to `1.0f`), starts playback via `PlayAnimation(sAnimName, fSpeed, 0, fAnimLength * fPhase, -1.0f, 0)`, and updates scale via `SetScale(m_fScale * m_fScaleMultiplier, 1)`.
 * 4. If `m_szTextureOverride[0] != '\0'`, applies `ApplyTextureOverrideToNode` (`0x5a0c70`) to `m_pRootNode` and traverses children via `m_pRootNode->TraverseChildren(ApplyTextureOverrideToNode, m_szTextureOverride)` (`0x5ac8b0`).
 * 
 * Compiler codegen notes:
 * - The conditional downcast compiles to MSVC 7.1's branchless mask (`and cl, 0x11; sub cl, 0x11; neg cl; sbb ecx, ecx; not ecx; and ecx, eax`), and dividing by `32767.0f` / `32768.0f` emits reciprocal `fmul` constants while `* 2.0f` emits `fadd st(0), st`.
 * - `fAnimLength` is overlaid onto the dead `pNode` argument slot (`[esp+0x18]` / `[esp+0x24]`), keeping the local stack frame at 8 bytes (`fSpeed` and `fPhase`).
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

extern "C" int32_t __cdecl rand();

class CModelNode;
typedef void (__cdecl *NodeVisitCallback)(CModelNode* pNode, void* pUserData);

class CModelNode {
public:
    unsigned char m_nNodeFlags;

    void TraverseChildren(NodeVisitCallback pfnCallback, void* pUserData);
};

class CReferenceModelNode : public CModelNode {
public:
    unsigned char m_pad01[0x3B];
    char m_szModelName[0x24];
    char m_szAnimName[0x20];
    float m_fAnimSpeedVariance;
    float m_fAnimStartPhase;
    float m_fScaleMultiplier;
    char m_szTextureOverride[0x20];
};

class CModelInstance {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void PlayAnimation(const char* sAnimName, float fSpeed, int32_t bLoop, float fStartTime, float fBlendTime, int32_t nFlags);
    virtual void GetAnimationLength(const char* sAnimName, float* pOutLength, int32_t nFlags);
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
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void SetScale(float fScale, int32_t bRecursive);

    unsigned char m_pad04[0x68];
    CModelNode* m_pRootNode;
    unsigned char m_pad70[0x1CC];
    float m_fScale;
};

extern "C" {
    CModelInstance* __cdecl CreateModelFromName(const char* sModelName, int32_t nArg1, int32_t nArg2, int32_t nArg3, int32_t nArg4);
    void __cdecl ApplyTextureOverrideToNode(CModelNode* pNode, void* pTextureName);
}

CModelInstance* __cdecl InstantiateReferenceNodeModel(CModelNode* pNode) {
    CReferenceModelNode* pRefNode = ((pNode->m_nNodeFlags & 0x11) == 0x11) ? (CReferenceModelNode*)pNode : 0;
    CModelInstance* pModel = CreateModelFromName(pRefNode->m_szModelName, 0, 0, 0, 0);
    if (pModel) {
        float fSpeed = (((float)rand() / 32767.0f - 0.5f) * pRefNode->m_fAnimSpeedVariance) * 2.0f + 1.0f;
        float fPhase = ((float)rand() / 32768.0f) * pRefNode->m_fAnimStartPhase;
        const char* sAnimName = pRefNode->m_szAnimName[0] != '\0' ? pRefNode->m_szAnimName : "default";
        float fAnimLength = 1.0f;
        pModel->GetAnimationLength(sAnimName, &fAnimLength, 0);
        pModel->PlayAnimation(sAnimName, fSpeed, 0, fAnimLength * fPhase, -1.0f, 0);
        pModel->SetScale(pModel->m_fScale * pRefNode->m_fScaleMultiplier, 1);
        if (pRefNode->m_szTextureOverride[0] != '\0') {
            ApplyTextureOverrideToNode(pModel->m_pRootNode, pRefNode->m_szTextureOverride);
            pModel->m_pRootNode->TraverseChildren(ApplyTextureOverrideToNode, pRefNode->m_szTextureOverride);
        }
    }
    return pModel;
}

// Function: je_render_00615eb0
// Address:  0x00615eb0 (491 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:12:22.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615eb0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp: sub_00615eb0 (VA 0x00615eb0, 491 bytes) implements RoomSceneManager::ProcessLocalEmitter(PartEmitter* pEmitter, List<Plane>& aPlanes) (called from scene traversal passes je_render_00617070 and je_render_006172a0). Calling convention: MSVC __thiscall (this = RoomSceneManager* in ECX, saved to [esp+0x08]; 2 stack args cleaned via ret 0x8: PartEmitter* at [esp+0x1c] kept in EDI, List<Plane>* frustum planes at [esp+0x20]; returns void; 0x10-byte local frame holding saved this and Vector vCenter). Struct layouts & callers/callees: RoomSceneManager has frame time/scene float at +0x04; PartEmitter inherits Part (+0x04 MdlNodeEmitter*, +0x38 Gob/controller* with vtable +0x240 GetAlpha() and +0x264 IgnoreFrustum()) and ISortedRenderable at +0x44 (multiple-inheritance subobject offset passed to the sorted-renderable queue), plus an array of ChunkyParticle/sub-emitter elements (stride 0x8c, visibility flag byte at +0x68, virtual Update at +0x04, GetBoundingSphere at je_render_00632f20) at +0x23c and count at +0x240. MdlNodeEmitter has MdlNodeDef* at +0x08 (16-bit flags at +0x50: bit 0 disables culling, bit 14 IsAlwaysAnimating), plus methods at je_render_0062fa50 (NeedsHiddenUpdate), je_render_0062fa70 (IsSortedAsParticle), and je_render_0062fa60 (IsSortedAsRenderable). Callees include frustum tests je_render_006147b0 (PartOutside) and je_render_00614750 (sphere frustum cull), PartEmitter update helpers je_render_006351f0 / je_render_0063cc20, and List<T>::Add (je_render_005ab1e0) / List<T>::Allocate (je_render_0059a2d0). Edge cases & invariants: immediately skips emitters whose owner Gob has GetAlpha() == 0.0f; when culled by PartOutside (unless bit 0 or IgnoreFrustum is set), still ticks animation if NeedsHiddenUpdate() or IsAlwaysAnimating() is true before returning; for per-particle sorted emitters, updates animation/transforms/bounds and per-particle bounding spheres, resetting each particle's visible flag (+0x68) and queueing non-culled particles into the sorted renderable list. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: defining List<T>::Add(const T&) with its authentic inline template body (growth `cap ? cap*2 : 8`) causes VC7.1 to inline Add inside the hot particle loop while emitting out-of-line calls to je_render_005ab1e0 in the cold else-if/else branches, AND simultaneously enables VC7.1 to keep pEmitter enregistered in EDI, reuse pEmitter's stack slot ([ESP0+0x04]) for fRadius in the particle branch, pass &pEmitter ([esp+0x20]) directly without spilling EDI in the else branch, and schedule cmp [edi+0x240],ebx after the three zero-stores initializing vCenter.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CFrustum;

struct CAurNodeDef {
    unsigned char m_pad00[0x50];
    unsigned short m_nFlags;
    bool IsAlwaysUpdate() const { return (m_nFlags >> 14) & 1; }
};

struct CAurNode {
    unsigned char m_pad00[0x08];
    CAurNodeDef* m_pDef; // +0x08

    bool NeedsHiddenUpdate();
    bool IsMeshNode();
    bool IsParticleEmitter();
};

struct CAurController {
    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual void VFunc140(); virtual void VFunc141(); virtual void VFunc142(); virtual void VFunc143();
    virtual float GetAlpha();        // +0x240
    virtual void VFunc145(); virtual void VFunc146(); virtual void VFunc147(); virtual void VFunc148();
    virtual void VFunc149(); virtual void VFunc150(); virtual void VFunc151(); virtual void VFunc152();
    virtual bool IgnoreFrustum();    // +0x264
};

struct CAurEmitter {
    virtual void VFunc00();
    virtual void Update(float fFrameTime, float fStep); // +0x04

    unsigned char m_pad04[0x64];
    unsigned char m_bVisible; // +0x68
    unsigned char m_pad69[0x23]; // total size 0x8C

    void GetBoundingSphere(Vector* pCenter, float* pRadius);
};

struct CAurModel {
    unsigned char m_pad00[0x04];
    CAurNode* m_pNode;              // +0x04
    unsigned char m_pad08[0x30];
    CAurController* m_pController;  // +0x38
    unsigned char m_pad3C[0x08];
    int m_nRenderData;              // +0x44
    unsigned char m_pad48[0x1F4];
    CAurEmitter* m_pEmitters;       // +0x23C
    int m_nEmitterCount;            // +0x240

    void UpdateAnimation(float fFrameTime, float fStep);
    void UpdateTransforms();
    void UpdateBounds();
};

template <typename T>
struct CRenderQueue {
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Reserve(int nCap);
    void Add(T const& pItem) {
        if (m_nCount == m_nCapacity) {
            Reserve(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = pItem;
    }
};

extern CRenderQueue<void*> g_aRenderQueueA;
extern CRenderQueue<CAurModel*> g_aRenderQueueB;
extern float g_fAnimStep;

extern "C" {
    int IsModelCulledByFrustum(CAurModel* pModel, CFrustum* pFrustum);
    int IsSphereCulledByFrustum(const Vector* pCenter, float fRadius, CFrustum* pFrustum);
}

class CAurScene {
public:
    unsigned char m_pad00[0x04];
    float m_fFrameTime;

    void CullAndQueueModel(CAurModel* pModel, CFrustum* pFrustum);
};

void CAurScene::CullAndQueueModel(CAurModel* pModel, CFrustum* pFrustum) {
    if (pModel->m_pController && pModel->m_pController->GetAlpha() == 0.0f) {
        return;
    }

    if (!(pModel->m_pNode->m_pDef->m_nFlags & 1) &&
        !(pModel->m_pController && pModel->m_pController->IgnoreFrustum()) &&
        IsModelCulledByFrustum(pModel, pFrustum))
    {
        if (pModel->m_pNode->NeedsHiddenUpdate() || pModel->m_pNode->m_pDef->IsAlwaysUpdate()) {
            pModel->UpdateAnimation(m_fFrameTime, g_fAnimStep);
        }
        return;
    }

    CAurNode* pNode = pModel->m_pNode;
    if (pNode->IsParticleEmitter()) {
        pModel->UpdateAnimation(m_fFrameTime, g_fAnimStep);
        pModel->UpdateTransforms();
        pModel->UpdateBounds();

        Vector vCenter;
        for (int i = 0; i < pModel->m_nEmitterCount; ++i) {
            CAurEmitter* pEmitter = &pModel->m_pEmitters[i];
            pEmitter->m_bVisible = 0;
            pEmitter->Update(m_fFrameTime, g_fAnimStep);
            float fRadius;
            pEmitter->GetBoundingSphere(&vCenter, &fRadius);
            if (!IsSphereCulledByFrustum(&vCenter, fRadius, pFrustum)) {
                g_aRenderQueueA.Add(pEmitter);
            }
        }
    } else if (pNode->IsMeshNode()) {
        void* pRenderObj = &pModel->m_nRenderData;
        g_aRenderQueueA.Add(pRenderObj);
    } else {
        g_aRenderQueueB.Add(pModel);
    }
}

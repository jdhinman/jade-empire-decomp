// Function: je_render_00610bd0
// Address:  0x00610bd0 (1384 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T01:12:31.789Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00610bd0
/*
 * Notes:
 * AuroraRenderer::UpdateFrame (sub_00610bd0, 1384 bytes) is the central per-frame update tick of the Jade Empire Aurora renderer. It prepares tick/anim/override/post flags via PrepareUpdate, installs a SafePtr self-destruction guard, computes scaledDelta = GetTimeScaleB() * GetTimeScaleA() * delta, runs optional OverrideUpdater::UpdateOverride, advances or cleans up PendingTask (removing its target from m_pendingList and calling ReleaseTarget), locks and updates the active RenderTargetHolder buffer when active, updates the scene, ticks UpdateListener instances, invokes UpdateEffects when accumulated time < 24.0s and frame delta > 1e-6s, runs PostUpdateItem callbacks, steps active SimController physics/cloth simulations 10 substeps when g_nSimEnabled is non-zero and time scale >= 0.05, applies EffectItem transforms, snapshots FrameStateHolder::m_nStateValue when not animating, and clears render flag 0x40000000. Modders tuning frame-rate or slow-motion behavior can hook the 24.0s/1e-6s thresholds, the 10-substep SimController loop, or the 0.05 time-scale cutoff.
 */

#include "je_common.h"

struct AuroraRenderer;
struct SafePtr;
struct PendingTarget;

template <typename T>
struct ArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    int32_t IndexOf(T const &val) {
        for (int32_t i = 0; i < num; ++i) {
            if (element[i] == val) {
                return i;
            }
        }
        return -1;
    }

    void DelIndex(int32_t idx) {
        --num;
        for (int32_t i = idx; i < num; ++i) {
            element[i] = element[i + 1];
        }
    }

    void Remove(T const &val) {
        int32_t idx = IndexOf(val);
        DelIndex(idx);
    }
};

struct ExternalList {
    uint8_t pad[0x0c];
    void RemoveItem(void *const &item);
};

struct LockableBuffer {
    uint8_t pad00[0x1c];
    void *m_pHandle;
};

struct RenderTargetHolder {
    uint8_t pad00[0xb4];
    LockableBuffer *m_pBuffer;
    uint8_t padB8[0x14];
    bool m_bActive;
};

struct UpdateListener {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void OnTick(float delta);
};

struct FrameStateHolder {
    uint8_t pad00[0x404];
    uint32_t m_nStateValue;
};

struct PostUpdateItem {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0();
    virtual void OnPostUpdate();
};

struct QuatWXYZ { float w, x, y, z; };

extern int32_t g_nSimEnabled;
extern void *g_pLockedBuffer;

extern "C" void *LockBuffer(void *handle, uint32_t offset, uint32_t size, uint32_t flags);
extern "C" void UpdateBufferData(void *ctx, float delta);
extern "C" void UnlockBuffer(void *handle);

struct SimController {
    uint8_t pad00[0x38];
    AuroraRenderer *m_pRenderer;
    uint8_t pad3c[0x78];
    bool m_bActive;

    void BeginTransform(Vector3 *pos, QuatWXYZ *rot);
    void ApplyTransform(Vector3 *pos, QuatWXYZ *rot);
    void StepA(); void StepB(); void StepC(); void StepD(); void StepE(); void StepF();
};

struct TransformProvider {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08();
    virtual void GetTransform(Vector3 *pos, QuatWXYZ *rot);
};

struct EffectSubNode {
    void ApplyEffect(Vector3 *pos, QuatWXYZ *rot, int32_t flag);
};

struct EffectItem {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74();
    virtual EffectSubNode *GetSubNode();

    uint8_t pad04[0x30];
    TransformProvider *m_pProvider;
    AuroraRenderer *m_pRenderer;
};

struct OverrideUpdater {
    virtual void vfn_00(); virtual void vfn_04();
    virtual void UpdateOverride(float delta);
};

struct PendingTask {
    virtual ~PendingTask();
    virtual bool IsRunning();
    virtual void vfn_08();
    virtual void ContinueTask();

    uint8_t pad04[0x08];
    PendingTarget *m_pTargetObj;
};

struct AuroraRenderer {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54();
    virtual void EndFlag(uint32_t flag);
    virtual void ClearFlag(uint32_t flag);
    virtual bool BeginFlag(uint32_t flag);
    virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4();
    virtual void FlushBatch();
    virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0(); virtual void vfn_e4(); virtual void vfn_e8(); virtual void vfn_ec();
    virtual void vfn_f0(); virtual void vfn_f4(); virtual void vfn_f8(); virtual void vfn_fc();
    virtual void vfn_100(); virtual void vfn_104(); virtual void vfn_108(); virtual void vfn_10c();
    virtual void vfn_110(); virtual void vfn_114(); virtual void vfn_118(); virtual void vfn_11c();
    virtual void vfn_120(); virtual void vfn_124(); virtual void vfn_128(); virtual void vfn_12c();
    virtual void vfn_130(); virtual void vfn_134(); virtual void vfn_138(); virtual void vfn_13c();
    virtual void vfn_140(); virtual void vfn_144(); virtual void vfn_148(); virtual void vfn_14c();
    virtual void vfn_150(); virtual void vfn_154(); virtual void vfn_158(); virtual void vfn_15c();
    virtual void vfn_160(); virtual void vfn_164(); virtual void vfn_168(); virtual void vfn_16c();
    virtual void vfn_170(); virtual void vfn_174(); virtual void vfn_178(); virtual void vfn_17c();
    virtual void vfn_180(); virtual void vfn_184(); virtual void vfn_188(); virtual void vfn_18c();
    virtual void vfn_190(); virtual void vfn_194(); virtual void vfn_198(); virtual void vfn_19c();
    virtual void vfn_1a0(); virtual void vfn_1a4(); virtual void vfn_1a8(); virtual void vfn_1ac();
    virtual void vfn_1b0(); virtual void vfn_1b4(); virtual void vfn_1b8(); virtual void vfn_1bc();
    virtual void vfn_1c0(); virtual void vfn_1c4(); virtual void vfn_1c8(); virtual void vfn_1cc();
    virtual void vfn_1d0();
    virtual float GetTimeScaleA();
    virtual void vfn_1d8();
    virtual float GetTimeScaleB();

    ArrayList<SafePtr *> m_safePtrs;
    uint8_t pad10[0x34];
    RenderTargetHolder *m_pRenderTarget;
    uint8_t pad48[0x14];
    UpdateListener **m_pListeners;
    int32_t m_nListenerCount;
    uint8_t pad64[0x04];
    FrameStateHolder *m_pFrameState;
    void *m_pBufferCtx;
    uint8_t pad70[0x08];
    Vector3 m_vCameraPos;
    QuatWXYZ m_qCameraRot;
    uint8_t pad94[0xb0];
    float m_fFrameDelta;
    uint8_t pad148[0x28];
    PostUpdateItem **m_pPostItems;
    int32_t m_nPostItemCount;
    uint8_t pad178[0x04];
    SimController **m_pSimControllers;
    int32_t m_nSimControllerCount;
    uint8_t pad184[0x04];
    EffectItem **m_pEffects;
    int32_t m_nEffectCount;
    uint8_t pad190[0x68];
    float m_fAccumTime;
    uint8_t pad1fc[0x10];
    OverrideUpdater *m_pOverride;
    uint32_t m_nSavedStateValue;
    uint8_t pad214[0x54];
    ExternalList m_pendingList;
    PendingTask *m_pPendingTask;

    bool PrepareUpdate(float delta, bool *outDoTick, bool *outDoAnim, bool *outOverride, bool *outPost);
    void ReleaseTarget(PendingTarget *obj, int32_t flag);
    void UpdateScene(float scaledDelta, bool doTick, bool doAnim);
    void UpdateEffects();

    void sub_00610bd0(float delta);
};

struct SafePtr {
    AuroraRenderer *m_ptr;
    SafePtr(AuroraRenderer *p);
    ~SafePtr() {
        if (m_ptr != 0) {
            m_ptr->m_safePtrs.Remove(this);
            m_ptr = 0;
        }
    }
};


extern void ExternalPrepHelper(float f);
bool AuroraRenderer::PrepareUpdate(float delta, bool *outDoTick, bool *outDoAnim, bool *outOverride, bool *outPost) {
    ExternalPrepHelper(delta);
    ExternalPrepHelper(delta + 1.0f);
    ExternalPrepHelper(delta + 2.0f);
    ExternalPrepHelper(delta + 3.0f);
    ExternalPrepHelper(delta + 4.0f);
    ExternalPrepHelper(delta + 5.0f);
    *outDoTick = (m_nListenerCount > 0);
    *outDoAnim = (m_nPostItemCount > 0);
    *outOverride = (m_pOverride != 0);
    *outPost = (m_nEffectCount > 0);
    return m_fAccumTime > 0.0f;
}

void AuroraRenderer::sub_00610bd0(float delta) {
    bool doTick; bool doAnim; bool doOverride; bool doPost;

    if (!PrepareUpdate(delta, &doTick, &doAnim, &doOverride, &doPost)) {
        return;
    }

    SafePtr guard(this);

    float scaledDelta = GetTimeScaleB() * GetTimeScaleA() * delta;

    if (doOverride) {
        if (m_pOverride == 0) {
            return;
        }
        m_pOverride->UpdateOverride(delta);
        if (guard.m_ptr == 0) {
            return;
        }
    }
    
    if (doTick) {
        if (m_pPendingTask != 0) {
            if (m_pPendingTask->IsRunning()) {
                m_pPendingTask->ContinueTask();
            } else {
                PendingTarget *target = m_pPendingTask->m_pTargetObj;
                void *pItem = target;
                if (target != 0) {
                    m_pendingList.RemoveItem(pItem);
                    m_pPendingTask->m_pTargetObj = 0;
                    ReleaseTarget(target, 0);
                    if (guard.m_ptr == 0) {
                        return;
                    }
                }
                delete m_pPendingTask;
                m_pPendingTask = 0;
            }
        }

        if (m_pRenderTarget != 0 && m_pRenderTarget->m_bActive) {
            LockableBuffer *pBuf = m_pRenderTarget->m_pBuffer;
            g_pLockedBuffer = LockBuffer(pBuf->m_pHandle, 0, 0, 0x2000);
            UpdateBufferData(m_pBufferCtx, scaledDelta);
            UnlockBuffer(m_pRenderTarget->m_pBuffer->m_pHandle);
            g_pLockedBuffer = 0;
        }
    }

    if (doTick || doAnim) {
        UpdateScene(scaledDelta, doTick, doAnim);
        if (guard.m_ptr == 0) {
            return;
        }
    }

    if (doTick) {
        for (int32_t i = 0; i < m_nListenerCount; ++i) {
            m_pListeners[i]->OnTick(scaledDelta);
        }
        if (m_fAccumTime < 24.0f && m_fFrameDelta > 1e-6f) {
            UpdateEffects();
        }
    }

    if (doPost) {
        for (int32_t i = 0; i < m_nPostItemCount; ++i) {
            m_pPostItems[i]->OnPostUpdate();
        }
    }

    if (doTick) {
        if (BeginFlag(0x40000)) {
            FlushBatch();
            for (int32_t i = 0; i < m_nSimControllerCount; ++i) {
                if (m_pSimControllers[i]->m_bActive) {
                    Vector3 pos;
                    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
                    QuatWXYZ rot;
                    rot.z = 0.0f; rot.y = 0.0f; rot.x = 0.0f; rot.w = 1.0f;
                    m_pSimControllers[i]->BeginTransform(&pos, &rot);
                    m_pSimControllers[i]->ApplyTransform(&pos, &rot);
                    for (int32_t step = 0; step < 10; ++step) {
                        SimController *ctrl = m_pSimControllers[i];
                        if (g_nSimEnabled != 0) {
                            if (ctrl->m_pRenderer->GetTimeScaleB() >= 0.05f) {
                                ctrl->StepA(); ctrl->StepB();
                            }
                            ctrl->StepC(); ctrl->StepD(); ctrl->StepE(); ctrl->StepF();
                        }
                    }
                }
            }
            EndFlag(0x40000);
        }

        if (m_fAccumTime < 24.0f && m_fFrameDelta > 1e-6f) {
            Vector3 pos;
            pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
            QuatWXYZ rot;
            rot.z = 0.0f; rot.y = 0.0f; rot.x = 0.0f; rot.w = 1.0f;
            for (int32_t i = 0; i < m_nEffectCount; ++i) {
                EffectItem *eff = m_pEffects[i];
                if (eff->m_pProvider != 0) {
                    eff->m_pProvider->GetTransform(&pos, &rot);
                } else {
                    pos = m_vCameraPos;
                    rot = m_qCameraRot;
                }
                if (g_nSimEnabled != 0) {
                    EffectSubNode *sub = eff->GetSubNode();
                    if (!(eff->m_pRenderer->GetTimeScaleB() < 0.05f)) {
                        sub->ApplyEffect(&pos, &rot, 0);
                    }
                }
            }
        }
    }

    if (!doAnim && doTick && m_pFrameState != 0) {
        m_nSavedStateValue = m_pFrameState->m_nStateValue;
    }

    if (doTick) {
        ClearFlag(0x40000000);
    }
}

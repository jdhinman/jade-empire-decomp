// Function: je_render_006172a0
// Address:  0x006172a0 (434 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:23:08.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006172a0
/*
 * Notes:
 * Role/Subsystem:
 * Core Aurora D3D9 scene traversal and draw-queue submission pass (`CAurSceneRenderer::RenderScenePass` in `Aurora_Renderer_D3D9.cpp`). Prepares and culls nodes across two primary render buckets on `m_pScene`, flushes queued device state, and submits visible effect nodes and overlay nodes for the current render pass.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CAurSceneRenderer*` in `ecx` (preserved in `edi`).
 * - `nPassFlags` (`int`, `[esp+0x4]`): pass bitmask forwarded to node/effect/overlay queueing helpers (`ret 0x4`).
 * - `+0x04` (`m_pScene`, `CAurSceneData*`): holds two 12-byte `CAurArray<CAurRenderNode*>` buckets at `+0x408` and `+0x414`.
 * - `+0x08` (`m_bFrustumCullEnabled`, `int`): when non-zero, applies frustum visibility checks.
 * - `+0x34/+0x38` (`m_aEffects`): array of `CAurEffectNode*` (each with optional `m_pOwnerNode` at `+0x38`).
 * - `+0x40/+0x44` (`m_aOverlays`): array of `CAurOverlayNode*`.
 * - `g_pRenderDevice` (`0x79e0e0`): sub-device at `+0x04` (vtable `+0x244` `FlushQueuedDraws`), render state block at `+0x7c`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if `m_pScene == NULL`.
 * 2. Pre-pass over buckets `0..1`: invokes `PrepareRender()` (vtable `+0x250`) and `UpdateBounds()` (vtable `+0x24c`) on every node.
 * 3. Main pass over buckets `0..1`: invokes `BeginDevicePass(g_pRenderDevice)` (`+0x268`) and `UpdateMatrices()` (`+0x26c`). For nodes with non-null `m_pMeshProps` (`+0x44`), queues via `QueueRenderNode` (`0x6163e0`) whenever culling is disabled, `IsAlwaysVisible()` (`+0x264`) returns true, `m_pMeshProps->m_bIgnoreCull` (bit 6 of `+0x50`) is set, or `IsNodeInFrustum` (`0x614310`) succeeds.
 * 4. Calls `g_pRenderDevice->m_subDevice.FlushQueuedDraws()` (`+0x244`).
 * 5. Iterates `m_aEffects`, calling `QueueEffectNode` (`0x615eb0`) when culling is disabled, `IsEffectInFrustum` (`0x615d30`) succeeds, or `m_pOwnerNode->IsAlwaysVisible()` holds.
 * 6. Iterates `m_aOverlays`, calling `QueueOverlayNode` (`0x6160a0`) for every entry.
 * 
 * Modding & Codegen Notes:
 * Central hook point for scene-wide frustum culling overrides (`m_bFrustumCullEnabled`) or custom render passes. MSVC 7.1 promotes the bucket byte stride (`0xc`) into `ebx` and spills `nBucket` to a single 4-byte stack slot while deferring `push ebp` until the second nested loop.
 */

struct CAurMeshProps {
    unsigned char m_pad00[0x50];
    unsigned short m_bBit0 : 1;
    unsigned short m_bBit1 : 1;
    unsigned short m_bBit2 : 1;
    unsigned short m_bBit3 : 1;
    unsigned short m_bBit4 : 1;
    unsigned short m_bBit5 : 1;
    unsigned short m_bIgnoreCull : 1;
};

class CAurRenderSubDevice {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14C();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15C();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16C();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17C();
    virtual void Slot180();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Slot18C();
    virtual void Slot190();
    virtual void Slot194();
    virtual void Slot198();
    virtual void Slot19C();
    virtual void Slot1A0();
    virtual void Slot1A4();
    virtual void Slot1A8();
    virtual void Slot1AC();
    virtual void Slot1B0();
    virtual void Slot1B4();
    virtual void Slot1B8();
    virtual void Slot1BC();
    virtual void Slot1C0();
    virtual void Slot1C4();
    virtual void Slot1C8();
    virtual void Slot1CC();
    virtual void Slot1D0();
    virtual void Slot1D4();
    virtual void Slot1D8();
    virtual void Slot1DC();
    virtual void Slot1E0();
    virtual void Slot1E4();
    virtual void Slot1E8();
    virtual void Slot1EC();
    virtual void Slot1F0();
    virtual void Slot1F4();
    virtual void Slot1F8();
    virtual void Slot1FC();
    virtual void Slot200();
    virtual void Slot204();
    virtual void Slot208();
    virtual void Slot20C();
    virtual void Slot210();
    virtual void Slot214();
    virtual void Slot218();
    virtual void Slot21C();
    virtual void Slot220();
    virtual void Slot224();
    virtual void Slot228();
    virtual void Slot22C();
    virtual void Slot230();
    virtual void Slot234();
    virtual void Slot238();
    virtual void Slot23C();
    virtual void Slot240();
    virtual void FlushQueuedDraws();
};

struct CAurRenderState {
    int m_nState;
};

class CAurRenderDevice {
public:
    int m_nHeader;
    CAurRenderSubDevice m_subDevice;
    unsigned char m_pad08[0x74];
    CAurRenderState m_renderState;
};

extern CAurRenderDevice* g_pRenderDevice;

class CAurRenderNode {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14C();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15C();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16C();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17C();
    virtual void Slot180();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Slot18C();
    virtual void Slot190();
    virtual void Slot194();
    virtual void Slot198();
    virtual void Slot19C();
    virtual void Slot1A0();
    virtual void Slot1A4();
    virtual void Slot1A8();
    virtual void Slot1AC();
    virtual void Slot1B0();
    virtual void Slot1B4();
    virtual void Slot1B8();
    virtual void Slot1BC();
    virtual void Slot1C0();
    virtual void Slot1C4();
    virtual void Slot1C8();
    virtual void Slot1CC();
    virtual void Slot1D0();
    virtual void Slot1D4();
    virtual void Slot1D8();
    virtual void Slot1DC();
    virtual void Slot1E0();
    virtual void Slot1E4();
    virtual void Slot1E8();
    virtual void Slot1EC();
    virtual void Slot1F0();
    virtual void Slot1F4();
    virtual void Slot1F8();
    virtual void Slot1FC();
    virtual void Slot200();
    virtual void Slot204();
    virtual void Slot208();
    virtual void Slot20C();
    virtual void Slot210();
    virtual void Slot214();
    virtual void Slot218();
    virtual void Slot21C();
    virtual void Slot220();
    virtual void Slot224();
    virtual void Slot228();
    virtual void Slot22C();
    virtual void Slot230();
    virtual void Slot234();
    virtual void Slot238();
    virtual void Slot23C();
    virtual void Slot240();
    virtual void Slot244();
    virtual void Slot248();
    virtual void UpdateBounds();
    virtual void PrepareRender();
    virtual void Slot254();
    virtual void Slot258();
    virtual void Slot25C();
    virtual void Slot260();
    virtual bool IsAlwaysVisible();
    virtual void BeginDevicePass(CAurRenderDevice* pDevice);
    virtual void UpdateMatrices();

    unsigned char m_pad04[0x40];
    CAurMeshProps* m_pMeshProps;
};

template <class T>
struct CAurArray {
    T* m_pData;
    int m_nCount;
    int m_nAllocated;
    int GetCount() const { return m_nCount; }
    T& operator[](int nIdx) { return m_pData[nIdx]; }
};

class CAurSceneData {
public:
    unsigned char m_pad00[0x408];
    CAurArray<CAurRenderNode*> m_aRenderBuckets[2];
};

class CAurEffectNode {
public:
    unsigned char m_pad00[0x38];
    CAurRenderNode* m_pOwnerNode;
};

class CAurOverlayNode;

class CAurSceneRenderer {
public:
    unsigned char m_pad00[0x4];
    CAurSceneData* m_pScene;
    int m_bFrustumCullEnabled;
    unsigned char m_pad0C[0x28];
    CAurArray<CAurEffectNode*> m_aEffects;
    CAurArray<CAurOverlayNode*> m_aOverlays;

    bool IsNodeInFrustum(CAurRenderNode* pNode);
    void QueueRenderNode(CAurRenderNode* pNode, int nBucket, int nPassFlags, CAurRenderState* pState);
    bool IsEffectInFrustum(CAurEffectNode* pEffect);
    void QueueEffectNode(CAurEffectNode* pEffect, int nPassFlags);
    void QueueOverlayNode(CAurOverlayNode* pOverlay, int nPassFlags);

    void RenderScenePass(int nPassFlags);
};

void CAurSceneRenderer::RenderScenePass(int nPassFlags) {
    if (m_pScene == 0) {
        return;
    }
    for (int nBucket = 0; nBucket < 2; ++nBucket) {
        for (int i = 0; i < m_pScene->m_aRenderBuckets[nBucket].GetCount(); ++i) {
            m_pScene->m_aRenderBuckets[nBucket][i]->PrepareRender();
            m_pScene->m_aRenderBuckets[nBucket][i]->UpdateBounds();
        }
    }
    for (int nBucket = 0; nBucket < 2; ++nBucket) {
        for (int i = 0; i < m_pScene->m_aRenderBuckets[nBucket].m_nCount; ++i) {
            CAurRenderNode* pNode = m_pScene->m_aRenderBuckets[nBucket].m_pData[i];
            pNode->BeginDevicePass(g_pRenderDevice);
            pNode->UpdateMatrices();
            if (pNode->m_pMeshProps != 0) {
                if (!m_bFrustumCullEnabled
                    || pNode->IsAlwaysVisible()
                    || (bool)pNode->m_pMeshProps->m_bIgnoreCull
                    || IsNodeInFrustum(pNode)) {
                    QueueRenderNode(pNode, nBucket, nPassFlags, &g_pRenderDevice->m_renderState);
                }
            }
        }
    }
    g_pRenderDevice->m_subDevice.FlushQueuedDraws();
    for (int i = 0; i < m_aEffects.m_nCount; ++i) {
        CAurEffectNode* pEffect = m_aEffects.m_pData[i];
        if (!m_bFrustumCullEnabled
            || IsEffectInFrustum(pEffect)
            || (pEffect->m_pOwnerNode != 0 && pEffect->m_pOwnerNode->IsAlwaysVisible())) {
            QueueEffectNode(pEffect, nPassFlags);
        }
    }
    for (int i = 0; i < m_aOverlays.m_nCount; ++i) {
        QueueOverlayNode(m_aOverlays.m_pData[i], nPassFlags);
    }
}

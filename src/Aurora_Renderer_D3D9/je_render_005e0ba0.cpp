// Function: je_render_005e0ba0
// Address:  0x005e0ba0 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:50:52.926Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0ba0
/*
 * Notes:
 * Renderer camera constructor (`CAuroraCamera::CAuroraCamera`, `__thiscall`, `ret 0x4`) initializing a multiple-inheritance scene-graph camera with default projection parameters and a 6-plane frustum array.
 * 
 * Class Hierarchy & Layout:
 * - `IAuroraCamera` (`+0x000`, 4-byte vtable): primary camera interface constructed first under MSVC 7.1 `/EHsc` state `0`.
 * - `CAuroraSceneNode` (`+0x004`, `0x29c` bytes): scene node base inheriting from `CSceneNodeBaseA` (`+0x004`) and `CSceneNodeBaseB` (`+0x014`), constructed with `pOwner` before `CAuroraCamera` installs all three vtable pointers (`+0x000`, `+0x004`, `+0x014`).
 * - Projection fields (`+0x2a0..+0x2c0`): `m_fFov = 45.0f` (`+0x2a0`), `m_nProjMode = 0` (`+0x2a4`), `m_fAspectRatio = 1.0f` (`+0x2a8`), `m_fNearClip = 0.1f` (`+0x2ac`), `m_fFarClip = 100.0f` (`+0x2b0`), and four zeroed view offsets (`+0x2b4..+0x2c0`).
 * - `m_aPlanes` (`+0x2c8`, 12-byte `CFrustumPlaneArray`): zero-initializes `m_nCount`, `m_nArraySize`, `m_pElements` in body order, calls `Allocate(0)` under EH state `1`, then resizes to `6` planes (`Allocate(6); m_nCount = 6;`) under EH state `2`.
 * - `m_frustum` (`+0x2d4..+0x303`): 12 zeroed dwords, followed by `m_bDirty = 0` (`+0x304`) and `m_nStateFlags = 0` (`+0x308`).
 */

#include "je_common.h"

struct IAuroraCamera {
    virtual ~IAuroraCamera();
};

struct CSceneNodeBaseA {
    virtual void NodeBaseAVFunc();
    uint8_t m_pad04[0x0c];
};

struct CSceneNodeBaseB {
    virtual void NodeBaseBVFunc();
};

struct CAuroraSceneNode : public CSceneNodeBaseA, public CSceneNodeBaseB {
    uint8_t m_pad14[0x288];

    CAuroraSceneNode(void* pOwner);
    ~CAuroraSceneNode();
};

struct CFrustumPlaneArray {
    void* m_pElements;
    int32_t m_nCount;
    int32_t m_nArraySize;

    CFrustumPlaneArray() {
        m_nCount = 0;
        m_nArraySize = 0;
        m_pElements = 0;
        Allocate(0);
    }
    ~CFrustumPlaneArray();

    void Allocate(int32_t nSize);
    void SetSize(int32_t nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }
};

struct CCameraFrustumState {
    uint32_t m_aData[12];

    CCameraFrustumState() {
        m_aData[0] = 0;
        m_aData[1] = 0;
        m_aData[2] = 0;
        m_aData[3] = 0;
        m_aData[4] = 0;
        m_aData[5] = 0;
        m_aData[6] = 0;
        m_aData[7] = 0;
        m_aData[8] = 0;
        m_aData[9] = 0;
        m_aData[10] = 0;
        m_aData[11] = 0;
    }
};

struct CAuroraCamera : public IAuroraCamera, public CAuroraSceneNode {
    float m_fFov;
    uint32_t m_nProjMode;
    float m_fAspectRatio;
    float m_fNearClip;
    float m_fFarClip;
    float m_fViewOffsetX;
    float m_fViewOffsetY;
    float m_fViewOffsetZ;
    float m_fViewOffsetW;
    uint32_t m_nReserved2C4;
    CFrustumPlaneArray m_aPlanes;
    CCameraFrustumState m_frustum;
    uint8_t m_bDirty;
    uint8_t m_pad305[3];
    uint32_t m_nStateFlags;

    CAuroraCamera(void* pOwner);
    virtual ~CAuroraCamera();
    virtual void NodeBaseAVFunc();
    virtual void NodeBaseBVFunc();
};

CAuroraCamera::CAuroraCamera(void* pOwner)
    : IAuroraCamera(), CAuroraSceneNode(pOwner), m_aPlanes(), m_frustum() {
    m_fFov = 45.0f;
    m_fNearClip = 0.1f;
    m_fFarClip = 100.0f;
    m_fAspectRatio = 1.0f;
    m_nProjMode = 0;
    m_fViewOffsetW = 0.0f;
    m_fViewOffsetZ = 0.0f;
    m_fViewOffsetY = 0.0f;
    m_fViewOffsetX = 0.0f;
    m_aPlanes.SetSize(6);
    m_nStateFlags = 0;
    m_bDirty = 0;
}

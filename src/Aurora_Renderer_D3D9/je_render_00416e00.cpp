// Function: je_render_00416e00
// Address:  0x00416e00 (513 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:08.720Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00416e00
/*
 * Notes:
 * Purpose: Updates a camera controller targeting a game object specified by 32-bit objectId (passed by value on stack, forwarded by const reference to ObjectManager::FindObject at global AppManager+0xa0). If the object exists and has both a visual component (vtable+0xcc) and model node 0xff (vtable+0x0c), it computes the normalized direction from the target focus point (je_game_00412f00) to the camera reference position (+0x74), sets targetPos (+0x20) to the focus point and eyePos (+0x2c) to 2 units along the normalized direction from the focus point, and sets viewState->dirtyFlag (+0x08->+0x7c) to 1. It then re-checks the visual/node pointers, queries the model hook position via vtable+0xe4, and smoothly tracks the vertical delta dz = hookPos.z - object->GetPosition().z in heightOffset (+0x68): snapping upward immediately when dz > heightOffset, or stepping downward when dz falls below heightOffset minus a threshold. Finally it calls UpdateCameraTransform (je_crt_00414440), adds heightOffset to the camera Z components at +0x4c and +0x58, and returns the transform block pointer at this+0x38.
 * 
 * ABI & Codegen Rationale: __thiscall member function (ecx=this, ret 0x4) with 0x3c-byte local frame holding five 12-byte CamVec3 stack slots (dir at SP0+0x08, refPos/dir*2 at SP0+0x14, focus1/sum/hookPos at SP0+0x20, focus2 at SP0+0x2c, focus3 at SP0+0x38) and no SEH frame. Inline AppManager/ObjectManager getters cause MSVC .NET 2003 to load the global into eax ahead of sub esp,0x3c; keeping targetPos and eyePos assignments in one full-expression prevents stack slot coalescing of the second GetObjectFocus sret buffer with the first/sum slot while preserving direct [eax] reads; distinct float constants in the else-if branch prevent CSE and allow tail-merging of fstp [edi+0x68]; and writing viewZ = viewZ + heightOffset matches the x87 fld/fadd operand order.
 * 
 * Edge Cases: Returns &this->pad38 unchanged if FindObject, GetVisual, or GetNode(0xff) returns null. If the second visual/node check fails, heightOffset adjustment is skipped while UpdateCameraTransform and the Z-offset additions still run. NaN dz comparisons safely bypass both heightOffset updates due to x87 parity/ZF flag tests (test ah,0x41 / test ah,0x5).
 */

#include "je_common.h"

struct CamVec3 {
    float x, y, z;

    CamVec3() {}
    CamVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CamVec3 operator-(const CamVec3& rhs) const {
        return CamVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    CamVec3 operator*(float s) const {
        return CamVec3(x * s, y * s, z * s);
    }
    CamVec3 operator+(const CamVec3& rhs) const {
        return CamVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    void Normalize();
};

struct ModelNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56();
    virtual int GetHookPosition(const char* hookName, CamVec3* outPos, int flag);
};

struct VisualComponent {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual ModelNode* GetNode(int nodeIndex);
};

struct GameObject {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual VisualComponent* GetVisual();

    const CamVec3& GetPosition();
};

struct ObjectManager {
    GameObject* FindObject(const uint32_t& objectId);
};

struct AppManager {
    uint8_t pad00[0xa0];
    ObjectManager* objectManager;

    ObjectManager* GetObjectManager() { return objectManager; }
};

extern AppManager* g_pAppManager;
inline AppManager* GetAppManager() { return g_pAppManager; }

struct RenderViewState {
    uint8_t pad00[0x7c];
    int32_t dirtyFlag;
};

struct CameraController {
    uint8_t pad00[0x08];
    RenderViewState* viewState;
    uint8_t pad0c[0x14];
    CamVec3 targetPos;
    CamVec3 eyePos;
    uint8_t pad38[0x14];
    float viewZ1;
    uint8_t pad50[0x08];
    float viewZ2;
    uint8_t pad5c[0x0c];
    float heightOffset;
    uint8_t pad6c[0x08];
    CamVec3 refPos;

    CamVec3 GetRefPos() const { return refPos; }
    CamVec3 GetObjectFocus(GameObject* object, int flag);
    void UpdateCameraTransform();
    void* sub_00416e00(uint32_t objectId);
};

void* CameraController::sub_00416e00(uint32_t objectId) {
    GameObject* object = GetAppManager()->GetObjectManager()->FindObject(objectId);
    if (object && object->GetVisual() && object->GetVisual()->GetNode(0xff)) {
        CamVec3 dir = GetRefPos() - GetObjectFocus(object, 1);
        dir.Normalize();

        (targetPos = GetObjectFocus(object, 1), eyePos = (dir * 2.0f) + GetObjectFocus(object, 1));
        viewState->dirtyFlag = 1;

        if (object->GetVisual() && object->GetVisual()->GetNode(0xff)) {
            CamVec3 hookPos(0.0f, 0.0f, 0.0f);
            object->GetVisual()->GetNode(0xff)->GetHookPosition("camerahook", &hookPos, 0);
            float dz = hookPos.z - object->GetPosition().z;
            if (dz > heightOffset) {
                heightOffset = dz;
            } else if (dz < heightOffset - 0.2f) {
                heightOffset = heightOffset - 0.05f;
            }
        }

        UpdateCameraTransform();
        viewZ1 = viewZ1 + heightOffset;
        viewZ2 = viewZ2 + heightOffset;
    }
    return pad38;
}

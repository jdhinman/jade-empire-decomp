// Function: je_render_00417260
// Address:  0x00417260 (447 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:48:18.414Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417260
/*
 * Notes:
 * CCameraController::CCameraController (447 B, __thiscall) constructs a derived third-person camera controller inheriting from CCameraBase, initializing default camera parameters, allocating its sub-controller, and positioning the camera.
 * 
 * Parameters: pOwner (void*, passed to CCameraBase and CCameraSubController), nParam1 (uint32_t), and nParam2 (uint32_t, forwarded to SetPosition).
 * 
 * Behavior & Offsets:
 * - Constructs CCameraBase(pOwner) (0x412450), sets derived vtable (0x6e3230), initializes two CObjectId handles (+0x38, +0x3c) from g_nInvalidObjectId (0x6e832c), and zero-initializes three 3D vectors (+0x6c, +0x88, +0xe8).
 * - Sets default camera tuning: distance 3.0f (+0x48, +0x54), min 1.5f (+0x50), pitch speed 0.25f (+0x58), max distance 5.0f (+0x5c), yaw 90.0f (+0x60), FOV 45.0f (+0xb4), follow speed 0.35f (+0x80), auto-follow 1 (+0x78), transition ID -1 (+0x68).
 * - Allocates 0x88-byte CCameraSubController(pOwner) (0x412b60) stored at +0xc4 and links its parent pointer (+0x8) back to this.
 * - Calls SetPosition(nParam1, nParam2, 1) (0x4162f0) and UpdateCamera(1) (0x4140e0), then copies m_vCurrentTarget (+0x98..+0xa0) to m_vPrevTarget (+0xa8..+0xb0), copies m_fYaw (+0x60) to m_fPrevYaw (+0xa4), zeroes offset/shake/collision/zoom fields, and sets m_fMaxShake 2.0f (+0xd8), m_fMaxFov 55.0f (+0xfc), and m_bEnabled 1 (+0x108).
 * 
 * Codegen: Declaring CCameraSubController's constructor throw() omits an inner SEH state around operator new, while individual component copies for m_vPrevTarget match the direct [esi+offset] loads instead of struct-copy lea.
 */

extern uint32_t g_nInvalidObjectId;

struct CObjectId {
    uint32_t m_id;
    CObjectId() : m_id(g_nInvalidObjectId) {}
};

struct CCameraVector {
    float x;
    float y;
    float z;
    CCameraVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CRawVector {
    float x;
    float y;
    float z;
};

class CCameraController;

class CCameraSubController {
public:
    unsigned char m_pad000[0x8];
    CCameraController* m_pParent;
    unsigned char m_pad00c[0x7c];

    CCameraSubController(void* pOwner) throw();
};

class CCameraBase {
public:
    unsigned char m_pad004[0x34];

    CCameraBase(void* pOwner);
    virtual ~CCameraBase();
};

class CCameraController : public CCameraBase {
public:
    CObjectId m_targetId;             // +0x38
    CObjectId m_secondaryTargetId;    // +0x3c
    float m_fYawOffset;               // +0x40
    float m_fPitchOffset;             // +0x44
    float m_fDistance;                // +0x48
    unsigned char m_pad04c[0x4];
    float m_fMinDistance;             // +0x50
    float m_fTargetDistance;          // +0x54
    float m_fPitchSpeed;              // +0x58
    float m_fMaxDistance;             // +0x5c
    float m_fYaw;                     // +0x60
    int32_t m_nCameraMode;            // +0x64
    int32_t m_nTransitionId;          // +0x68
    CCameraVector m_vLookAt;          // +0x6c
    int32_t m_bAutoFollow;            // +0x78
    int32_t m_bLocked;                // +0x7c
    float m_fFollowSpeed;             // +0x80
    float m_fBlendTime;               // +0x84
    CCameraVector m_vVelocity;        // +0x88
    int32_t m_bInvertY;               // +0x94
    CRawVector m_vCurrentTarget;      // +0x98
    float m_fPrevYaw;                 // +0xa4
    CRawVector m_vPrevTarget;         // +0xa8
    float m_fFov;                     // +0xb4
    unsigned char m_pad0b8[0x8];
    void* m_pFocusTarget;             // +0xc0
    CCameraSubController* m_pSubController; // +0xc4
    CRawVector m_vOffset;             // +0xc8
    float m_fShakeTime;               // +0xd4
    float m_fMaxShake;                // +0xd8
    unsigned char m_pad0dc[0x4];
    float m_fShakeX;                  // +0xe0
    float m_fShakeY;                  // +0xe4
    CCameraVector m_vCollisionPoint;  // +0xe8
    float m_fCollisionDist;           // +0xf4
    float m_fCollisionBlend;          // +0xf8
    float m_fMaxFov;                  // +0xfc
    float m_fZoomSpeed;               // +0x100
    float m_fZoomTarget;              // +0x104
    int32_t m_bEnabled;               // +0x108
    int32_t m_bCollisionActive;       // +0x10c

    CCameraController(void* pOwner, uint32_t nParam1, uint32_t nParam2);
    virtual ~CCameraController();

    void SetPosition(uint32_t nParam1, uint32_t nParam2, int32_t bImmediate);
    void UpdateCamera(int32_t bForce);
};

CCameraController::CCameraController(void* pOwner, uint32_t nParam1, uint32_t nParam2)
    : CCameraBase(pOwner) {
    m_fDistance = 3.0f;
    m_fMinDistance = 1.5f;
    m_fTargetDistance = 3.0f;
    m_fPitchSpeed = 0.25f;
    m_fMaxDistance = 5.0f;
    m_fYaw = 90.0f;
    m_fFov = 45.0f;
    m_bAutoFollow = 1;
    m_fFollowSpeed = 0.35f;
    m_bLocked = 0;
    m_nCameraMode = 0;
    m_nTransitionId = -1;
    m_fBlendTime = 0.0f;
    m_bInvertY = 0;

    m_pSubController = new CCameraSubController(pOwner);
    m_pSubController->m_pParent = this;

    SetPosition(nParam1, nParam2, 1);
    UpdateCamera(1);

    m_vPrevTarget.x = m_vCurrentTarget.x;
    m_vPrevTarget.y = m_vCurrentTarget.y;
    m_vPrevTarget.z = m_vCurrentTarget.z;
    m_fPrevYaw = m_fYaw;
    m_vOffset.x = 0.0f;
    m_vOffset.y = 0.0f;
    m_vOffset.z = 0.0f;
    m_fYawOffset = 0.0f;
    m_fPitchOffset = 0.0f;
    m_fShakeX = 0.0f;
    m_fShakeY = 0.0f;
    m_pFocusTarget = 0;
    m_fShakeTime = 0.0f;
    m_fCollisionDist = 0.0f;
    m_fCollisionBlend = 0.0f;
    m_fZoomSpeed = 0.0f;
    m_fZoomTarget = 0.0f;
    m_bCollisionActive = 0;
    m_fMaxShake = 2.0f;
    m_fMaxFov = 55.0f;
    m_bEnabled = 1;
}

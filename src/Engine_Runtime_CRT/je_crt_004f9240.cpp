// Function: je_crt_004f9240
// Address:  0x004f9240 (904 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:46:34.906Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9240
/*
 * Notes:
 * CProjectileLinearScaled::UpdateMotion(float fDeltaTime) (VA 0x004f9240, 904 bytes) advances a speed-scaled linear projectile (such as a Focus-mode or owner-speed-modified combat projectile) along its direction vector, sweeps a temporary capsule collider across the frame interval to prevent tunneling, tests entity and static area collision, and expires the projectile upon world impact or exceeding maximum range.
 * 
 * Parameters & Key Offsets:
 * - this (CProjectileLinearScaled*): m_vPosition (+0x08, CVector3), m_fMaxRange (+0x18, float), m_pOwner (+0x1c, CProjectileOwner* with m_nAreaId at +0x374 and m_fSpeedMultiplier at +0x3a4), m_bExpired (+0x20, int), m_pCollision (+0x28, CCollisionContainer*), m_vDirection (+0x2c, CVector3), m_fDistanceTraveled (+0x38, float), m_nHitObjectId (+0x3c, uint32).
 * - fDeltaTime: frame delta time in seconds.
 * 
 * Algorithm & Side Effects:
 * 1. Reads pOwner->m_fSpeedMultiplier (+0x3a4) and multiplies it with ComputeStepDistance(fDeltaTime) once to produce fStep. Saves vOldPos, computes vNewPos = m_vPosition + m_vDirection * fStep, calls virtual SetPosition(vNewPos) (+0x08), and increments m_fDistanceTraveled by fStep.
 * 2. If m_pCollision and its shape list head (m_pShapeNode at +0x14) are non-null, swaps m_pCollision with a temporary CCollisionContainer (0x2c bytes) containing a CCollisionShape (0x78 bytes) built from a CProjectileCapsuleDef ("Projectile", 0x60 bytes) spanning vOldPos..vNewPos with both radii copied from the original shape's volume radius via GetVolume()->GetRadius(), initializes bounds (+0xbc), adds the shape, and sets m_bEnabled (+0x10) = 1.
 * 3. Calls virtual CheckCollision(&nHitObjId, &bHitObject) (+0x14). If hit, records m_nHitObjectId and sets return value 1; otherwise resolves the owner's area object through g_pClientApp->m_pModule->GetObjectById(&m_pOwner->m_nAreaId), validates model group (+0xcc), part 0xff (+0x0c), and collision mesh (+0x180, explicitly null-checked unlike CProjectileLinear), and executes RayCast (+0x34) with a CCollisionQuery (0xac bytes, m_nFlags = 1, m_bFlagA0 = 1, m_bFlagA1 = 1), expiring the projectile on world hit.
 * 4. Sets m_bExpired = 1 if m_fDistanceTraveled >= m_fMaxRange, restores the original m_pCollision container if swapped (deleting temporary container and capsule definition), and returns 1 on entity hit or 0 otherwise.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /EHsc, no /GS cookie) emits a 0xec-byte local frame with 4 SEH unwind states (0..3). Caching CProjectileOwner* pOwner in a local before reading m_fSpeedMultiplier keeps eax reused for the nested dereference and allocates fDeltaTime to ecx, matching all 257 instructions exactly.
 */

struct CVector3
{
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator*(float fScalar) const
    {
        return CVector3(x * fScalar, y * fScalar, z * fScalar);
    }

    CVector3 operator+(const CVector3& rhs) const
    {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct CProjectileCapsuleDef
{
    int m_pad00[15];
    CVector3 m_vStart;  // +0x3c
    float m_fRadius1;   // +0x48
    float m_fRadius2;   // +0x4c
    int m_pad50;
    CVector3 m_vEnd;    // +0x54 (total 0x60 bytes)

    CProjectileCapsuleDef(const char* pName);
    ~CProjectileCapsuleDef();
};

struct CCollisionVolume
{
    float GetRadius();
};

struct CCollisionShape
{
    int m_pad00[29]; // 0x78 bytes total

    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual CCollisionVolume* GetVolume(); // +0x7c
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void InitBounds(); // +0xbc

    CCollisionShape(CProjectileCapsuleDef* pDef);
};

struct CShapeNode
{
    CCollisionShape* m_pShape;
};

struct CCollisionContainer
{
    int m_pad04[3];
    unsigned char m_bEnabled; // +0x10
    unsigned char m_pad11[3];
    CShapeNode* m_pShapeNode; // +0x14
    int m_pad18[5];           // total 0x2c bytes

    virtual ~CCollisionContainer();
    CCollisionContainer();
    void AddShape(CCollisionShape* pShape);
};

struct CCollisionQuery
{
    int m_nFlags;              // +0x00
    int m_pad04[39];           // +0x04..+0xa0
    unsigned char m_bFlagA0;   // +0xa0
    unsigned char m_bFlagA1;   // +0xa1
    unsigned char m_bPadA2;
    unsigned char m_bPadA3;
    int m_padA4[2];            // total 0xac bytes

    CCollisionQuery(int a, int b);
    ~CCollisionQuery();
};

struct CCollisionMesh
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual int RayCast(CVector3 vStart, CVector3 vEnd, CVector3* pHitPoint, CCollisionQuery* pQuery); // +0x34
};

struct CModelPart
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void VStub47();
    virtual void VStub48();
    virtual void VStub49();
    virtual void VStub50();
    virtual void VStub51();
    virtual void VStub52();
    virtual void VStub53();
    virtual void VStub54();
    virtual void VStub55();
    virtual void VStub56();
    virtual void VStub57();
    virtual void VStub58();
    virtual void VStub59();
    virtual void VStub60();
    virtual void VStub61();
    virtual void VStub62();
    virtual void VStub63();
    virtual void VStub64();
    virtual void VStub65();
    virtual void VStub66();
    virtual void VStub67();
    virtual void VStub68();
    virtual void VStub69();
    virtual void VStub70();
    virtual void VStub71();
    virtual void VStub72();
    virtual void VStub73();
    virtual void VStub74();
    virtual void VStub75();
    virtual void VStub76();
    virtual void VStub77();
    virtual void VStub78();
    virtual void VStub79();
    virtual void VStub80();
    virtual void VStub81();
    virtual void VStub82();
    virtual void VStub83();
    virtual void VStub84();
    virtual void VStub85();
    virtual void VStub86();
    virtual void VStub87();
    virtual void VStub88();
    virtual void VStub89();
    virtual void VStub90();
    virtual void VStub91();
    virtual void VStub92();
    virtual void VStub93();
    virtual void VStub94();
    virtual void VStub95();
    virtual CCollisionMesh* GetCollisionMesh(); // +0x180
};

struct CModelGroup
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual CModelPart* GetPart(int nPartId); // +0x0c
};

struct CGameObject
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void VStub35();
    virtual void VStub36();
    virtual void VStub37();
    virtual void VStub38();
    virtual void VStub39();
    virtual void VStub40();
    virtual void VStub41();
    virtual void VStub42();
    virtual void VStub43();
    virtual void VStub44();
    virtual void VStub45();
    virtual void VStub46();
    virtual void VStub47();
    virtual void VStub48();
    virtual void VStub49();
    virtual void VStub50();
    virtual CModelGroup* GetModelGroup(); // +0xcc
};

struct CGameModule
{
    CGameObject* GetObjectById(unsigned int* pId);
};

struct CClientApp
{
    int m_pad00[40];
    CGameModule* m_pModule; // +0xa0
};

extern CClientApp* g_pClientApp;

struct CProjectileOwner
{
    int m_pad00[221];        // 0x374 / 4 = 221
    unsigned int m_nAreaId;  // +0x374
    int m_pad378[11];        // 0x2c / 4 = 11 -> +0x3a4
    float m_fSpeedMultiplier;// +0x3a4
};

class CProjectileLinearScaled
{
public:
    virtual void VStub00();
    virtual void VStub01();
    virtual void SetPosition(const CVector3& vPos); // +0x08
    virtual void VStub03();
    virtual void VStub04();
    virtual void CheckCollision(unsigned int* pOutObjId, int* pOutHit); // +0x14

    int m_pad04;
    CVector3 m_vPosition;             // +0x08
    int m_pad14;
    float m_fMaxRange;                // +0x18
    CProjectileOwner* m_pOwner;       // +0x1c
    int m_bExpired;                   // +0x20
    int m_pad24;
    CCollisionContainer* m_pCollision;// +0x28
    CVector3 m_vDirection;            // +0x2c
    float m_fDistanceTraveled;        // +0x38
    unsigned int m_nHitObjectId;      // +0x3c

    float ComputeStepDistance(float fDeltaTime);
    int UpdateMotion(float fDeltaTime);
};

int CProjectileLinearScaled::UpdateMotion(float fDeltaTime)
{
    CProjectileOwner* pOwner = m_pOwner;
    float fSpeedMult = pOwner->m_fSpeedMultiplier;
    float fStep = ComputeStepDistance(fDeltaTime) * fSpeedMult;
    CVector3 vOldPos = m_vPosition;
    CVector3 vNewPos = m_vPosition + m_vDirection * fStep;
    SetPosition(vNewPos);

    float fOldDist = m_fDistanceTraveled;
    m_fDistanceTraveled = fOldDist + fStep;

    CCollisionContainer* pOrigColl = m_pCollision;
    CProjectileCapsuleDef* pTempCapsuleDef = 0;

    if (pOrigColl != 0 && pOrigColl->m_pShapeNode != 0)
    {
        m_pCollision = new CCollisionContainer();
        pTempCapsuleDef = new CProjectileCapsuleDef("Projectile");
        CCollisionShape** ppShape1 = &pOrigColl->m_pShapeNode->m_pShape;
        pTempCapsuleDef->m_fRadius1 = (*ppShape1)->GetVolume()->GetRadius();
        CCollisionShape** ppShape2 = &pOrigColl->m_pShapeNode->m_pShape;
        pTempCapsuleDef->m_fRadius2 = (*ppShape2)->GetVolume()->GetRadius();
        pTempCapsuleDef->m_vStart = vOldPos;
        pTempCapsuleDef->m_vEnd = vNewPos;
        CCollisionShape* pShape = new CCollisionShape(pTempCapsuleDef);
        pShape->InitBounds();
        m_pCollision->AddShape(pShape);
        m_pCollision->m_bEnabled = 1;
    }

    unsigned int nHitObjId;
    int bHitObject = 0;
    CheckCollision(&nHitObjId, &bHitObject);

    int bResult = 0;
    if (bHitObject != 0)
    {
        m_nHitObjectId = nHitObjId;
        bResult = 1;
    }
    else
    {
        CGameObject* pArea = g_pClientApp->m_pModule->GetObjectById(&m_pOwner->m_nAreaId);
        if (pArea != 0 && pArea->GetModelGroup() != 0 && pArea->GetModelGroup()->GetPart(0xff) != 0)
        {
            CCollisionMesh* pMesh = pArea->GetModelGroup()->GetPart(0xff)->GetCollisionMesh();
            if (pMesh != 0)
            {
                CCollisionQuery query(0, 0);
                query.m_nFlags = 1;
                query.m_bFlagA0 = 1;
                query.m_bFlagA1 = 1;
                CVector3 vHitPoint(0.0f, 0.0f, 0.0f);
                if (pMesh->RayCast(vOldPos, vNewPos, &vHitPoint, &query))
                {
                    m_bExpired = 1;
                }
            }
        }
    }

    if (m_fDistanceTraveled >= m_fMaxRange)
    {
        m_bExpired = 1;
    }

    if (pOrigColl != m_pCollision)
    {
        delete m_pCollision;
        m_pCollision = pOrigColl;
        delete pTempCapsuleDef;
    }

    return bResult;
}

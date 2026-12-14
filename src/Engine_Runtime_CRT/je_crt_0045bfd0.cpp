// Function: je_crt_0045bfd0
// Address:  0x0045bfd0 (445 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:49:05.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bfd0
/*
 * Notes:
 * Subsystem & Role:
 * Aurora creature movement/physics proxy constructor (`CCreaturePhysicsProxy::CCreaturePhysicsProxy`). Inherits from `CPhysicsProxyBase` (`0x45BE90`), snapshots a `CCreatureObject`'s spatial, orientation, movement-stat, collision, faction, and run-state fields into the proxy object for collision/steering integration, and marks `m_bValid` according to whether the creature and its area are valid.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CCreaturePhysicsProxy` (derived from `CPhysicsProxyBase`, vtable `0x6E7EF0`):
 *   - `+0x04`: `m_bValid`, `+0x08`: `m_nMovementMode`, `+0x0C`: `m_pPathData`, `+0x18`: `m_bRunning`, `+0x1C`: `m_oidCreature`, `+0x20`: `m_fMaxTurnRate`, `+0x28`: `m_nMovementFlags`, `+0x2C`: `m_fSpeed`, `+0x30`: `m_fRadius`, `+0x34`: `m_fStepHeight` (0.5f), `+0x38`: `m_nFactionId`.
 *   - `+0x3C`: `m_vPos`, `+0x48`: `m_vTargetPos`, `+0x54`: `m_vDeltaPos`, `+0x6C`: `m_vOrientation`, `+0x78`: `m_vTargetOrientation`.
 *   - `+0x90`: `m_pCreature`, `+0x94..+0x9C`: `m_vVelocity` (`Vector3`).
 * - `pCreature` (`[esp+0x1C]`, preserved in `edi`): `CCreatureObject*`:
 *   - `+0x08`: `m_oidObjectId`, `+0x44`: `m_vPosition`, `+0x50`: `m_vOrientation`, `+0x358`: `m_pArea`, `+0x400`: `m_aPathData`, `+0x4B8`: `m_vPrevPosition`, `+0x524`: `m_pStats` (`+0x30` movement flags, `+0x50` base speed), `+0x570`: `m_nFactionId`, `+0x588`: `m_bIsRunning`.
 *   - Virtual slots: `+0x28` (`IsPlayerControlled`), `+0xDC` (`GetCollisionRadius`).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs `CPhysicsProxyBase(0)`, installs derived vtable, default-constructs `m_vVelocity` to `(0,0,0)`, and saves `m_pCreature = pCreature`.
 * 2. If `pCreature == NULL` or `!pCreature->m_pArea->IsAreaValid()`, sets `nValid = 0`.
 * 3. Otherwise copies position/orientation vectors, computes `m_vDeltaPos = m_vPosition - m_vPrevPosition`, reads movement stats/radius/turn-rate/object-ID/path-data/faction, and doubles `m_fSpeed` (`fadd st(0), st`) when running and player-controlled, setting `nValid = 1`.
 * 4. Resets `m_vVelocity = Vector3(0,0,0)` and stores `m_bValid = nValid`, returning `this`.
 * 
 * Compiler Codegen Details:
 * - Using an `if / else if / else` chain directly in the constructor places `xor eax, eax; jmp` immediately after `cmp edi, ebx; jne`, while assigning `m_bValid = nValid` after `m_vVelocity = Vector3(0,0,0)` keeps `eax` live for `nValid` and allocates `ecx/edx/ecx` for the vector copy.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vector3 operator-(const Vector3& rhs) const {
        return Vector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

struct CCreatureArea {
    int IsAreaValid();
};

struct CCreatureStats {
    unsigned char m_pad00[0x30];
    int m_nMovementFlags;
    unsigned char m_pad34[0x1C];
    int m_nBaseSpeed;
};

class CCreatureObject {
public:
    unsigned char m_pad04[0x04];
    CObjectId m_oidObjectId;
    unsigned char m_pad0C[0x38];
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    unsigned char m_pad5C[0x2FC];
    CCreatureArea* m_pArea;
    unsigned char m_pad35C[0xA4];
    unsigned char m_aPathData[0xB8];
    Vector3 m_vPrevPosition;
    unsigned char m_pad4C4[0x60];
    CCreatureStats* m_pStats;
    unsigned char m_pad528[0x48];
    int m_nFactionId;
    unsigned char m_pad574[0x14];
    int m_bIsRunning;

    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09();
    virtual int IsPlayerControlled();
    virtual void VSlot11(); virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14();
    virtual void VSlot15(); virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18();
    virtual void VSlot19(); virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22();
    virtual void VSlot23(); virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26();
    virtual void VSlot27(); virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30();
    virtual void VSlot31(); virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34();
    virtual void VSlot35(); virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38();
    virtual void VSlot39(); virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42();
    virtual void VSlot43(); virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46();
    virtual void VSlot47(); virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50();
    virtual void VSlot51(); virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54();
    virtual float GetCollisionRadius();

    int GetMovementMode();
    float GetMaxTurnRate(int bFlag);
};

class CPhysicsProxyBase {
public:
    int m_bValid;
    int m_nMovementMode;
    void* m_pPathData;
    unsigned char m_pad10[0x08];
    int m_bRunning;
    unsigned int m_oidCreature;
    float m_fMaxTurnRate;
    unsigned char m_pad24[0x04];
    int m_nMovementFlags;
    float m_fSpeed;
    float m_fRadius;
    float m_fStepHeight;
    int m_nFactionId;
    Vector3 m_vPos;
    Vector3 m_vTargetPos;
    Vector3 m_vDeltaPos;
    unsigned char m_pad60[0x0C];
    Vector3 m_vOrientation;
    Vector3 m_vTargetOrientation;
    unsigned char m_pad84[0x0C];

    CPhysicsProxyBase(int nFlags);
    virtual void UpdateProxy();
};

class CCreaturePhysicsProxy : public CPhysicsProxyBase {
public:
    CCreatureObject* m_pCreature;
    Vector3 m_vVelocity;

    CCreaturePhysicsProxy(CCreatureObject* pCreature);
    virtual void UpdateProxy();
};

CCreaturePhysicsProxy::CCreaturePhysicsProxy(CCreatureObject* pCreature)
    : CPhysicsProxyBase(0) {
    m_pCreature = pCreature;
    int nValid;
    if (pCreature == 0) {
        nValid = 0;
    } else if (!pCreature->m_pArea->IsAreaValid()) {
        nValid = 0;
    } else {
        m_vPos = pCreature->m_vPosition;
        m_vTargetPos = pCreature->m_vPosition;
        m_vDeltaPos = pCreature->m_vPosition - pCreature->m_vPrevPosition;
        m_nMovementFlags = pCreature->m_pStats->m_nMovementFlags;
        m_vOrientation = pCreature->m_vOrientation;
        m_vTargetOrientation = pCreature->m_vOrientation;
        m_fSpeed = (float)pCreature->m_pStats->m_nBaseSpeed;
        m_fRadius = pCreature->GetCollisionRadius();
        m_fStepHeight = 0.5f;
        m_nMovementMode = pCreature->GetMovementMode();
        CObjectId oidTmp;
        oidTmp = pCreature->m_oidObjectId;
        m_oidCreature = oidTmp.m_nId;
        m_pPathData = pCreature->m_aPathData;
        m_nFactionId = pCreature->m_nFactionId;
        m_fMaxTurnRate = pCreature->GetMaxTurnRate(1);
        if (pCreature->m_bIsRunning != 0) {
            m_bRunning = 1;
            if (pCreature->IsPlayerControlled() != 0) {
                m_fSpeed = m_fSpeed + m_fSpeed;
            }
        } else {
            m_bRunning = 0;
        }
        nValid = 1;
    }
    m_vVelocity = Vector3(0.0f, 0.0f, 0.0f);
    m_bValid = nValid;
}

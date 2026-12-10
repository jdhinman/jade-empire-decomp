// Function: je_game_0041bc80
// Address:  0x0041bc80 (884 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:54:39.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041bc80
/*
 * Notes:
 * CCombatAI::CCombatAI(CAIHost* pHost, CObjectId oidOwner) constructs the per-creature combat AI controller (884 bytes, 2 SEH unwind states).
 * 
 * Object Layout & Subsystem:
 * - Inherits from CAIBase (0x38 bytes with vtable at +0x00, initialized via CAIBase(pHost) under SEH state 0).
 * - Embeds an entity pointer m_pEntity (+0x38), multiple CObjectId target/owner handles (+0x3C, +0x40, +0x44, +0x1C4..+0x1D0, +0x214) default-initialized from the read-only invalid-ID constant, identity CQuat orientations (+0x48, +0x58, +0x244; z=y=x=0, w=1.0f), zero-initialized Vector3 tracking fields (+0x6C..+0x243), a float combat radius m_fRadius (+0x1A4), three -1.0f cooldown/timer floats (+0x158, +0x174, +0x18C), an owner object pointer m_pOwnerObj (+0x1F8), a heap-allocated CSubAI helper m_pSubAI (+0x1FC, 0x28 bytes), three 0x63 sentinel bytes m_aSlot200[3] (+0x200..+0x202), and a trailing CSteeringHelper member (+0x254).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CAIBase(pHost), initializes all member object IDs, quaternions, and vectors in declaration order, and constructs m_steering (+0x254).
 * 2. Queries m_pEntity from pHost->GetEntity() (vtable +0x04) and caches its radius via m_pEntity->GetRadius() (vtable +0x58).
 * 3. Resets target IDs (+0x3C..+0x44) to g_InvalidObjectId, clears timestamp fields (+0xCC/+0xD0 and +0x1F0/+0x1F4), resolves m_pOwnerObj via g_pClientApp->GetObjectArray()->GetObjectById(oidOwner), sets sentinel field +0x1EC to 0x3B75, and allocates m_pSubAI = new CSubAI(this) under SEH state 1.
 * 4. Initializes negative-one timer floats, 0x63 slot sentinels, state flags, and snapshots initial entity transform via by-value GetPosition() (vtable +0x28) and GetOrientation() (vtable +0x2C).
 * 
 * Compiler Codegen Details:
 * - Inline CClientApp::GetObjectArray() shifts MSVC 7.1's scratch register round-robin phase so eax/ecx/edx align across g_InvalidObjectId stores and allow hoisting mov ecx, [esi+0x38] before m_nField160 = 1.
 * - By-value Vector3 (12B) and CQuat (16B) return temporaries share the 16-byte stack slot [esp+0x10] inside sub esp, 0x14.
 */

extern const unsigned int g_nInvalidOidConst;

struct CObjectId {
    unsigned int m_id;

    CObjectId() { m_id = g_nInvalidOidConst; }
};

extern CObjectId g_InvalidObjectId;

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct CQuat {
    float w;
    float x;
    float y;
    float z;

    CQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

class CEntity {
public:
    virtual void VFunc00(); virtual void VFunc04(); virtual void VFunc08(); virtual void VFunc0C();
    virtual void VFunc10(); virtual void VFunc14(); virtual void VFunc18(); virtual void VFunc1C();
    virtual void VFunc20(); virtual void VFunc24();
    virtual Vector3 GetPosition();     // +0x28
    virtual CQuat GetOrientation();    // +0x2C
    virtual void VFunc30(); virtual void VFunc34(); virtual void VFunc38(); virtual void VFunc3C();
    virtual void VFunc40(); virtual void VFunc44(); virtual void VFunc48(); virtual void VFunc4C();
    virtual void VFunc50(); virtual void VFunc54();
    virtual float GetRadius();         // +0x58
};

class CAIHost {
public:
    virtual void VFunc00();
    virtual CEntity* GetEntity();      // +0x04
};

class CObjectArray {
public:
    void* GetObjectById(const CObjectId& oid);
};

class CClientApp {
public:
    int m_pad00[40];
    CObjectArray* m_pObjectArray; // +0xA0
    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CClientApp* g_pClientApp;

class CCombatAI;

class CSubAI {
public:
    int m_pad00[10]; // 0x28 bytes
    CSubAI(CCombatAI* pParent);
};

class CSteeringHelper {
public:
    int m_nField00;
    CSteeringHelper();
};

class CAIBase {
public:
    int m_pad04[13]; // +0x04..+0x37 (total 0x38 with vptr)
    CAIBase(CAIHost* pHost);
    virtual ~CAIBase();
};

#pragma pack(push, 4)
class CCombatAI : public CAIBase {
public:
    CEntity* m_pEntity;           // +0x038
    CObjectId m_oidTarget1;       // +0x03C
    CObjectId m_oidTarget2;       // +0x040
    CObjectId m_oidTarget3;       // +0x044
    CQuat m_qOrient1;             // +0x048
    CQuat m_qOrient2;             // +0x058
    int m_nField68;               // +0x068
    Vector3 m_vPos6C;             // +0x06C
    Vector3 m_vPos78;             // +0x078
    int m_pad84[2];               // +0x084..+0x08B
    Vector3 m_vPos8C;             // +0x08C
    int m_nField98;               // +0x098
    int m_nField9C;               // +0x09C
    int m_padA0[5];               // +0x0A0..+0x0B3
    Vector3 m_vPosB4;             // +0x0B4
    Vector3 m_vPosC0;             // +0x0C0
    int m_nFieldCC;               // +0x0CC
    int m_nFieldD0;               // +0x0D0
    int m_padD4[5];               // +0x0D4..+0x0E7
    Vector3 m_vPosE8;             // +0x0E8
    Vector3 m_vPosF4;             // +0x0F4
    int m_pad100[5];              // +0x100..+0x113
    Vector3 m_vPos114;            // +0x114
    Vector3 m_vPos120;            // +0x120
    int m_pad12C[5];              // +0x12C..+0x13F
    Vector3 m_vPos140;            // +0x140
    Vector3 m_vPos14C;            // +0x14C
    float m_fField158;            // +0x158
    int m_nField15C;              // +0x15C
    int m_nField160;              // +0x160
    int m_pad164[4];              // +0x164..+0x173
    float m_fField174;            // +0x174
    int m_pad178[5];              // +0x178..+0x18B
    float m_fField18C;            // +0x18C
    int m_pad190[5];              // +0x190..+0x1A3
    float m_fRadius;              // +0x1A4
    int m_pad1A8[6];              // +0x1A8..+0x1BF
    int m_nField1C0;              // +0x1C0
    CObjectId m_oid1C4;           // +0x1C4
    CObjectId m_oid1C8;           // +0x1C8
    CObjectId m_oid1CC;           // +0x1CC
    CObjectId m_oid1D0;           // +0x1D0
    Vector3 m_vPos1D4;            // +0x1D4
    Vector3 m_vPos1E0;            // +0x1E0
    int m_nField1EC;              // +0x1EC
    int m_nField1F0;              // +0x1F0
    int m_nField1F4;              // +0x1F4
    void* m_pOwnerObj;            // +0x1F8
    CSubAI* m_pSubAI;             // +0x1FC
    unsigned char m_aSlot200[3];  // +0x200..+0x202
    unsigned char m_pad203;       // +0x203
    int m_nField204;              // +0x204
    int m_nField208;              // +0x208
    int m_nField20C;              // +0x20C
    int m_nField210;              // +0x210
    CObjectId m_oid214;           // +0x214
    Vector3 m_vPos218;            // +0x218
    Vector3 m_vPos224;            // +0x224
    int m_nField230;              // +0x230
    int m_nField234;              // +0x234
    Vector3 m_vInitPos;           // +0x238
    CQuat m_qInitOrient;          // +0x244
    CSteeringHelper m_steering;   // +0x254

    CCombatAI(CAIHost* pHost, CObjectId oidOwner);
    virtual ~CCombatAI();
};
#pragma pack(pop)

CCombatAI::CCombatAI(CAIHost* pHost, CObjectId oidOwner)
    : CAIBase(pHost)
{
    m_pEntity = pHost->GetEntity();
    m_fRadius = m_pEntity->GetRadius();

    m_oidTarget1 = g_InvalidObjectId;
    m_oidTarget2 = g_InvalidObjectId;
    m_oidTarget3 = g_InvalidObjectId;

    m_nFieldD0 = 0;
    m_nFieldCC = 0;
    m_nField1F4 = 0;
    m_nField1F0 = 0;

    m_pOwnerObj = g_pClientApp->GetObjectArray()->GetObjectById(oidOwner);
    m_nField1C0 = 0;
    m_nField1EC = 0x3B75;

    m_pSubAI = new CSubAI(this);

    m_fField18C = -1.0f;
    m_fField158 = -1.0f;
    m_fField174 = -1.0f;

    m_aSlot200[0] = 0x63;
    m_aSlot200[1] = 0x63;
    m_aSlot200[2] = 0x63;

    m_nField204 = 0;
    m_oid1C4 = g_InvalidObjectId;
    m_oid1C8 = g_InvalidObjectId;

    m_nField160 = 1;
    m_nField230 = 0;
    m_nField208 = 0;
    m_nField20C = 0;
    m_nField210 = 0;
    m_oid214 = g_InvalidObjectId;

    m_nField98 = 0;
    m_nField9C = 0;
    m_nField234 = 0;

    m_vInitPos = m_pEntity->GetPosition();
    m_qInitOrient = m_pEntity->GetOrientation();
}

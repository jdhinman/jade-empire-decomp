// Function: je_render_005b09f0
// Address:  0x005b09f0 (599 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T00:04:54.756Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b09f0
/*
 * Notes:
 * CAuroraEmitterObject::CAuroraEmitterObject (VA 0x005b09f0, 599 B, __thiscall, ret 0x4) constructs a particle-emitter scene object derived from CAuroraRenderObject (base vtable 0x007064b8, derived vtable 0x00706858) bound to a CAuroraNode template.
 * 
 * Initialization Sequence:
 * - Base CAuroraRenderObject(pNode) initializes m_vPos=(0,0,0), m_qRot=(1,0,0,0), m_sName (empty CExoString), m_pNode=pNode, m_fScale=1.0f, m_bFlag28=0, four zeroed state dwords (+0x34..+0x40), and increments the global render-object counter g_nEmitterObjCount (0x0076ed24).
 * - Derived fields: zero-initializes the particle pointer array m_aParticles (+0x44..+0x4c), local vectors m_vDir/m_vAxis/m_vVel/m_vAccel, and identity quaternion m_qLocal.
 * - Node sync & lifetime roll: copies transform (m_vPos, m_qRot) from m_pNode (+0x10..+0x28), downcasts m_pNode via node-type flag check ((m_nFlags & 0x20001) == 0x20001) to read m_fLifeExp (+0x48) and m_fLifeExpVar (+0x54), and computes m_fLife = fBase + 2.0f * ((((float)rand() / 32767.0f) - 0.5f) * fVar).
 * - Orientation & defaults: rotates unit X by m_pNode->m_qRot into m_vDir (+0x54), sets m_vAxis=(1,0,0), m_fStep=0.05f (+0x88), and zeroes m_nField6C (+0x6c) and m_nField9C (+0x9c).
 * 
 * Compiler Details:
 * Writing fBase + 2.0f * ((((float)rand() / 32767.0f) - 0.5f) * fVar) emits x87 fadd st, st(0) for the factor of 2 and aligns the final [esp+0x24] reload cleanly with zero stack delta.
 */

#include "je_common.h"

extern "C" int __cdecl rand();
extern int32_t g_nEmitterObjCount;

struct CExoStringRef {
    char *m_sString;
    uint32_t m_nBufferLength;
    void Assign(const char *s);
    CExoStringRef(const char *s = 0) {
        m_nBufferLength = 0;
        m_sString = 0;
        if (s) { m_sString = new char[1]; }
    }
    ~CExoStringRef();
};

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Quat {
    float w, x, y, z;
    Quat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
    Quat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    Vec3 RotateX() const {
        return Vec3(
            1.0f - 2.0f * (y * y + z * z),
            2.0f * (y * x + w * z),
            2.0f * (z * x - w * y)
        );
    }
};

struct CParticleArray {
    void **element;
    int32_t num;
    int32_t array_size;
    void Allocate(int32_t size);
    CParticleArray(int32_t size = 0) {
        num = 0;
        array_size = 0;
        element = 0;
        if (size > 0) { element = new void *[size]; array_size = size; }
    }
    ~CParticleArray();
};

struct CAuroraEmitterNode;

struct CAuroraNode {
    uint32_t m_nFlags;
    uint32_t m_nPad04[3];
    Vec3 m_vPos;
    Quat m_qRot;

    CAuroraEmitterNode *AsEmitterNode() {
        if ((m_nFlags & 0x20001) == 0x20001) return reinterpret_cast<CAuroraEmitterNode *>(this);
        return 0;
    }
};

struct CAuroraEmitterNode : public CAuroraNode {
    uint32_t m_nPad2C[7];
    float m_fLifeExp;
    uint32_t m_nPad4C[2];
    float m_fLifeExpVar;
};

struct CAuroraRenderObject {
    CAuroraNode *m_pNode;
    Vec3 m_vPos;
    Quat m_qRot;
    float m_fScale;
    uint8_t m_bFlag28;
    CExoStringRef m_sName;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_nField40;

    virtual ~CAuroraRenderObject();

    CAuroraRenderObject(CAuroraNode *pNode) {
        m_pNode = pNode;
        m_fScale = 1.0f;
        m_bFlag28 = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3C = 0;
        m_nField40 = 0;
        g_nEmitterObjCount++;
    }
};

struct CAuroraEmitterObject : public CAuroraRenderObject {
    CParticleArray m_aParticles;
    float m_fLife;
    Vec3 m_vDir;
    Vec3 m_vAxis;
    uint32_t m_nField6C;
    Vec3 m_vVel;
    Vec3 m_vAccel;
    float m_fStep;
    Quat m_qLocal;
    uint32_t m_nField9C;

    virtual ~CAuroraEmitterObject();
    CAuroraEmitterObject(CAuroraNode *pNode);
};

CAuroraEmitterObject::CAuroraEmitterObject(CAuroraNode *pNode)
    : CAuroraRenderObject(pNode)
{
    m_vPos = m_pNode->m_vPos;
    m_qRot = m_pNode->m_qRot;
    float fBase = m_pNode->AsEmitterNode()->m_fLifeExp;
    float fVar = m_pNode->AsEmitterNode()->m_fLifeExpVar;
    m_fLife = fBase + 2.0f * ((((float)rand() / 32767.0f) - 0.5f) * fVar);
    m_vDir = m_pNode->m_qRot.RotateX();
    m_vAxis = Vec3(1.0f, 0.0f, 0.0f);
    m_nField6C = 0;
    m_vVel = Vec3(0.0f, 0.0f, 0.0f);
    m_vAccel = Vec3(0.0f, 0.0f, 0.0f);
    m_qLocal = Quat(1.0f, 0.0f, 0.0f, 0.0f);
    m_fStep = 0.05f;
    m_nField9C = 0;
}

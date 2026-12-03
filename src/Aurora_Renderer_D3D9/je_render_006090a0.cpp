// Function: je_render_006090a0
// Address:  0x006090a0 (1090 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:16:30.231Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006090a0
/*
 * Notes:
 * CAurController::sub_006090a0 evaluates and blends a single Aurora animation controller track onto a target node property in Aurora_Renderer_D3D9.cpp. The controller dispatches on the low 4 bits of m_flags (offset +0x0C): type 1 handles scalar float tracks via je_render_00603c40, type 2 handles 3D vector tracks via je_render_00603ed0 and Vector3 lerp (je_res_005f5750), and types 3/4/5 handle orientation quaternion tracks via je_render_00608810 and quaternion slerp (je_render_005ff880); all other type codes are no-ops. Struct layout: CAurController stores the destination byte offset m_dstOffset at +0x00, a signed 16-bit bind-pose/base offset m_baseOffset at +0x04 (-1 disables additive base accumulation), and m_flags at +0x0C; CAurAnimTarget stores its base-data pointer m_pBaseData at +0x04. ABI and codegen notes: __thiscall member function taking 5 stack arguments (ret 0x14) with a 0x10-byte local frame for sret temporaries returned by je_res_005f5750 and je_render_005ff880. Function-local static CVector3 and CQuaternion scratch buffers with default constructors generate MSVC 2003 one-time initialization guard bits (0x1, 0x2, 0x4, 0x8). Edge cases: when prevTime is negative (sentinel below -0.5f), the track blends from the target's current property value (*pDst) toward the curTime sample; otherwise prevTime is clamped to [0.0f, 256.0f] before sampling the previous pose. Note that in scalar mode (type 1), m_baseOffset is only added to the curTime sample and not re-applied after sampling prevTime, whereas vector mode (type 2) adds the base vector to both samples before blending.
 */

#include "je_common.h"

struct CAurAnimTarget {
    uint32_t m_unk00;
    char* m_pBaseData;
};

struct CVector3 {
    float x, y, z;
    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuaternion {
    float x, y, z, w;
    CQuaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
};

extern CVector3 je_res_005f5750(const CVector3& a, const CVector3& b, float t);
extern CQuaternion je_render_005ff880(const CQuaternion& a, const CQuaternion& b, float t);

class CAurController {
public:
    int32_t m_dstOffset;
    int16_t m_baseOffset;
    uint8_t m_pad06[6];
    uint8_t m_flags;

    void je_render_00603c40(float time, void* pAnim, float* pOut);
    void je_render_00603ed0(float time, void* pAnim, CVector3* pOut);
    void je_render_00608810(float time, void* pAnim, CQuaternion* pOut);

    void sub_006090a0(CAurAnimTarget* pTarget, void* pAnim, float prevTime, float curTime, float weight);
};

void CAurController::sub_006090a0(CAurAnimTarget* pTarget, void* pAnim, float prevTime, float curTime, float weight) {
    int type = m_flags & 0xF;
    if (type == 1) {
        static float s_old;
        static float s_f1;
        static float s_f2;
        float* pDst = (float*)((char*)pTarget + m_dstOffset);
        s_old = *pDst;
        je_render_00603c40(curTime, pAnim, &s_f1);
        if (m_baseOffset != -1) {
            s_f1 += *(float*)(pTarget->m_pBaseData + m_baseOffset);
        }
        if (prevTime < -0.5f) {
            *pDst = (1.0f - weight) * s_old + s_f1 * weight;
        } else {
            float t = (prevTime < 0.0f) ? 0.0f : ((prevTime > 256.0f) ? 256.0f : prevTime);
            je_render_00603c40(t, pAnim, &s_f2);
            *pDst = (1.0f - weight) * s_f2 + s_f1 * weight;
        }
    } else if (type == 2) {
        static CVector3 s_v1;
        static CVector3 s_v2;
        CVector3* pDst = (CVector3*)((char*)pTarget + m_dstOffset);
        je_render_00603ed0(curTime, pAnim, &s_v1);
        if (prevTime < -0.5f) {
            if (m_baseOffset != -1) {
                CVector3* pBase = (CVector3*)(pTarget->m_pBaseData + m_baseOffset);
                s_v1.x += pBase->x;
                s_v1.y += pBase->y;
                s_v1.z += pBase->z;
            }
            *pDst = je_res_005f5750(*pDst, s_v1, weight);
        } else {
            float t = (prevTime < 0.0f) ? 0.0f : ((prevTime > 256.0f) ? 256.0f : prevTime);
            je_render_00603ed0(t, pAnim, &s_v2);
            if (m_baseOffset != -1) {
                CVector3* pBase = (CVector3*)(pTarget->m_pBaseData + m_baseOffset);
                s_v1.x += pBase->x;
                s_v1.y += pBase->y;
                s_v1.z += pBase->z;
                s_v2.x += pBase->x;
                s_v2.y += pBase->y;
                s_v2.z += pBase->z;
            }
            *pDst = je_res_005f5750(s_v2, s_v1, weight);
        }
    } else if (type == 3 || type == 4 || type == 5) {
        static CQuaternion s_q1;
        static CQuaternion s_q2;
        CQuaternion* pDst = (CQuaternion*)((char*)pTarget + m_dstOffset);
        je_render_00608810(curTime, pAnim, &s_q1);
        if (prevTime < -0.5f) {
            *pDst = je_render_005ff880(*pDst, s_q1, weight);
        } else {
            float t = (prevTime < 0.0f) ? 0.0f : ((prevTime > 256.0f) ? 256.0f : prevTime);
            je_render_00608810(t, pAnim, &s_q2);
            *pDst = je_render_005ff880(s_q2, s_q1, weight);
        }
    }
}

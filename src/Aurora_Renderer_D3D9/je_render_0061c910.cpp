// Function: je_render_0061c910
// Address:  0x0061c910 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:29:08.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061c910
/*
 * Notes:
 * CAuroraRenderEmitter::CAuroraRenderEmitter (in Aurora_Renderer_D3D9.cpp, VA 0x0061C910) is the derived constructor for a D3D9 renderer grid/emitter object inheriting from CAuroraRenderObjectBase (base ctor at VA 0x0061C860, size 0x38).
 * 
 * Struct layout (CAuroraRenderEmitter, __thiscall):
 * - +0x00..+0x37: CAuroraRenderObjectBase subobject (vtable replaced with derived vtable 0x0070CC0C).
 * - +0x38 (m_nGridWidth): initialized to 31 (0x1F).
 * - +0x3C (m_nGridHeight): initialized to 31 (0x1F).
 * - +0x40, +0x44, +0x48 (m_fAngleX/Y/Z): initialized to 0.0f.
 * - +0x54 (m_fMaxAngularSpeed): initialized to 57.29578f (0x42652EE1, 180/pi degrees per radian).
 * - +0x58 (m_fAngularStep): initialized to 2.864789f (0x403758B4, 0.05 * 180/pi).
 * - +0x5C (m_fAccumulatedTime): initialized to 0.0f.
 * - +0x60 (m_nStateFlags): initialized to 0.
 * - +0x68 (m_nRenderMode): initialized to 2.
 * 
 * Parameters & ABI: __thiscall (ECX = this, callee cleans 4 bytes via ret 0x4); passes pOwner ([esp+0x4]) to the base constructor and returns this in EAX.
 * 
 * Compiler codegen: Placing m_fAccumulatedTime = 0.0f and m_nStateFlags = 0 after m_nGridWidth/m_nGridHeight = 0x1F keeps eax (0) live across the 0x1F assignments, causing MSVC 7.1 (/O2 /Oy) to allocate ecx for 0x1F and hoist mov ecx, 0x1f right after xor eax, eax while scheduling the five zero stores ahead of the derived vtable write.
 */

#include "je_common.h"

class CAuroraRenderObjectBase {
public:
    CAuroraRenderObjectBase(void* pOwner);
    virtual void Reset();

    uint8_t m_pad04[0x34];
};

class CAuroraRenderEmitter : public CAuroraRenderObjectBase {
public:
    CAuroraRenderEmitter(void* pOwner);
    virtual void Reset();

    int m_nGridWidth;
    int m_nGridHeight;
    float m_fAngleX;
    float m_fAngleY;
    float m_fAngleZ;
    uint32_t m_nPad4C;
    uint32_t m_nPad50;
    float m_fMaxAngularSpeed;
    float m_fAngularStep;
    float m_fAccumulatedTime;
    uint32_t m_nStateFlags;
    uint32_t m_nPad64;
    int m_nRenderMode;
};

CAuroraRenderEmitter::CAuroraRenderEmitter(void* pOwner)
    : CAuroraRenderObjectBase(pOwner) {
    m_fAngleX = 0.0f;
    m_fAngleZ = 0.0f;
    m_fAngleY = 0.0f;
    m_fMaxAngularSpeed = 57.295780181884766f;
    m_fAngularStep = 2.8647890090942383f;
    m_nGridWidth = 0x1F;
    m_nGridHeight = 0x1F;
    m_fAccumulatedTime = 0.0f;
    m_nStateFlags = 0;
    m_nRenderMode = 2;
}

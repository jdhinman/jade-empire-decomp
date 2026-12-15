// Function: je_render_005e1fe0
// Address:  0x005e1fe0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:06:09.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1fe0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraRenderMeshNode::CAuroraRenderMeshNode (VA 0x005e1fe0, 66 bytes) is a __thiscall constructor in Aurora_Renderer_D3D9.cpp that constructs a derived render mesh node over an intermediate visual base and base render object (VA 0x005a3220), zero-initializing its fields and embedded list member before returning `this`. Callers include 0x004f8ed0 and 0x004f9240.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): pointer to the 0x78-byte CAuroraRenderMeshNode object, returned in EAX.
 * - `nParam` ([esp+0x4], callee-cleaned via `ret 0x4`): forwarded to base constructor `CAuroraRenderObjectBase` (VA 0x005a3220).
 * - `+0x00`: vtable pointer (set to 0x0070ae08).
 * - `+0x44..+0x58`: six 32-bit fields zeroed in the intermediate base `CAuroraRenderVisualBase`.
 * - `+0x5C`: 1-byte flag zeroed after `+0x60..+0x68` (three 32-bit fields).
 * - `+0x6C..+0x74`: embedded 12-byte `CExoSimpleList m_aMeshEntries` (count, capacity, data pointer), zero-initialized by its inline constructor.
 * 
 * Compiler Codegen:
 * Placing `m_aMeshEntries` as an embedded struct with an inline constructor in the derived class acts as a scheduling barrier in MSVC 7.1 `/O2`, emitting the derived vtable store (`mov DWORD PTR [esi], <vtable>`) right between the intermediate base's field initializations (+0x44..+0x68, +0x5C) and `m_aMeshEntries`'s constructor (+0x6C..+0x74).
 */

#include "je_common.h"

struct CExoSimpleList
{
    int m_nCount;
    int m_nCapacity;
    void* m_pData;

    CExoSimpleList() : m_nCount(0), m_nCapacity(0), m_pData(0) {}
};

class CAuroraRenderObjectBase
{
public:
    CAuroraRenderObjectBase(int nParam);
    virtual void Render();

    unsigned char m_pad04[0x40];
};

class CAuroraRenderVisualBase : public CAuroraRenderObjectBase
{
public:
    inline CAuroraRenderVisualBase(int nParam)
        : CAuroraRenderObjectBase(nParam)
    {
        m_nField44 = 0;
        m_nField48 = 0;
        m_nField4C = 0;
        m_nField50 = 0;
        m_nField54 = 0;
        m_nField58 = 0;
        m_nField60 = 0;
        m_nField64 = 0;
        m_nField68 = 0;
        m_bFlag5C = 0;
    }

    int m_nField44;
    int m_nField48;
    int m_nField4C;
    int m_nField50;
    int m_nField54;
    int m_nField58;
    unsigned char m_bFlag5C;
    unsigned char m_pad5D[3];
    int m_nField60;
    int m_nField64;
    int m_nField68;
};

class CAuroraRenderMeshNode : public CAuroraRenderVisualBase
{
public:
    CAuroraRenderMeshNode(int nParam);
    virtual void Render();

    CExoSimpleList m_aMeshEntries;
};

CAuroraRenderMeshNode::CAuroraRenderMeshNode(int nParam)
    : CAuroraRenderVisualBase(nParam)
{
}

// Function: je_render_006482f0
// Address:  0x006482f0 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:43.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006482f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x006482F0, 79 bytes, ret 0xc) on a renderer sub-interface located at offset +0x29C inside the outer D3D9 renderer object. Adjusting `this` backward by 0x29C (`add ecx, 0xFFFFFD64`) yields the outer renderer pointer, on which virtual slot +0x184 (slot 97) is invoked with index -1 (`0xFFFFFFFF`) to look up a target node. If the returned node pointer is null or its virtual type query at vtable offset +0x10 (slot 4) does not equal 0x3EA (1002), the method returns 0 (`xor eax, eax`). Otherwise it copies the 12-byte `Vector3` value passed by value on the stack (`[esp+0x8..0x10]`) into the node's `Vector3` field at offset +0x2C (`add esi, 0x2C` followed by three dword stores) and returns 1 (`mov eax, 1`). Passing `Vector3` by value produces both the exact 3-dword copy sequence and the `ret 0xc` callee stack cleanup.
 */

#include "je_common.h"

struct ShaderParamNode {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual int32_t GetType();
    uint8_t pad04[0x28];
    Vector3 m_vValue;
};

struct RendererBase {
    virtual void vfn_000(); virtual void vfn_004(); virtual void vfn_008(); virtual void vfn_00c();
    virtual void vfn_010(); virtual void vfn_014(); virtual void vfn_018(); virtual void vfn_01c();
    virtual void vfn_020(); virtual void vfn_024(); virtual void vfn_028(); virtual void vfn_02c();
    virtual void vfn_030(); virtual void vfn_034(); virtual void vfn_038(); virtual void vfn_03c();
    virtual void vfn_040(); virtual void vfn_044(); virtual void vfn_048(); virtual void vfn_04c();
    virtual void vfn_050(); virtual void vfn_054(); virtual void vfn_058(); virtual void vfn_05c();
    virtual void vfn_060(); virtual void vfn_064(); virtual void vfn_068(); virtual void vfn_06c();
    virtual void vfn_070(); virtual void vfn_074(); virtual void vfn_078(); virtual void vfn_07c();
    virtual void vfn_080(); virtual void vfn_084(); virtual void vfn_088(); virtual void vfn_08c();
    virtual void vfn_090(); virtual void vfn_094(); virtual void vfn_098(); virtual void vfn_09c();
    virtual void vfn_0a0(); virtual void vfn_0a4(); virtual void vfn_0a8(); virtual void vfn_0ac();
    virtual void vfn_0b0(); virtual void vfn_0b4(); virtual void vfn_0b8(); virtual void vfn_0bc();
    virtual void vfn_0c0(); virtual void vfn_0c4(); virtual void vfn_0c8(); virtual void vfn_0cc();
    virtual void vfn_0d0(); virtual void vfn_0d4(); virtual void vfn_0d8(); virtual void vfn_0dc();
    virtual void vfn_0e0(); virtual void vfn_0e4(); virtual void vfn_0e8(); virtual void vfn_0ec();
    virtual void vfn_0f0(); virtual void vfn_0f4(); virtual void vfn_0f8(); virtual void vfn_0fc();
    virtual void vfn_100(); virtual void vfn_104(); virtual void vfn_108(); virtual void vfn_10c();
    virtual void vfn_110(); virtual void vfn_114(); virtual void vfn_118(); virtual void vfn_11c();
    virtual void vfn_120(); virtual void vfn_124(); virtual void vfn_128(); virtual void vfn_12c();
    virtual void vfn_130(); virtual void vfn_134(); virtual void vfn_138(); virtual void vfn_13c();
    virtual void vfn_140(); virtual void vfn_144(); virtual void vfn_148(); virtual void vfn_14c();
    virtual void vfn_150(); virtual void vfn_154(); virtual void vfn_158(); virtual void vfn_15c();
    virtual void vfn_160(); virtual void vfn_164(); virtual void vfn_168(); virtual void vfn_16c();
    virtual void vfn_170(); virtual void vfn_174(); virtual void vfn_178(); virtual void vfn_17c();
    virtual void vfn_180();
    virtual ShaderParamNode* GetNode(int32_t index);
};

struct RendererSubInterface {
    int32_t sub_006482f0(Vector3 val);
};

int32_t RendererSubInterface::sub_006482f0(Vector3 val) {
    RendererBase* outer = reinterpret_cast<RendererBase*>(reinterpret_cast<char*>(this) - 0x29c);
    ShaderParamNode* node = outer->GetNode(-1);
    if (node == 0 || node->GetType() != 0x3ea) {
        return 0;
    }
    node->m_vValue = val;
    return 1;
}

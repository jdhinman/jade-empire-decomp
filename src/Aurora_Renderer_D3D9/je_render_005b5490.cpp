// Function: je_render_005b5490
// Address:  0x005b5490 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:17:49.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5490
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall constructor (VA 0x005B5490, 188 bytes, ret 0x4, returns this in eax) for an Aurora Engine skin-mesh render node (node type bitmask 0x61 = 0x01 header | 0x20 trimesh | 0x40 skin). Struct layout: +0x000..+0x11F is the AuroraTrimeshNode base class constructed via je_render_005b4100(pModel), with its node type field at +0x00 updated to 0x61 at the end of construction; +0x120..+0x12B, +0x13C..+0x147, and +0x148..+0x153 are three 12-byte CExoArrayList<T> members (element, num, array_size) whose inlined constructors zero num (+4), array_size (+8), and element (+0) before calling their respective Allocate(0) helpers (je_render_005a1f00, je_render_005a2000, je_render_0059a1d0); +0x12C and +0x130 are 32-bit sentinel indices set to -1 (0xFFFFFFFF); +0x134 and +0x138 are 32-bit fields zeroed to 0; and +0x154..+0x15F is a fourth 12-byte array list zeroed inline without an Allocate call. ABI and codegen rationale: under MSVC .NET 2003 /O2 /Oy /EHsc, an fs:0x0 SEH frame spills this into a 4-byte stack slot and advances the EH unwind state at [esp+0x18] from -1 to 0 (DWORD write), 1 (BYTE), and 2 (BYTE) across the potentially throwing base and array constructors; no state 3 write is emitted after +0x148 because the remaining zero-inits and scalar stores cannot throw. Assigning -1 to both +0x12C and +0x130 triggers MSVC's 3-byte `or eax, -1` constant load. Edge cases: if any Allocate(0) throws, the EH table unwinds previously constructed CExoArrayList members and the AuroraTrimeshNode base in reverse declaration order.
 */

#include "je_common.h"

struct AuroraTrimeshNode {
    uint32_t m_nNodeType;
    uint8_t m_pad04[0x11c];
    AuroraTrimeshNode(void *pModel);
    ~AuroraTrimeshNode();
};

template <typename T>
struct CExoArrayList {
    T *element;
    int32_t num;
    int32_t array_size;

    CExoArrayList(int32_t nInitialSize = 0) {
        num = 0;
        array_size = 0;
        element = 0;
        Allocate(nInitialSize);
    }
    ~CExoArrayList();
    void Allocate(int32_t nSize);
};

struct TrivialArrayList {
    void *element;
    int32_t num;
    int32_t array_size;

    TrivialArrayList() {
        num = 0;
        array_size = 0;
        element = 0;
    }
    ~TrivialArrayList();
};

struct SkinBoneWeight { uint32_t v; };
struct SkinBoneQuat { uint32_t v; };
struct SkinBonePos { uint32_t v; };

struct sub_005b5490 : public AuroraTrimeshNode {
    CExoArrayList<SkinBoneWeight> m_aWeights;
    int32_t m_nField12C;
    int32_t m_nField130;
    int32_t m_nField134;
    int32_t m_nField138;
    CExoArrayList<SkinBoneQuat> m_aQuats;
    CExoArrayList<SkinBonePos> m_aPositions;
    TrivialArrayList m_aBones;

    sub_005b5490(void *pModel);
};

sub_005b5490::sub_005b5490(void *pModel)
    : AuroraTrimeshNode(pModel)
{
    m_nField138 = 0;
    m_nField134 = 0;
    m_nField12C = -1;
    m_nField130 = -1;
    m_nNodeType = 0x61;
}

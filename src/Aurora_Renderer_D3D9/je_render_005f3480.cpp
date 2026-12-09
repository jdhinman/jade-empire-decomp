// Function: je_render_005f3480
// Address:  0x005f3480 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:39:58.663Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3480
/*
 * Notes:
 * Role: renderer state setter called on the renderer object. Inputs: one Vector3 pointer; no return value. Side effects: incoming vector is copied verbatim to this+0x18; a temporary (x,y,0) is built from original XY; the normalization helper writes a unit vector to this+0x30 (the callee supplies its own fallback when input magnitude is below threshold); this+0x860 receives sqrt(x*x+y*y); incoming Z does not affect derived values. Registered renderables: pointer array at this+0x868, signed count at this+0x86c; when count <= 0 no iteration occurs; for i=0..count-1 call virtual slot 50 (byte offset 0xC8), no arguments, on each renderable. Null input, null renderable pointers, and rejection of invalid negative counts are not checked in this method. Calling convention is __thiscall with one stack argument cleaned by callee (ret 4). Structure names are reconstruction labels, not recovered originals. Both local /G7 and hosted full-TU checks are clean at 100%.
 */

#include "je_common.h"

Vector3 *__cdecl Vector3Normalize(Vector3 *out, Vector3 *in);
float __cdecl Vector3Length(Vector3 *in);

class Renderable {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void OnRenderableEvent();
};

class RenderState {
public:
    void SetSource(Vector3 *source);

    char pad_00[0x18];
    Vector3 sourceCopy;
    char pad_24[0x30 - 0x24];
    Vector3 direction;
    char pad_3c[0x860 - 0x3c];
    float sourceLengthXY;
    char pad_864[0x868 - 0x864];
    Renderable **renderables;
    int renderableCount;
};

void RenderState::SetSource(Vector3 *source)
{
    Vector3 horizontal;
    Vector3 normalized;

    sourceCopy = *source;

    horizontal.x = source->x;
    horizontal.y = source->y;
    horizontal.z = 0.0f;

    direction = *Vector3Normalize(&normalized, &horizontal);

    sourceLengthXY = Vector3Length(&horizontal);

    for (int i = 0; i < renderableCount; ++i) {
        renderables[i]->OnRenderableEvent();
    }
}

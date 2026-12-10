// Function: je_render_005ac5c0
// Address:  0x005ac5c0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:59:25.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac5c0
/*
 * Notes:
 * Subsystem: Aurora D3D9 Renderer Effect Node Factory (Aurora_Renderer_D3D9.cpp).
 * Role: Heap-allocates a `0x44`-byte polymorphic `CRenderEffectNode`, constructs it in place with default transform/scale fields and owning factory back-pointer, increments the global active node counter, invokes virtual `Initialize()` (`+0xbc`), and returns the new instance.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CRenderFactory*` in `ecx`): factory pointer stored at `pNode->m_pFactory` (`+0x04`).
 * - Allocated `CRenderEffectNode` (size `0x44` bytes):
 *   - `+0x00`: vtable pointer (`0x7064b8`, virtual `+0xbc` = `Initialize()`).
 *   - `+0x04`: `m_pFactory` (owning factory pointer).
 *   - `+0x08..+0x10`, `+0x18..+0x20`, `+0x2c..+0x40`: integer/pointer fields zero-initialized.
 *   - `+0x14`, `+0x24`: float scale fields initialized to `1.0f` (`0x3f800000`).
 *   - `+0x28`: `unsigned char m_bActive` zero-initialized.
 * - Global `g_nCreatedRenderNodeCount` (`0x76ed24`): incremented by `1` on successful allocation.
 * 
 * Algorithm & Compiler Codegen Details:
 * Calls `operator new(0x44)`. If non-null, runs the inline constructor (setting vtable, zeroing fields using a single `xor ecx, ecx`, loading `0x3f800000` once into `edx` for both float stores, storing `m_pFactory`, and incrementing `g_nCreatedRenderNodeCount`), then dispatches virtual `Initialize()` (`+0xbc`) unconditionally (even on the null-allocation path, standard MSVC C++ `new T(...)` followed by `p->Initialize()` without a null guard, which causes MSVC to duplicate the tail virtual call across both branches). Modders tracking renderer effect allocations can hook `CreateEffectNode` or monitor the global counter at `0x76ed24`.
 */

extern int g_nCreatedRenderNodeCount;

class CRenderFactory;

struct CTransform {
    float qx, qy, qz, qw;
    float px, py, pz;
    CTransform() {
        qx = 0.0f;
        qy = 0.0f;
        qz = 0.0f;
        pz = 0.0f;
        py = 0.0f;
        px = 0.0f;
        qw = 1.0f;
    }
};

struct CNodeList {
    int m_a;
    int m_b;
    CNodeList() {
        m_b = 0;
        m_a = 0;
    }
};

class CRenderEffectNode {
public:
    CRenderFactory* m_pFactory;       // +0x04
    CTransform m_transform;           // +0x08..+0x20
    float m_fScaleB;                  // +0x24
    unsigned char m_bActive;          // +0x28
    unsigned char m_pad29[3];
    CNodeList m_list;                 // +0x2c..+0x30
    int m_nField34;                   // +0x34
    int m_nField38;                   // +0x38
    int m_nField3c;                   // +0x3c
    int m_nField40;                   // +0x40

    CRenderEffectNode(CRenderFactory* pFactory) {
        m_pFactory = pFactory;
        m_bActive = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3c = 0;
        m_nField40 = 0;
        m_fScaleB = 1.0f;
        g_nCreatedRenderNodeCount++;
    }

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7c();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8c();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9c();
    virtual void VFunca0();
    virtual void VFunca4();
    virtual void VFunca8();
    virtual void VFuncac();
    virtual void VFuncb0();
    virtual void VFuncb4();
    virtual void VFuncb8();
    virtual void Initialize();        // +0xbc
};

class CRenderFactory {
public:
    CRenderEffectNode* CreateEffectNode();
};

CRenderEffectNode* CRenderFactory::CreateEffectNode() {
    CRenderEffectNode* pNode = new CRenderEffectNode(this);
    pNode->Initialize();
    return pNode;
}

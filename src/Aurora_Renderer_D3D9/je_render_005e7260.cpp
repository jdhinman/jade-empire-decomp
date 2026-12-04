// Function: je_render_005e7260
// Address:  0x005e7260 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:06:43.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7260
/*
 * Notes:
 * This renderer entry point is a thiscall mode dispatcher with one callee-cleaned stack argument. It publishes the current renderer in a global while work is in flight and clears that pointer before every return. If the dword at +0x404 is zero, it first invokes vtable slot 0x180. Mode 0 calls slot 0x184. Mode 1 calls helper je_render_0059be10, then slots 0x178, 0x188(0), and 0x18c. Mode 2 calls the same helper, then slots 0x188(1), 0x190, 0x5c, 0x17c, and sets the byte at +0x3ad to 1. Other mode values do nothing after the optional prologue call. The global is scoped to the operation and is not retained afterward. These offsets provide a map for renderer-state modding: +0x404 gates initialization-like work, +0x3ad records completion of the mode-2 path, and the vtable calls form the per-mode rendering operations.
 */

class AuroraRendererD3D9 {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098(int);
    virtual void v099();
    virtual void v100();

    unsigned char m_pad004[0x3ad - 4];
    unsigned char m_bFlag3AD;
    unsigned char m_pad3AE[0x404 - 0x3ae];
    int m_nField404;

    void je_render_005e7260(int nMode);
};

extern AuroraRendererD3D9* g_pActiveRenderer;
void je_render_0059be10();

void AuroraRendererD3D9::je_render_005e7260(int nMode) {
    g_pActiveRenderer = this;
    if (m_nField404 == 0) {
        v096();
    }

    switch (nMode) {
        case 0:
            v097();
            break;
        case 1:
            je_render_0059be10();
            v094();
            v098(0);
            v099();
            break;
        case 2:
            je_render_0059be10();
            v098(1);
            v100();
            v023();
            v095();
            m_bFlag3AD = 1;
            break;
        default:
            break;
    }

    g_pActiveRenderer = 0;
}

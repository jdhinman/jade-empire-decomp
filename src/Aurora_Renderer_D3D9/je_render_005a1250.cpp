// Function: je_render_005a1250
// Address:  0x005a1250 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:32:28.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1250
/*
 * Notes:
 * CRenderableNode::SetModAlpha(float fAlpha) (0x005a1250, 232 bytes) validates, clamps, and assigns a renderable node's modulated alpha value in [0.0f, 1.0f], notifying observers via vtable slot +0x230 whenever the value changes in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CRenderableNode instance.
 *   - +0x140 (float m_fModAlpha): current modulated alpha opacity factor.
 *   - vtable +0x230 (NotifyPropertyChanged(int32_t nPropertyId, int32_t nFlags)): invoked with (6, 0) when m_fModAlpha changes.
 * - fAlpha (stack +0x4, float): requested modulated alpha.
 * - FormatWarningMessage (0x005d5030, cdecl varargs): formats the out-of-range diagnostic string into a 256-byte stack buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether 0.0f <= fAlpha && fAlpha <= 1.0f.
 * 2. If outside [0.0f, 1.0f], formats "Gameside is setting modalpha to invalid value %f" (promoting fAlpha to double) into char szWarning[256] and clamps fAlpha to 0.0f (if < 0.0f) or 1.0f (if > 1.0f).
 * 3. If m_fModAlpha != fAlpha, stores fAlpha into m_fModAlpha (+0x140) and calls NotifyPropertyChanged(6, 0).
 * 
 * Codegen Notes:
 * The 256-byte stack buffer triggers MSVC 7.1 /GS stack cookie protection (0x104-byte frame with __security_check_cookie at 0x006b2a40). Writing !(0.0f <= fAlpha && fAlpha <= 1.0f) reproduces the exact fld 0.0f; fcomp fAlpha; test ah,0x41; jp sequence before the second range test.
 */

extern "C" int32_t FormatWarningMessage(char* pBuffer, int32_t nBufferSize, const char* szFormat, ...);

class CRenderableNode {
public:
    uint8_t m_pad04[0x13c];
    float   m_fModAlpha;

    virtual void Slot000(); virtual void Slot001(); virtual void Slot002(); virtual void Slot003();
    virtual void Slot004(); virtual void Slot005(); virtual void Slot006(); virtual void Slot007();
    virtual void Slot008(); virtual void Slot009(); virtual void Slot010(); virtual void Slot011();
    virtual void Slot012(); virtual void Slot013(); virtual void Slot014(); virtual void Slot015();
    virtual void Slot016(); virtual void Slot017(); virtual void Slot018(); virtual void Slot019();
    virtual void Slot020(); virtual void Slot021(); virtual void Slot022(); virtual void Slot023();
    virtual void Slot024(); virtual void Slot025(); virtual void Slot026(); virtual void Slot027();
    virtual void Slot028(); virtual void Slot029(); virtual void Slot030(); virtual void Slot031();
    virtual void Slot032(); virtual void Slot033(); virtual void Slot034(); virtual void Slot035();
    virtual void Slot036(); virtual void Slot037(); virtual void Slot038(); virtual void Slot039();
    virtual void Slot040(); virtual void Slot041(); virtual void Slot042(); virtual void Slot043();
    virtual void Slot044(); virtual void Slot045(); virtual void Slot046(); virtual void Slot047();
    virtual void Slot048(); virtual void Slot049(); virtual void Slot050(); virtual void Slot051();
    virtual void Slot052(); virtual void Slot053(); virtual void Slot054(); virtual void Slot055();
    virtual void Slot056(); virtual void Slot057(); virtual void Slot058(); virtual void Slot059();
    virtual void Slot060(); virtual void Slot061(); virtual void Slot062(); virtual void Slot063();
    virtual void Slot064(); virtual void Slot065(); virtual void Slot066(); virtual void Slot067();
    virtual void Slot068(); virtual void Slot069(); virtual void Slot070(); virtual void Slot071();
    virtual void Slot072(); virtual void Slot073(); virtual void Slot074(); virtual void Slot075();
    virtual void Slot076(); virtual void Slot077(); virtual void Slot078(); virtual void Slot079();
    virtual void Slot080(); virtual void Slot081(); virtual void Slot082(); virtual void Slot083();
    virtual void Slot084(); virtual void Slot085(); virtual void Slot086(); virtual void Slot087();
    virtual void Slot088(); virtual void Slot089(); virtual void Slot090(); virtual void Slot091();
    virtual void Slot092(); virtual void Slot093(); virtual void Slot094(); virtual void Slot095();
    virtual void Slot096(); virtual void Slot097(); virtual void Slot098(); virtual void Slot099();
    virtual void Slot100(); virtual void Slot101(); virtual void Slot102(); virtual void Slot103();
    virtual void Slot104(); virtual void Slot105(); virtual void Slot106(); virtual void Slot107();
    virtual void Slot108(); virtual void Slot109(); virtual void Slot110(); virtual void Slot111();
    virtual void Slot112(); virtual void Slot113(); virtual void Slot114(); virtual void Slot115();
    virtual void Slot116(); virtual void Slot117(); virtual void Slot118(); virtual void Slot119();
    virtual void Slot120(); virtual void Slot121(); virtual void Slot122(); virtual void Slot123();
    virtual void Slot124(); virtual void Slot125(); virtual void Slot126(); virtual void Slot127();
    virtual void Slot128(); virtual void Slot129(); virtual void Slot130(); virtual void Slot131();
    virtual void Slot132(); virtual void Slot133(); virtual void Slot134(); virtual void Slot135();
    virtual void Slot136(); virtual void Slot137(); virtual void Slot138(); virtual void Slot139();
    virtual void NotifyPropertyChanged(int32_t nPropertyId, int32_t nFlags);

    void SetModAlpha(float fAlpha);
};

void CRenderableNode::SetModAlpha(float fAlpha) {
    if (!(0.0f <= fAlpha && fAlpha <= 1.0f)) {
        char szWarning[256];
        FormatWarningMessage(szWarning, 256, "Gameside is setting modalpha to invalid value %f", fAlpha);
        if (fAlpha < 0.0f) {
            fAlpha = 0.0f;
        } else if (fAlpha > 1.0f) {
            fAlpha = 1.0f;
        }
    }

    if (m_fModAlpha != fAlpha) {
        m_fModAlpha = fAlpha;
        NotifyPropertyChanged(6, 0);
    }
}

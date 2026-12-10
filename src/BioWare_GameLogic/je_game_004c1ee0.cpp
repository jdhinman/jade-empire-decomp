// Function: je_game_004c1ee0
// Address:  0x004c1ee0 (757 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:13:35.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c1ee0
/*
 * Notes:
 * CCreature::ApplyVisualOverlay (BioWare_GameLogic.cpp, source file .\ccreature.cpp around line 8927 / 0x22df) applies or removes a visual texture overlay and RGB color tint on a creature's primary and secondary model parts using 2DA table 0x6d (109).
 * 
 * Parameters & Layout:
 * - `this` (CCreature* in ECX/EBP): queries its CModelPartManager via virtual slot +0xcc (`GetModelPartManager()`), and dispatches `ApplyColorTint(CVector, float)` and `ClearColorTint()`.
 * - `nOverlayRow` (`int`, `[esp+0x64]`): 1-based row index into 2DA table 0x6d; values <= 0 clear the active overlay and color tint.
 * - `CModelPartManager`: virtual slot +0x0c (`GetModel(int)`) retrieves `CAuroraModel*` for body slot 0xff (required) and secondary/head slot 0xfe (optional).
 * - `CAuroraModel`: virtual slot +0x1e8 clears the overlay texture; virtual slot +0x1f4 (`SetOverlayTexture(const char*)`) applies the texture and returns a 1-byte boolean status (`unsigned char`).
 * 
 * Algorithm & Side Effects:
 * 1. If `GetModelPartManager()` or model slot 0xff is null, immediately returns 0.
 * 2. When `nOverlayRow > 0`, looks up 2DA table 0x6d through `g_pRules->m_p2daArray->Get2DA(0x6d)`, firing a debug assertion (`.\ccreature.cpp`, line 0x22df) if missing.
 * 3. Reads the `"Texture"` column into a stack `CExoString`, applies it to model 0xff, and if successful and model 0xfe exists, also applies it to model 0xfe.
 * 4. If overlay application succeeded and all three float columns `"R"`, `"G"`, and `"B"` exist in the row, invokes `ApplyColorTint(vColor, 100000.0f)` (`0x47c35000`).
 * 5. When `nOverlayRow <= 0`, clears the overlay on slot 0xff (and slot 0xfe if present), calls `ClearColorTint()`, and returns 0.
 * 
 * Compiler Codegen Details:
 * - Passing string literals `"Texture"`, `"R"`, `"G"`, `"B"` via implicit `CExoString(const char*)` conversion causes MSVC 7.1 to emit explicit `lea reg, [esp+XX]; push reg` for each temporary rather than reusing `eax`.
 * - Short-circuit `&&` across the three `GetFLOATEntry` calls emits a bitmask (`0x1`, `0x3`, `0x7`) in `[esp+0x10]` / `ebx` gating reverse-order `~CExoString` destruction across SEH states 2, 3, and 4.
 * - Hoisting `int bResult = 0;` to function scope with a single `return bResult;` lets MSVC 7.1 tail-duplicate the epilogue, emitting `mov eax, edi` for the `nOverlayRow > 0` path and `mov eax, ebx` (using zeroed `ebx`) for the null/clear paths.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
    const char* CStr() const;
};

struct C2DA {
    int GetCExoStringEntry(int nRow, const CExoString& sColumn, CExoString* psValue);
    int GetFLOATEntry(int nRow, const CExoString& sColumn, float* pfValue);
};

struct C2DAArray {
    C2DA* Get2DA(int nTableId);
};

struct CRules {
    C2DAArray* m_p2daArray;
};

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CRules* g_pRules;
extern CExoBase* g_pExoBase;

struct CAuroraModel {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual void VFuncCC();
    virtual void VFuncD0();
    virtual void VFuncD4();
    virtual void VFuncD8();
    virtual void VFuncDC();
    virtual void VFuncE0();
    virtual void VFuncE4();
    virtual void VFuncE8();
    virtual void VFuncEC();
    virtual void VFuncF0();
    virtual void VFuncF4();
    virtual void VFuncF8();
    virtual void VFuncFC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual void VFunc180();
    virtual void VFunc184();
    virtual void VFunc188();
    virtual void VFunc18C();
    virtual void VFunc190();
    virtual void VFunc194();
    virtual void VFunc198();
    virtual void VFunc19C();
    virtual void VFunc1A0();
    virtual void VFunc1A4();
    virtual void VFunc1A8();
    virtual void VFunc1AC();
    virtual void VFunc1B0();
    virtual void VFunc1B4();
    virtual void VFunc1B8();
    virtual void VFunc1BC();
    virtual void VFunc1C0();
    virtual void VFunc1C4();
    virtual void VFunc1C8();
    virtual void VFunc1CC();
    virtual void VFunc1D0();
    virtual void VFunc1D4();
    virtual void VFunc1D8();
    virtual void VFunc1DC();
    virtual void VFunc1E0();
    virtual void VFunc1E4();
    virtual void ClearOverlayTexture();                    // +0x1e8
    virtual void VFunc1EC();
    virtual void VFunc1F0();
    virtual unsigned char SetOverlayTexture(const char*);  // +0x1f4
};

struct CModelPartManager {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAuroraModel* GetModel(int nSlot); // +0x0c
};

struct CCreature {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void VFuncC0();
    virtual void VFuncC4();
    virtual void VFuncC8();
    virtual CModelPartManager* GetModelPartManager(); // +0xcc

    void ClearColorTint();
    void ApplyColorTint(CVector vColor, float fDuration);
    int ApplyVisualOverlay(int nOverlayRow);
};

int CCreature::ApplyVisualOverlay(int nOverlayRow) {
    int bResult = 0;
    CModelPartManager* pParts = GetModelPartManager();
    if (pParts && pParts->GetModel(0xff)) {
        if (nOverlayRow > 0) {
            CExoString sTexture;
            C2DA* p2DA = g_pRules->m_p2daArray->Get2DA(0x6d);
            if (!p2DA) {
                g_pExoBase->m_pDebug->Assert(0x22df, ".\\ccreature.cpp", 0);
            }

            CVector vColor;
            p2DA->GetCExoStringEntry(nOverlayRow, "Texture", &sTexture);

            bResult = pParts->GetModel(0xff)->SetOverlayTexture(sTexture.CStr());
            if (bResult && pParts->GetModel(0xfe)) {
                bResult = pParts->GetModel(0xfe)->SetOverlayTexture(sTexture.CStr());
            }

            if (bResult &&
                p2DA->GetFLOATEntry(nOverlayRow, "R", &vColor.x) &&
                p2DA->GetFLOATEntry(nOverlayRow, "G", &vColor.y) &&
                p2DA->GetFLOATEntry(nOverlayRow, "B", &vColor.z)) {
                ApplyColorTint(vColor, 100000.0f);
            }
        } else {
            pParts->GetModel(0xff)->ClearOverlayTexture();
            if (pParts->GetModel(0xfe)) {
                pParts->GetModel(0xfe)->ClearOverlayTexture();
            }
            ClearColorTint();
        }
    }
    return bResult;
}

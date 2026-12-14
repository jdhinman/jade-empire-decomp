// Function: je_game_00688e60
// Address:  0x00688e60 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:44.080Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688e60
/*
 * Notes:
 * CMiniGameEntity::SetModel replaces the entity's Aurora 3D model by deleting any previous instance, loading the new model by CResRef, applying its stored scale/parameter and scene attachment on success, or clearing the stored CResRef on failure.
 * 
 * Subsystem & Parameters:
 * - Part of the minigame entity / rendering subsystem (CMiniGameEntity, __thiscall, cleans 0x10 bytes via ret 0x10).
 * - Takes CResRef resModel by value (16 bytes); returns int (1 if model loaded, 0 otherwise).
 * 
 * Key Struct Layout & Offsets:
 * - +0x188: CAurModel* m_pModel (virtual deleting destructor at vtable[0], AttachToScene at +0x8C, SetScaleOrParam at +0x148).
 * - +0x18C..+0x19B: CResRef m_resModel (16 bytes).
 * - +0x19C: float m_fScale passed to SetScaleOrParam(m_fScale, 1).
 * - Global g_pDefaultScene (0x76C908) is passed to AttachToScene(g_pDefaultScene, 3).
 * 
 * Algorithm & Side Effects:
 * - Deletes existing m_pModel if non-null.
 * - Calls LoadAurModel(resModel.GetResRefStr(), "", 0, 0, 0) (__cdecl, 5 args) and stores the result in m_pModel.
 * - If non-null, configures the model via SetScaleOrParam(m_fScale, 1), copies resModel into m_resModel, and attaches it to g_pDefaultScene with layer 3.
 * - If null, clears m_resModel to "".
 * - Returns m_pModel != 0.
 * 
 * Compiler Codegen Notes:
 * - Because CResRef::operator= returns CResRef by value, MSVC 7.1 (/O2) allocates a 16-byte stack temporary (sub esp, 0x10) reused by both branches, and tail-duplicates the final return m_pModel != 0 check, matching all 56 instructions identically.
 */

struct CResRef {
    char m_resRef[16];

    const char* GetResRefStr() const;
    CResRef operator=(const CResRef& rhs);
    CResRef operator=(const char* szName);
};

class CAurModel {
public:
    virtual ~CAurModel();
    virtual void Pad004(); virtual void Pad008(); virtual void Pad00C();
    virtual void Pad010(); virtual void Pad014(); virtual void Pad018(); virtual void Pad01C();
    virtual void Pad020(); virtual void Pad024(); virtual void Pad028(); virtual void Pad02C();
    virtual void Pad030(); virtual void Pad034(); virtual void Pad038(); virtual void Pad03C();
    virtual void Pad040(); virtual void Pad044(); virtual void Pad048(); virtual void Pad04C();
    virtual void Pad050(); virtual void Pad054(); virtual void Pad058(); virtual void Pad05C();
    virtual void Pad060(); virtual void Pad064(); virtual void Pad068(); virtual void Pad06C();
    virtual void Pad070(); virtual void Pad074(); virtual void Pad078(); virtual void Pad07C();
    virtual void Pad080(); virtual void Pad084(); virtual void Pad088();
    virtual void AttachToScene(void* pScene, int nLayer);
    virtual void Pad090(); virtual void Pad094(); virtual void Pad098(); virtual void Pad09C();
    virtual void Pad0A0(); virtual void Pad0A4(); virtual void Pad0A8(); virtual void Pad0AC();
    virtual void Pad0B0(); virtual void Pad0B4(); virtual void Pad0B8(); virtual void Pad0BC();
    virtual void Pad0C0(); virtual void Pad0C4(); virtual void Pad0C8(); virtual void Pad0CC();
    virtual void Pad0D0(); virtual void Pad0D4(); virtual void Pad0D8(); virtual void Pad0DC();
    virtual void Pad0E0(); virtual void Pad0E4(); virtual void Pad0E8(); virtual void Pad0EC();
    virtual void Pad0F0(); virtual void Pad0F4(); virtual void Pad0F8(); virtual void Pad0FC();
    virtual void Pad100(); virtual void Pad104(); virtual void Pad108(); virtual void Pad10C();
    virtual void Pad110(); virtual void Pad114(); virtual void Pad118(); virtual void Pad11C();
    virtual void Pad120(); virtual void Pad124(); virtual void Pad128(); virtual void Pad12C();
    virtual void Pad130(); virtual void Pad134(); virtual void Pad138(); virtual void Pad13C();
    virtual void Pad140(); virtual void Pad144();
    virtual void SetScaleOrParam(float fParam, int bUpdate);
};

extern "C" CAurModel* LoadAurModel(const char* szName, const char* szSuperModel, int nFlags, int nParam4, int nParam5);
extern void* g_pDefaultScene;

class CMiniGameEntity {
public:
    unsigned char m_pad00[0x188];
    CAurModel* m_pModel;
    CResRef m_resModel;
    float m_fScale;

    int SetModel(CResRef resModel);
};

int CMiniGameEntity::SetModel(CResRef resModel)
{
    if (m_pModel != 0)
    {
        delete m_pModel;
    }

    m_pModel = LoadAurModel(resModel.GetResRefStr(), "", 0, 0, 0);
    if (m_pModel != 0)
    {
        m_pModel->SetScaleOrParam(m_fScale, 1);
        m_resModel = resModel;
        m_pModel->AttachToScene(g_pDefaultScene, 3);
    }
    else
    {
        m_resModel = "";
    }

    return m_pModel != 0;
}

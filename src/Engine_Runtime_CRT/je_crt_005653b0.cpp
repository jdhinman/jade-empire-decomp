// Function: je_crt_005653b0
// Address:  0x005653b0 (9036 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T16:38:37.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005653b0
/*
 * Notes:
 * GuiManager::sub_005653b0 (9,036 B, 2,226 instructions) is Jade Empire: Special Edition's central UI panel factory and screen instantiation dispatcher (__thiscall with 2 stack args: int32_t panelId, int32_t arg2, ret 0x8). It first checks whether m_panels[panelId] (offset +0x8c on GuiManager) already exists; if so, it clears the panel's flag at +0x74 and returns early. Otherwise it initializes helpStrRef = 0 and dispatches panelId across a 109-entry jump table (cases 1..109, lea eax,[ecx-1]; cmp eax,0x6c) allocating 85 distinct GuiPanel subclasses via operator new (sizes ranging from 0xd4 up to 0xe41c bytes, each wrapped in its own MSVC /EHsc try state 0x00..0x54) and registering each panel via RegisterPanel(panel, flagA, 1). Several panels perform extra setup: case 2 and case 65 forward arg2 != 0 to their constructors; case 8 and case 44 deactivate panel 61 (offset +0xf4) via vtable slot +0x3c; case 44 invokes a temporary LocalScopeGuard().Apply(0, 1) (EH state 0x1e, inline virtual dtor restoring vftable at [esp+0x14]); case 68 passes a stack GuiRect {15, 120, 100, 500} to vtable slot +0x04; cases 35 and 55 query PlayerState via g_appEngine->m_subA0 (+0xa0) to pick context-sensitive help string IDs (case 55 switching on PlayerState::m_mode9d4 at +0x9d4). Unknown IDs log an error at line 0x1930 via g_appEngine->m_logger (+0x08). Finally, if panelId != 0x6d and g_appEngine->m_subB8->m_helpEnabled (+0xb8 -> +0x188) is non-zero, it writes helpStrRef to panel +0x7c and invokes vtable slot +0x28. Modders adding custom UI screens can register new panel IDs in this switch table and configure their allocation size, modal flags, and help StrRef.
 */

#include "je_common.h"

struct GuiManager;

struct GuiRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct GuiPanel {
    virtual void VFunc00();
    virtual void VFunc04(GuiRect* rect);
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
    virtual void VFunc3C(int32_t arg);

    uint8_t pad_04[0x70];
    int32_t m_flag74;
    int32_t m_flag78;
    int32_t m_helpStrRef;

    void SetActive(int32_t active);
    void SetSecondary(int32_t active);
    void SetMode(int32_t mode);
};

struct PanelFactoryHelper {
    void NotifyCreate();
};
extern PanelFactoryHelper g_panelHelper;

struct PlayerState {
    uint8_t pad_00[0x588];
    uint32_t m_flag588;
    uint8_t pad_58c[0x3cc];
    uint32_t m_count958;
    uint8_t pad_95c[0x78];
    uint8_t m_mode9d4;
};

struct GameSubA0 {
    PlayerState* GetPlayerState();
};

struct GameSubB8 {
    uint8_t pad_00[0x188];
    int32_t m_helpEnabled;
};

struct LoggerSub {
    void LogError(int32_t line, const char* file, const char* msg);
};

struct AppEngine {
    uint8_t pad_00[0x08];
    LoggerSub* m_logger;
    uint8_t pad_0c[0x94];
    GameSubA0* m_subA0;
    uint8_t pad_a4[0x14];
    GameSubB8* m_subB8;
};
extern AppEngine* g_appEngine;

struct LocalScopeGuard {
    virtual ~LocalScopeGuard() {}
    void Apply(int32_t a, int32_t b);
};

struct Panel_00 : GuiPanel {
    uint8_t m_body[0x1200];
    Panel_00(GuiManager* mgr, int32_t flag);
};
struct Panel_01 : GuiPanel {
    uint8_t m_body[0x2a60];
    Panel_01(GuiManager* mgr);
};
struct Panel_02 : GuiPanel {
    uint8_t m_body[0x1a84];
    Panel_02(GuiManager* mgr);
};
struct Panel_03 : GuiPanel {
    uint8_t m_body[0x14dc];
    Panel_03(GuiManager* mgr);
};
struct Panel_04 : GuiPanel {
    uint8_t m_body[0x4080];
    Panel_04(GuiManager* mgr);
};
struct Panel_05 : GuiPanel {
    uint8_t m_body[0x5bdc];
    Panel_05(GuiManager* mgr);
};
struct Panel_06 : GuiPanel {
    uint8_t m_body[0x804];
    Panel_06(GuiManager* mgr);
};
struct Panel_07 : GuiPanel {
    uint8_t m_body[0x1cec];
    Panel_07(GuiManager* mgr);
};
struct Panel_08 : GuiPanel {
    uint8_t m_body[0x1fd8];
    Panel_08(GuiManager* mgr);
};
struct Panel_09 : GuiPanel {
    uint8_t m_body[0x1cf4];
    Panel_09(GuiManager* mgr);
};
struct Panel_10 : GuiPanel {
    uint8_t m_body[0x1edc];
    Panel_10(GuiManager* mgr);
};
struct Panel_11 : GuiPanel {
    uint8_t m_body[0x5514];
    Panel_11(GuiManager* mgr);
};
struct Panel_12 : GuiPanel {
    uint8_t m_body[0x4f18];
    Panel_12(GuiManager* mgr);
};
struct Panel_13 : GuiPanel {
    uint8_t m_body[0xe39c];
    Panel_13(GuiManager* mgr);
};
struct Panel_14 : GuiPanel {
    uint8_t m_body[0x29d8];
    Panel_14(GuiManager* mgr);
};
struct Panel_15 : GuiPanel {
    uint8_t m_body[0x248];
    Panel_15(GuiManager* mgr);
};
struct Panel_16 : GuiPanel {
    uint8_t m_body[0x244];
    Panel_16(GuiManager* mgr);
};
struct Panel_17 : GuiPanel {
    uint8_t m_body[0x5ac];
    Panel_17(GuiManager* mgr);
};
struct Panel_18 : GuiPanel {
    uint8_t m_body[0x9a8];
    Panel_18(GuiManager* mgr);
};
struct Panel_19 : GuiPanel {
    uint8_t m_body[0x634];
    Panel_19(GuiManager* mgr);
};
struct Panel_20 : GuiPanel {
    uint8_t m_body[0x1e14];
    Panel_20(GuiManager* mgr);
};
struct Panel_21 : GuiPanel {
    uint8_t m_body[0x121c];
    Panel_21(GuiManager* mgr);
};
struct Panel_22 : GuiPanel {
    uint8_t m_body[0xa48];
    Panel_22(GuiManager* mgr);
};
struct Panel_23 : GuiPanel {
    uint8_t m_body[0x25c];
    Panel_23(GuiManager* mgr);
};
struct Panel_24 : GuiPanel {
    uint8_t m_body[0x4b6c];
    Panel_24(GuiManager* mgr);
};
struct Panel_25 : GuiPanel {
    uint8_t m_body[0x4d10];
    Panel_25(GuiManager* mgr);
};
struct Panel_26 : GuiPanel {
    uint8_t m_body[0xc54];
    Panel_26(GuiManager* mgr);
};
struct Panel_27 : GuiPanel {
    uint8_t m_body[0x18c0];
    Panel_27(GuiManager* mgr);
};
struct Panel_28 : GuiPanel {
    uint8_t m_body[0x237c];
    Panel_28(GuiManager* mgr);
};
struct Panel_29 : GuiPanel {
    uint8_t m_body[0x23f4];
    Panel_29(GuiManager* mgr);
};
struct Panel_30 : GuiPanel {
    uint8_t m_body[0x2440];
    Panel_30(GuiManager* mgr);
};
struct Panel_31 : GuiPanel {
    uint8_t m_body[0x244];
    Panel_31(GuiManager* mgr);
};
struct Panel_32 : GuiPanel {
    uint8_t m_body[0x790];
    Panel_32(GuiManager* mgr);
};
struct Panel_33 : GuiPanel {
    uint8_t m_body[0x1d88];
    Panel_33(GuiManager* mgr);
};
struct Panel_34 : GuiPanel {
    uint8_t m_body[0x3ce4];
    Panel_34(GuiManager* mgr);
};
struct Panel_37 : GuiPanel {
    uint8_t m_body[0x7674];
    Panel_37(GuiManager* mgr);
};
struct Panel_38 : GuiPanel {
    uint8_t m_body[0xa08];
    Panel_38(GuiManager* mgr);
};
struct Panel_39 : GuiPanel {
    uint8_t m_body[0x54];
    Panel_39(GuiManager* mgr);
};
struct Panel_40 : GuiPanel {
    uint8_t m_body[0xc84];
    Panel_40(GuiManager* mgr);
};
struct Panel_41 : GuiPanel {
    uint8_t m_body[0x1068];
    Panel_41(GuiManager* mgr, int32_t flag);
};
struct Panel_42 : GuiPanel {
    uint8_t m_body[0x13a8];
    Panel_42(GuiManager* mgr);
};
struct Panel_43 : GuiPanel {
    uint8_t m_body[0x4bc];
    Panel_43(GuiManager* mgr);
};
struct Panel_44 : GuiPanel {
    uint8_t m_body[0x438];
    Panel_44(GuiManager* mgr);
};
struct Panel_45 : GuiPanel {
    uint8_t m_body[0x38a4];
    Panel_45(GuiManager* mgr, int32_t flag);
};
struct Panel_46 : GuiPanel {
    uint8_t m_body[0x44f0];
    Panel_46(GuiManager* mgr);
};
struct Panel_47 : GuiPanel {
    uint8_t m_body[0x470];
    Panel_47(GuiManager* mgr);
};
struct Panel_48 : GuiPanel {
    uint8_t m_body[0xf4];
    Panel_48(GuiManager* mgr);
};
struct Panel_49 : GuiPanel {
    uint8_t m_body[0x1c6c];
    Panel_49(GuiManager* mgr);
};
struct Panel_50 : GuiPanel {
    uint8_t m_body[0x434];
    Panel_50(GuiManager* mgr);
};
struct Panel_51 : GuiPanel {
    uint8_t m_body[0x814];
    Panel_51(GuiManager* mgr);
};
struct Panel_52 : GuiPanel {
    uint8_t m_body[0xa04];
    Panel_52(GuiManager* mgr);
};
struct Panel_53 : GuiPanel {
    uint8_t m_body[0xa04];
    Panel_53(GuiManager* mgr);
};
struct Panel_54 : GuiPanel {
    uint8_t m_body[0x818];
    Panel_54(GuiManager* mgr);
};
struct Panel_55 : GuiPanel {
    uint8_t m_body[0x19f0];
    Panel_55(GuiManager* mgr);
};
struct Panel_56 : GuiPanel {
    uint8_t m_body[0x3b80];
    Panel_56(GuiManager* mgr);
};
struct Panel_57 : GuiPanel {
    uint8_t m_body[0x3f8c];
    Panel_57(GuiManager* mgr);
};
struct Panel_58 : GuiPanel {
    uint8_t m_body[0x3e54];
    Panel_58(GuiManager* mgr);
};
struct Panel_59 : GuiPanel {
    uint8_t m_body[0xf60];
    Panel_59(GuiManager* mgr);
};
struct Panel_60 : GuiPanel {
    uint8_t m_body[0x70];
    Panel_60(GuiManager* mgr);
};
struct Panel_61 : GuiPanel {
    uint8_t m_body[0x70];
    Panel_61(GuiManager* mgr);
};
struct Panel_62 : GuiPanel {
    uint8_t m_body[0x2a7c];
    Panel_62(GuiManager* mgr);
};
struct Panel_63 : GuiPanel {
    uint8_t m_body[0x244];
    Panel_63(GuiManager* mgr);
};
struct Panel_64 : GuiPanel {
    uint8_t m_body[0x470];
    Panel_64(GuiManager* mgr);
};
struct Panel_65 : GuiPanel {
    uint8_t m_body[0x1408];
    Panel_65(GuiManager* mgr);
};
struct Panel_66 : GuiPanel {
    uint8_t m_body[0x1528];
    Panel_66(GuiManager* mgr);
};
struct Panel_67 : GuiPanel {
    uint8_t m_body[0x66fc];
    Panel_67(GuiManager* mgr);
};
struct Panel_68 : GuiPanel {
    uint8_t m_body[0x1d18];
    Panel_68(GuiManager* mgr);
};
struct Panel_69 : GuiPanel {
    uint8_t m_body[0x244];
    Panel_69(GuiManager* mgr);
};
struct Panel_70 : GuiPanel {
    uint8_t m_body[0x5fbc];
    Panel_70(GuiManager* mgr);
};
struct Panel_71 : GuiPanel {
    uint8_t m_body[0x2cf4];
    Panel_71(GuiManager* mgr);
};
struct Panel_72 : GuiPanel {
    uint8_t m_body[0x818];
    Panel_72(GuiManager* mgr);
};
struct Panel_73 : GuiPanel {
    uint8_t m_body[0x434];
    Panel_73(GuiManager* mgr);
};
struct Panel_74 : GuiPanel {
    uint8_t m_body[0x1420];
    Panel_74(GuiManager* mgr);
};
struct Panel_75 : GuiPanel {
    uint8_t m_body[0xfa8];
    Panel_75(GuiManager* mgr);
};
struct Panel_76 : GuiPanel {
    uint8_t m_body[0x415c];
    Panel_76(GuiManager* mgr);
};
struct Panel_77 : GuiPanel {
    uint8_t m_body[0x1004];
    Panel_77(GuiManager* mgr);
};
struct Panel_78 : GuiPanel {
    uint8_t m_body[0x29dc];
    Panel_78(GuiManager* mgr);
};
struct Panel_79 : GuiPanel {
    uint8_t m_body[0x254];
    Panel_79(GuiManager* mgr);
};
struct Panel_80 : GuiPanel {
    uint8_t m_body[0x2028];
    Panel_80(GuiManager* mgr);
};
struct Panel_81 : GuiPanel {
    uint8_t m_body[0xfc8];
    Panel_81(GuiManager* mgr);
};
struct Panel_82 : GuiPanel {
    uint8_t m_body[0x814];
    Panel_82(GuiManager* mgr);
};
struct Panel_83 : GuiPanel {
    uint8_t m_body[0xf54];
    Panel_83(GuiManager* mgr);
};
struct Panel_84 : GuiPanel {
    uint8_t m_body[0x474];
    Panel_84(GuiManager* mgr);
};
struct Panel_85 : GuiPanel {
    uint8_t m_body[0x7d0];
    Panel_85(GuiManager* mgr);
};

struct GuiManager {
    uint8_t pad_00[0x8c];
    GuiPanel** m_panels;

    void RegisterPanel(GuiPanel* panel, int32_t flagA, int32_t flagB);
    void NotifyMode(int32_t a, int32_t b);
    void sub_005653b0(int32_t panelId, int32_t arg2);
};

void GuiManager::sub_005653b0(int32_t panelId, int32_t arg2) {
    GuiPanel* existing = m_panels[panelId];
    if (existing != 0) {
        existing->m_flag74 = 0;
        return;
    }
    int32_t helpStrRef = 0;
    GuiRect rect;
    switch (panelId) {
    case 1:
    case 109:
        break;
    case 2:
        g_panelHelper.NotifyCreate();
        {
            int32_t flag = (arg2 != 0);
            m_panels[2] = new Panel_00(this, flag);
        }
        RegisterPanel(m_panels[2], 1, 1);
        m_panels[2]->SetActive(1);
        m_panels[2]->m_flag78 = 0;
        break;
    case 3:
        m_panels[3] = new Panel_01(this);
        RegisterPanel(m_panels[3], 0, 1);
        m_panels[3]->SetActive(1);
        break;
    case 4:
        m_panels[4] = new Panel_02(this);
        RegisterPanel(m_panels[4], 0, 1);
        break;
    case 8:
        m_panels[8] = new Panel_03(this);
        RegisterPanel(m_panels[8], 0, 1);
        {
            GuiPanel* p61 = m_panels[61];
            if (p61 != 0) {
                p61->m_flag78 = 0;
                m_panels[61]->VFunc3C(0);
            }
        }
        m_panels[8]->SetActive(1);
        break;
    case 5:
        m_panels[5] = new Panel_04(this);
        RegisterPanel(m_panels[5], 0, 1);
        break;
    case 6:
        m_panels[6] = new Panel_05(this);
        RegisterPanel(m_panels[6], 1, 1);
        m_panels[6]->m_flag78 = 0;
        break;
    case 7:
        m_panels[7] = new Panel_06(this);
        RegisterPanel(m_panels[7], 1, 1);
        m_panels[7]->SetActive(1);
        break;
    case 9:
        m_panels[9] = new Panel_07(this);
        RegisterPanel(m_panels[9], 1, 1);
        m_panels[9]->SetActive(1);
        break;
    case 10:
        m_panels[10] = new Panel_08(this);
        RegisterPanel(m_panels[10], 1, 1);
        m_panels[10]->SetActive(1);
        break;
    case 11:
        m_panels[11] = new Panel_09(this);
        RegisterPanel(m_panels[11], 1, 1);
        m_panels[11]->SetActive(1);
        break;
    case 12:
        m_panels[12] = new Panel_10(this);
        RegisterPanel(m_panels[12], 1, 1);
        m_panels[12]->SetActive(1);
        break;
    case 13:
        m_panels[13] = new Panel_11(this);
        RegisterPanel(m_panels[13], 1, 1);
        m_panels[13]->SetActive(1);
        break;
    case 14:
        m_panels[14] = new Panel_12(this);
        RegisterPanel(m_panels[14], 1, 1);
        m_panels[14]->SetActive(1);
        break;
    case 18:
        m_panels[18] = new Panel_13(this);
        RegisterPanel(m_panels[18], 1, 1);
        break;
    case 19:
        m_panels[19] = new Panel_14(this);
        RegisterPanel(m_panels[19], 0, 1);
        helpStrRef = 0x68f3;
        break;
    case 21:
        m_panels[21] = new Panel_15(this);
        RegisterPanel(m_panels[21], 1, 1);
        m_panels[21]->SetActive(1);
        break;
    case 66:
        m_panels[66] = new Panel_16(this);
        RegisterPanel(m_panels[66], 0, 1);
        break;
    case 22:
        m_panels[22] = new Panel_17(this);
        RegisterPanel(m_panels[22], 0, 1);
        break;
    case 23:
        m_panels[23] = new Panel_18(this);
        RegisterPanel(m_panels[23], 1, 1);
        break;
    case 24:
        m_panels[24] = new Panel_19(this);
        RegisterPanel(m_panels[24], 0, 1);
        break;
    case 25:
        m_panels[25] = new Panel_20(this);
        RegisterPanel(m_panels[25], 1, 1);
        m_panels[25]->SetActive(1);
        break;
    case 29:
        m_panels[29] = new Panel_21(this);
        RegisterPanel(m_panels[29], 0, 1);
        break;
    case 30:
        m_panels[30] = new Panel_22(this);
        RegisterPanel(m_panels[30], 0, 1);
        break;
    case 31:
        m_panels[31] = new Panel_23(this);
        RegisterPanel(m_panels[31], 0, 1);
        break;
    case 35:
        m_panels[35] = new Panel_24(this);
        RegisterPanel(m_panels[35], 0, 1);
        {
            PlayerState* ps = g_appEngine->m_subA0->GetPlayerState();
            if (ps->m_count958 > 0 && ps->m_flag588 == 0) {
                helpStrRef = 0x1e9a0;
            }
        }
        break;
    case 36:
        m_panels[36] = new Panel_25(this);
        RegisterPanel(m_panels[36], 1, 1);
        m_panels[36]->SetActive(1);
        m_panels[36]->SetSecondary(1);
        helpStrRef = 0x10a0b;
        break;
    case 37:
        m_panels[37] = new Panel_26(this);
        RegisterPanel(m_panels[37], 1, 1);
        break;
    case 39:
        m_panels[39] = new Panel_27(this);
        RegisterPanel(m_panels[39], 0, 1);
        break;
    case 43:
        m_panels[43] = new Panel_28(this);
        RegisterPanel(m_panels[43], 1, 1);
        break;
    case 44:
        {
            g_panelHelper.NotifyCreate();
            m_panels[44] = new Panel_29(this);
            RegisterPanel(m_panels[44], 1, 1);
            m_panels[44]->SetActive(1);
            NotifyMode(0, 1);
            LocalScopeGuard().Apply(0, 1);
            GuiPanel* p61 = m_panels[61];
            if (p61 != 0) {
                p61->VFunc3C(0);
            }
        }
        break;
    case 49:
        m_panels[49] = new Panel_30(this);
        RegisterPanel(m_panels[49], 0, 1);
        helpStrRef = 0x1a2a4;
        break;
    case 56:
        m_panels[56] = new Panel_31(this);
        RegisterPanel(m_panels[56], 0, 1);
        break;
    case 57:
        m_panels[57] = new Panel_32(this);
        RegisterPanel(m_panels[57], 0, 1);
        break;
    case 58:
        m_panels[58] = new Panel_33(this);
        RegisterPanel(m_panels[58], 0, 1);
        break;
    case 55:
        m_panels[55] = new Panel_34(this);
        RegisterPanel(m_panels[55], 0, 1);
        {
            PlayerState* ps = g_appEngine->m_subA0->GetPlayerState();
            if (ps != 0) {
                uint8_t mode = ps->m_mode9d4;
                if (mode != 0) {
                    switch (mode) {
                    case 0: case 1: helpStrRef = 0x11702; break;
                    case 2: helpStrRef = 0x1ca7a; break;
                    case 3: case 4: helpStrRef = 0x4c50; break;
                    }
                }
            }
        }
        break;
    case 59:
        m_panels[59] = new Panel_37(this);
        RegisterPanel(m_panels[59], 1, 1);
        break;
    case 61:
        m_panels[61] = new Panel_38(this);
        RegisterPanel(m_panels[61], 1, 1);
        m_panels[61]->SetActive(0);
        break;
    case 63:
        m_panels[63] = new Panel_39(this);
        RegisterPanel(m_panels[63], 1, 1);
        m_panels[63]->SetActive(1);
        break;
    case 64:
        g_panelHelper.NotifyCreate();
        m_panels[64] = new Panel_40(this);
        RegisterPanel(m_panels[64], 1, 1);
        m_panels[64]->SetActive(1);
        m_panels[64]->SetSecondary(1);
        break;
    case 65:
        g_panelHelper.NotifyCreate();
        {
            int32_t flag = (arg2 != 0);
            int32_t invFlag = (flag == 0);
            m_panels[65] = new Panel_41(this, flag);
            RegisterPanel(m_panels[65], 1, 1);
            m_panels[65]->SetMode(invFlag);
            m_panels[65]->SetActive(1);
        }
        break;
    case 67:
        m_panels[67] = new Panel_42(this);
        RegisterPanel(m_panels[67], 1, 1);
        m_panels[67]->SetActive(1);
        break;
    case 68:
        m_panels[68] = new Panel_43(this);
        rect.x = 0x0f;
        rect.y = 0x78;
        rect.w = 0x64;
        rect.h = 0x1f4;
        m_panels[68]->VFunc04(&rect);
        RegisterPanel(m_panels[68], 0, 1);
        break;
    case 69:
        m_panels[69] = new Panel_44(this);
        RegisterPanel(m_panels[69], 0, 1);
        m_panels[69]->SetActive(1);
        break;
    case 27:
        m_panels[27] = new Panel_45(this, 0);
        RegisterPanel(m_panels[27], 0, 1);
        m_panels[27]->SetActive(1);
        helpStrRef = 0xb335;
        break;
    case 70:
        m_panels[70] = new Panel_46(this);
        RegisterPanel(m_panels[70], 1, 1);
        m_panels[70]->SetActive(1);
        m_panels[70]->m_flag78 = 0;
        break;
    case 71:
        m_panels[71] = new Panel_47(this);
        RegisterPanel(m_panels[71], 0, 1);
        break;
    case 72:
        m_panels[72] = new Panel_48(this);
        RegisterPanel(m_panels[72], 0, 1);
        break;
    case 74:
        m_panels[74] = new Panel_49(this);
        RegisterPanel(m_panels[74], 1, 1);
        break;
    case 75:
        m_panels[75] = new Panel_50(this);
        RegisterPanel(m_panels[75], 0, 1);
        break;
    case 76:
        m_panels[76] = new Panel_51(this);
        RegisterPanel(m_panels[76], 0, 1);
        break;
    case 78:
        m_panels[78] = new Panel_52(this);
        RegisterPanel(m_panels[78], 1, 1);
        break;
    case 79:
        m_panels[79] = new Panel_53(this);
        RegisterPanel(m_panels[79], 0, 1);
        helpStrRef = 0x1a446;
        break;
    case 80:
        m_panels[80] = new Panel_54(this);
        RegisterPanel(m_panels[80], 1, 1);
        m_panels[80]->SetActive(1);
        break;
    case 81:
        m_panels[81] = new Panel_55(this);
        RegisterPanel(m_panels[81], 1, 1);
        m_panels[81]->SetActive(1);
        break;
    case 82:
        m_panels[82] = new Panel_56(this);
        RegisterPanel(m_panels[82], 1, 1);
        m_panels[82]->SetActive(1);
        break;
    case 48:
        g_panelHelper.NotifyCreate();
        m_panels[48] = new Panel_57(this);
        RegisterPanel(m_panels[48], 1, 1);
        m_panels[48]->SetActive(1);
        m_panels[48]->SetSecondary(1);
        break;
    case 83:
        m_panels[83] = new Panel_58(this);
        RegisterPanel(m_panels[83], 0, 1);
        break;
    case 84:
        m_panels[84] = new Panel_59(this);
        RegisterPanel(m_panels[84], 1, 1);
        break;
    case 85:
        m_panels[85] = new Panel_60(this);
        RegisterPanel(m_panels[85], 0, 1);
        break;
    case 86:
        m_panels[85] = new Panel_61(this);
        RegisterPanel(m_panels[85], 1, 1);
        break;
    case 87:
        m_panels[87] = new Panel_62(this);
        m_panels[87]->SetActive(1);
        RegisterPanel(m_panels[87], 0, 1);
        break;
    case 88:
        m_panels[88] = new Panel_63(this);
        RegisterPanel(m_panels[88], 0, 1);
        break;
    case 89:
        m_panels[89] = new Panel_64(this);
        RegisterPanel(m_panels[89], 0, 1);
        break;
    case 90:
        m_panels[90] = new Panel_65(this);
        RegisterPanel(m_panels[90], 0, 1);
        break;
    case 26:
        m_panels[26] = new Panel_66(this);
        RegisterPanel(m_panels[26], 1, 1);
        break;
    case 91:
        m_panels[91] = new Panel_67(this);
        RegisterPanel(m_panels[91], 1, 1);
        break;
    case 105:
        m_panels[105] = new Panel_68(this);
        RegisterPanel(m_panels[105], 1, 1);
        m_panels[105]->SetActive(1);
        break;
    case 106:
        m_panels[106] = new Panel_69(this);
        RegisterPanel(m_panels[106], 0, 1);
        break;
    case 107:
        m_panels[107] = new Panel_70(this);
        RegisterPanel(m_panels[107], 1, 1);
        break;
    case 108:
        m_panels[108] = new Panel_71(this);
        RegisterPanel(m_panels[108], 1, 1);
        break;
    case 92:
        m_panels[92] = new Panel_72(this);
        RegisterPanel(m_panels[92], 0, 1);
        break;
    case 93:
        m_panels[93] = new Panel_73(this);
        RegisterPanel(m_panels[93], 0, 1);
        break;
    case 94:
        m_panels[94] = new Panel_74(this);
        RegisterPanel(m_panels[94], 1, 1);
        break;
    case 95:
        m_panels[95] = new Panel_75(this);
        RegisterPanel(m_panels[95], 0, 1);
        break;
    case 96:
        m_panels[96] = new Panel_76(this);
        RegisterPanel(m_panels[96], 1, 1);
        break;
    case 97:
        m_panels[97] = new Panel_77(this);
        RegisterPanel(m_panels[97], 1, 1);
        break;
    case 98:
        m_panels[98] = new Panel_78(this);
        RegisterPanel(m_panels[98], 1, 1);
        break;
    case 99:
        m_panels[99] = new Panel_79(this);
        RegisterPanel(m_panels[99], 1, 1);
        break;
    case 100:
        m_panels[100] = new Panel_80(this);
        RegisterPanel(m_panels[100], 1, 1);
        break;
    case 33:
        m_panels[33] = new Panel_81(this);
        RegisterPanel(m_panels[33], 0, 1);
        break;
    case 101:
        m_panels[101] = new Panel_82(this);
        RegisterPanel(m_panels[101], 0, 1);
        break;
    case 102:
        m_panels[102] = new Panel_83(this);
        RegisterPanel(m_panels[102], 1, 1);
        break;
    case 103:
        m_panels[103] = new Panel_84(this);
        RegisterPanel(m_panels[103], 1, 1);
        break;
    case 104:
        m_panels[104] = new Panel_85(this);
        RegisterPanel(m_panels[104], 1, 1);
        break;
    default:
        g_appEngine->m_logger->LogError(0x1930, "GuiManager.cpp", "Unknown panel ID");
        break;
    }
    if (panelId != 0x6d) {
        GuiPanel* created = m_panels[panelId];
        if (created != 0 && g_appEngine->m_subB8->m_helpEnabled != 0) {
            created->m_helpStrRef = helpStrRef;
            m_panels[panelId]->VFunc28();
        }
    }
}

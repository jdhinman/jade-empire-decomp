// Function: je_crt_004f0390
// Address:  0x004f0390 (931 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:16:25.719Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f0390
/*
 * Notes:
 * CCreature::CCreature() is the default constructor for Jade Empire's primary creature/character entity class (vtable 0x6f2d48, derived from CActor / base object at +0x000..+0x7E7, total initialized span through +0x12EC).
 * 
 * Construction & Member Layout:
 * - Invokes base CActor::CActor() (0x4c5e20, EH state 0) and installs CCreature's vtable.
 * - Initializes 16 exception-unwound subobjects (EH states 0..15): target record at +0x7F4 (CExoString + m_nField0C=-1, m_nField10=1), equipment inventory at +0x810 (size 0x144), tag/name CExoStrings at +0x964, +0x9DC, +0x9E8, +0x9F4, combat stats block at +0x998 (size 0x44), two CExoArrayList containers at +0xA10 and +0xA1C, a 13-element CCombatStyleSlot array at +0xA28..+0x1143 (stride 0x8C, constructed via __ehvec_ctor), CExoLinkedList at +0x1148 (tail/head/count zeroed), action queue at +0x1184 (size 0x40), combat state tracker at +0x11E8 (containing three CExoArrayList members at +0x11F0, +0x11FC, +0x1208), and sound set at +0x127C.
 * - Sets default invalid IDs at +0x7E8 and +0x1234 (0xFFFFFFFF), clears actor position vector at +0x4B8 to (0,0,0), assigns empty strings to +0x9DC/+0x9E8, calls InitSubObjects() (0x4d8120) and InitDefaultStyles() (0x4ebbf0), and sets behavior component type to 4 via virtual slot +0x7C if non-null.
 * - Initializes sentinel timers (-1.0f at +0x1218 and +0x12EC), invalid byte indices (0xFF at +0x1144 and +0x1174), and resets combat/tracking vectors and flags (+0x1254..+0x12E4, +0x97C..+0x98C).
 * 
 * Compiler Codegen Notes:
 * - CExoArrayList<T>(int nInitialSize = 0) with conditional Allocate(nInitialSize) produces MSVC 7.1 EH states 12 and 13 inside the inlined CCombatStateTracker constructor and reserves the 4-byte [ebp-0x20] subobject this-pointer slot (sub esp, 0x14) while constant-folding away the zero-capacity branch.
 * - Unrolling the 6-float reset loop over +0x1254..+0x1268 reproduces the exact store scheduling of +0x1214, +0x1218, +0x1144, and +0x1174 prior to the trailing zero stores and epilogue pop edi.
 */

#include "je_common.h"

struct CZeroVec3 {
    float x, y, z;
    CZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nInvalidTargetId;

struct CExoStringFull {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoStringFull();
    ~CExoStringFull();
    CExoStringFull& operator=(const char* pText);
};

template <class T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElement;

    void Allocate(int nSize);

    CExoArrayList(int nInitialSize = 0) {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElement = 0;
        if (nInitialSize > 0) {
            Allocate(nInitialSize);
        }
    }
    ~CExoArrayList();
};

template <class T>
struct CExoLinkedList {
    void* m_pHead;
    void* m_pTail;
    int m_nCount;

    CExoLinkedList() {
        m_pTail = 0;
        m_pHead = 0;
        m_nCount = 0;
    }
    ~CExoLinkedList();
};

struct CBehaviorComponent {
    int m_nOwner;
    int m_nType;
};

struct CActor {
    int m_pad04[0x12D]; // 0x04..0x4B7 (vptr at 0x00)
    Vector3 m_vPos4B8;  // 0x4B8..0x4C3
    int m_pad4C4[0xC9]; // 0x4C4..0x7E7 (total 0x7E8)

    CActor();
    virtual ~CActor();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual CBehaviorComponent* GetBehaviorComponent(); // 0x7C
};

struct CTargetRecord {
    CExoStringFull m_sTargetTag; // 0x00..0x0B
    int m_nField0C;              // 0x0C
    int m_nField10;              // 0x10
    int m_nField14;              // 0x14
    int m_nField18;              // 0x18 (size 0x1C -> 0x7F4 + 0x1C = 0x810)

    CTargetRecord() : m_nField0C(-1), m_nField10(1) {}
    ~CTargetRecord();
};

struct CEquipmentInventory {
    int m_pad00[0x51]; // 0x810..0x953 (size 0x144)
    CEquipmentInventory();
};

struct CCombatStats {
    int m_pad00[0x11]; // 0x998..0x9DB (size 0x44)
    CCombatStats();
    ~CCombatStats();
};

struct CCombatStyleSlot {
    int m_pad00[0x23]; // size 0x8C
    CCombatStyleSlot();
    ~CCombatStyleSlot();
};

struct CActionQueue {
    int m_pad00[0x10]; // 0x1184..0x11C3 (size 0x40)
    CActionQueue();
    ~CActionQueue();
};

struct CCombatStateTracker {
    int m_nField00;                 // 0x00 (0x11E8)
    int m_nField04;                 // 0x04 (0x11EC)
    CExoArrayList<int> m_aList08;   // 0x08 (0x11F0)
    CExoArrayList<int> m_aList14;   // 0x14 (0x11FC)
    CExoArrayList<int> m_aList20;   // 0x20 (0x1208)

    CCombatStateTracker() : m_nField00(0) {}
    ~CCombatStateTracker();
};

struct CSoundSet {
    int m_pad00[0x17]; // 0x127C..0x12D7 (size 0x5C)
    CSoundSet();
    ~CSoundSet();
};

struct CCreature : public CActor {
    uint32_t m_nObjectId7E8;              // 0x7E8
    int m_nField7EC;                      // 0x7EC
    int m_nField7F0;                      // 0x7F0
    CTargetRecord m_targetRecord;         // 0x7F4..0x80F
    CEquipmentInventory m_inventory;      // 0x810..0x953
    int m_nField954;                      // 0x954
    int m_pad958[2];                      // 0x958..0x95F
    int m_nField960;                      // 0x960
    CExoStringFull m_sField964;           // 0x964..0x96F
    int m_nField970;                      // 0x970
    int m_nField974;                      // 0x974
    int m_nField978;                      // 0x978
    int m_nField97C;                      // 0x97C
    int m_nField980;                      // 0x980
    int m_nField984;                      // 0x984
    int m_nField988;                      // 0x988
    int m_nField98C;                      // 0x98C
    int m_nField990;                      // 0x990
    int m_nField994;                      // 0x994
    CCombatStats m_combatStats;           // 0x998..0x9DB
    CExoStringFull m_sName9DC;            // 0x9DC..0x9E7
    CExoStringFull m_sName9E8;            // 0x9E8..0x9F3
    CExoStringFull m_sName9F4;            // 0x9F4..0x9FF
    int m_nFieldA00;                      // 0xA00
    int m_nFieldA04;                      // 0xA04
    int m_padA08[2];                      // 0xA08..0xA0F
    CExoArrayList<int> m_aListA10;        // 0xA10..0xA1B
    CExoArrayList<int> m_aListA1C;        // 0xA1C..0xA27
    CCombatStyleSlot m_aStyleSlots[13];   // 0xA28..0x1143
    unsigned char m_bField1144;           // 0x1144
    unsigned char m_pad1145[3];           // 0x1145..0x1147
    CExoLinkedList<int> m_list1148;       // 0x1148..0x1153
    int m_pad1154;                        // 0x1154
    int m_nField1158;                     // 0x1158
    int m_nField115C;                     // 0x115C
    int m_nField1160;                     // 0x1160
    int m_nField1164;                     // 0x1164
    int m_nField1168;                     // 0x1168
    int m_nField116C;                     // 0x116C
    int m_pad1170;                        // 0x1170
    unsigned char m_bField1174;           // 0x1174
    unsigned char m_pad1175[3];           // 0x1175..0x1177
    int m_pad1178;                        // 0x1178
    int m_nField117C;                     // 0x117C
    int m_nField1180;                     // 0x1180
    CActionQueue m_actionQueue;           // 0x1184..0x11C3
    int m_nField11C4;                     // 0x11C4
    int m_nField11C8;                     // 0x11C8
    int m_nField11CC;                     // 0x11CC
    int m_nField11D0;                     // 0x11D0
    int m_nField11D4;                     // 0x11D4
    int m_nField11D8;                     // 0x11D8
    int m_nField11DC;                     // 0x11DC
    int m_nField11E0;                     // 0x11E0
    int m_pad11E4;                        // 0x11E4
    CCombatStateTracker m_stateTracker;   // 0x11E8..0x1213
    int m_nField1214;                     // 0x1214
    float m_fField1218;                   // 0x1218
    int m_nField121C;                     // 0x121C
    int m_nField1220;                     // 0x1220
    int m_nField1224;                     // 0x1224
    int m_pad1228[2];                     // 0x1228..0x122F
    int m_nField1230;                     // 0x1230
    uint32_t m_nTargetId1234;             // 0x1234
    int m_nField1238;                     // 0x1238
    int m_nField123C;                     // 0x123C
    int m_nField1240;                     // 0x1240
    int m_nField1244;                     // 0x1244
    int m_nField1248;                     // 0x1248
    int m_nField124C;                     // 0x124C
    int m_nField1250;                     // 0x1250
    CZeroVec3 m_vField1254;               // 0x1254..0x125F
    CZeroVec3 m_vField1260;               // 0x1260..0x126B
    int m_nField126C;                     // 0x126C
    int m_nField1270;                     // 0x1270
    int m_nField1274;                     // 0x1274
    int m_nField1278;                     // 0x1278
    CSoundSet m_soundSet;                 // 0x127C..0x12D7
    int m_nField12D8;                     // 0x12D8
    int m_nField12DC;                     // 0x12DC
    int m_nField12E0;                     // 0x12E0
    int m_nField12E4;                     // 0x12E4
    int m_pad12E8;                        // 0x12E8
    float m_fField12EC;                   // 0x12EC

    void InitSubObjects();
    void InitDefaultStyles();
    CCreature();
};

CCreature::CCreature()
    : m_nObjectId7E8(g_nInvalidObjectId),
      m_nField978(-1),
      m_nField11C8(0),
      m_nField11CC(0),
      m_nField11D0(0),
      m_nField11D4(0),
      m_nField11D8(0),
      m_nField11DC(0),
      m_nField11E0(0),
      m_nField1220(0),
      m_nField1224(0),
      m_nTargetId1234(g_nInvalidObjectId)
{
    InitSubObjects();

    m_nField7EC = 0;
    m_nField7F0 = 0;
    m_nField970 = 0;
    m_sName9DC = "";
    m_sName9E8 = "";

    m_nTargetId1234 = g_nInvalidTargetId;
    m_nField1238 = 0;
    m_nField1240 = 0;
    m_nField123C = 0;
    m_nField954 = 0;
    Vector3 vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    m_vPos4B8 = vZero;

    m_nField1180 = 0;
    m_nField974 = 1;
    m_nField960 = 0;
    m_nField1248 = 0;
    m_nField117C = 0;
    m_nField124C = -1;
    m_nField1250 = 8;

    m_nField994 = 0;
    m_nField990 = 0;
    m_nFieldA00 = 0;
    m_nFieldA04 = 0;
    m_nField11C4 = 0;
    m_nField1158 = 0;
    m_nField115C = 0;
    m_nField1160 = 0;
    m_nField1164 = 0;
    m_nField1168 = 0;
    m_nField116C = 0;

    InitDefaultStyles();

    CActor* pBase = this;
    if (pBase->GetBehaviorComponent()) {
        pBase->GetBehaviorComponent()->m_nType = 4;
    }

    m_nField1214 = -1;
    m_nField121C = 0;
    m_nField1230 = 0;
    m_fField1218 = -1.0f;
    m_bField1144 = (unsigned char)-1;
    m_bField1174 = (unsigned char)-1;
    float* pVec = &m_vField1254.x;
    for (int j = 0; j < 6; j++) pVec[j] = 0.0f;
    m_nField126C = 0;
    m_nField1270 = 0;
    m_nField1244 = 0;
    m_nField1274 = 0;
    m_nField1278 = 0;
    m_nField12DC = 0;
    m_nField12E0 = 0;
    m_nField12E4 = 0;
    m_nField97C = 0;
    m_nField98C = 0;
    m_nField988 = 0;
    m_nField984 = 0;
    m_nField980 = 0;
    m_nField12D8 = -1;
    m_fField12EC = -1.0f;
}

// Function: je_anim_004aab60
// Address:  0x004aab60 (900 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:25:01.859Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aab60
/*
 * Notes:
 * CGameActor::CGameActor (default constructor, 900 bytes) initializes a derived gameplay actor object on top of the CGameObject base class, setting up its animation/combat/inventory/script/effect/pathing/appearance/variable sub-objects, invalid object IDs, localized strings, target list container, and action component state.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CGameActor*`, at least `0x5A4` bytes): inherits `CGameObject` (`0x000..0x03F`, vtable at `+0x00`, `GetActionComponent()` virtual slot `+0x7C`).
 * - Embedded sub-objects constructed with exception unwinding states `0..12`: `CAnimStateData` (`+0x040`), `CCombatStats` (`+0x068`), `CInventoryRef` (`+0x1C8`), `CScriptEventTable` (`+0x1D8`), `CEffectTracker` (`+0x220`, `+0x458`), `CPathingData` (`+0x234`), `CAppearanceData` (`+0x2A0`), three `CResRef`s (`+0x3D0`, `+0x3FC`, `+0x40C`), two `CLocString`s (`+0x440`, `+0x4E8`), `CExoString m_sTag` (`+0x480`), and two `CVarTable`s (`+0x48C`, `+0x53C`).
 * - Object ID handles initialized from the global `g_nInvalidObjectId` (`0xFFFFFFFF`): `m_oidArea` (`+0x3C4`), `m_oidTarget1..4` (`+0x41C..+0x428`), and `m_oidOwner1..3` (`+0x474..+0x47C`).
 * - Heap-allocated `CTargetList* m_pTargetHead` (`+0x4FC`, 16-byte array/owner container) alongside `m_bFlag514` (`+0x514`), `m_fScale518` (`+0x518`, `-1.0f`), `CPositionTriplet m_vOffset520` (`+0x520..+0x528`), and `m_fWeight59C` (`+0x59C`, `1.0f`).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs the `CGameObject` base, installs the `CGameActor` vtable, and constructs all embedded sub-objects and localized strings in member-declaration order.
 * 2. Calls `CGameObject::BindComponents()` to wire component back-pointers, resets scalar flags/counters and object ID handles, and allocates `new CTargetList(CObjectId(g_nInvalidObjectId))` at `+0x4FC`.
 * 3. Checks `GetActionComponent()` via virtual dispatch (`+0x7C`) and sets its active flag (`+0x04`) to `1` if present.
 * 4. Resets `m_vOffset520.Set(0, 0, 0)`, clears `m_sDescription` with `SetCustomString("")`, initializes final float/int fields, and returns `this`.
 * 
 * Compiler Codegen Notes:
 * - 15 SEH unwind states (`0..14`) under MSVC 7.1 `/O2 /G7 /EHsc`, including state 13 (`operator delete` at `ebp-0x24`) retained after constant-folding `CTargetList`'s optional initial-capacity allocation, and state 14 for the temporary `CExoString("")` at `ebp-0x18`.
 */

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* pText);
    ~CExoString();

    CExoString& operator=(const CExoString& other);
};

struct CResRef {
    char m_resRef[16];

    CResRef();
};

extern uint32_t g_nInvalidObjectId;

struct CObjectId {
    uint32_t m_nId;

    CObjectId() {}
    CObjectId(uint32_t nId) {
        m_nId = nId;
    }
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
    CObjectId& operator=(uint32_t nId) {
        m_nId = nId;
        return *this;
    }
};

struct CLocString {
    CExoString m_sText; // 0x00..0x0B
    int m_nStrRef;      // 0x0C
    int m_bCustom;      // 0x10

    CLocString() {
        m_nStrRef = -1;
        m_bCustom = 1;
    }
    ~CLocString();

    void SetCustomString(const CExoString& sText) {
        m_nStrRef = -1;
        m_sText = sText;
    }
};

struct CAnimStateData {
    int m_nPad[10]; // 0x28 bytes (0x040..0x067)

    CAnimStateData();
};

struct CCombatStats {
    int m_nPad[88]; // 0x160 bytes (0x068..0x1C7)

    CCombatStats();
    ~CCombatStats();
};

struct CInventoryRef {
    int m_nPad[4]; // 0x10 bytes (0x1C8..0x1D7)

    CInventoryRef();
    ~CInventoryRef();
};

struct CScriptEventTable {
    int m_nPad[18]; // 0x48 bytes (0x1D8..0x21F)

    CScriptEventTable();
    ~CScriptEventTable();
};

struct CEffectTracker {
    int m_nPad[5]; // 0x14 bytes (0x220..0x233, 0x458..0x46B)

    CEffectTracker();
    ~CEffectTracker();
};

struct CPathingData {
    int m_nPad[22]; // 0x58 bytes (0x234..0x28B)

    CPathingData();
    ~CPathingData();
};

struct CAppearanceData {
    int m_nPad[72]; // 0x120 bytes (0x2A0..0x3BF)

    CAppearanceData();
    ~CAppearanceData();
};

struct CVarTable {
    int m_nPad[23]; // 0x5C bytes (0x48C..0x4E7, 0x53C..0x597)

    CVarTable();
    ~CVarTable();
};

struct CPositionTriplet {
    int m_nX;
    int m_nY;
    int m_nZ;

    CPositionTriplet() {
        m_nX = 0;
        m_nY = 0;
        m_nZ = 0;
    }
    void Set(int x, int y, int z) {
        m_nX = x;
        m_nY = y;
        m_nZ = z;
    }
};

struct CTargetList {
    void* m_pElements;
    int m_nCount;
    int m_nCapacity;
    CObjectId m_oidTarget;

    void Allocate(int nCapacity);

    CTargetList(const CObjectId& oid, int nInitialCapacity = 0) {
        m_pElements = 0;
        m_nCount = 0;
        m_nCapacity = 0;
        if (nInitialCapacity > 0) {
            Allocate(nInitialCapacity);
        }
        m_oidTarget = oid;
    }
};

struct CActionComponent {
    void* m_pOwner;
    int m_nActiveFlag;
};

struct CGameObject {
    int m_nBasePad[15]; // 0x04..0x3F (with vptr at 0x00 = 0x40 bytes)

    CGameObject();
    virtual ~CGameObject();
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
    virtual CActionComponent* GetActionComponent(); // 0x7C

    void BindComponents();
    void InitActionFlag() {
        if (GetActionComponent()) {
            GetActionComponent()->m_nActiveFlag = 1;
        }
    }
};

struct CGameActor : public CGameObject {
    CAnimStateData m_animState;        // 0x040..0x067
    CCombatStats m_combatStats;        // 0x068..0x1C7
    CInventoryRef m_inventoryRef;      // 0x1C8..0x1D7
    CScriptEventTable m_scriptEvents;  // 0x1D8..0x21F
    CEffectTracker m_activeEffects;    // 0x220..0x233
    CPathingData m_pathingData;        // 0x234..0x28B
    int m_nField28C;                   // 0x28C
    int m_nField290;                   // 0x290
    int m_nField294;                   // 0x294
    int m_nField298;                   // 0x298
    int m_nPad29C;                     // 0x29C
    CAppearanceData m_appearance;      // 0x2A0..0x3BF
    int m_nField3C0;                   // 0x3C0
    CObjectId m_oidArea;               // 0x3C4
    int m_nPad3C8;                     // 0x3C8
    int m_nField3CC;                   // 0x3CC
    CResRef m_resRef3D0;               // 0x3D0..0x3DF
    int m_nField3E0;                   // 0x3E0
    int m_nField3E4;                   // 0x3E4
    int m_nField3E8;                   // 0x3E8
    int m_nPad3EC;                     // 0x3EC
    int m_nField3F0;                   // 0x3F0
    int m_nField3F4;                   // 0x3F4
    int m_nField3F8;                   // 0x3F8
    CResRef m_resRef3FC;               // 0x3FC..0x40B
    CResRef m_resRef40C;               // 0x40C..0x41B
    CObjectId m_oidTarget1;            // 0x41C
    CObjectId m_oidTarget2;            // 0x420
    CObjectId m_oidTarget3;            // 0x424
    CObjectId m_oidTarget4;            // 0x428
    int m_nField42C;                   // 0x42C
    int m_nField430;                   // 0x430
    int m_nField434;                   // 0x434
    int m_nField438;                   // 0x438
    int m_nField43C;                   // 0x43C
    CLocString m_sDisplayName;         // 0x440..0x453
    int m_nField454;                   // 0x454
    CEffectTracker m_passiveEffects;   // 0x458..0x46B
    int m_nField46C;                   // 0x46C
    int m_nField470;                   // 0x470
    CObjectId m_oidOwner1;             // 0x474
    CObjectId m_oidOwner2;             // 0x478
    CObjectId m_oidOwner3;             // 0x47C
    CExoString m_sTag;                 // 0x480..0x48B
    CVarTable m_varTable1;             // 0x48C..0x4E7
    CLocString m_sDescription;         // 0x4E8..0x4FB
    CTargetList* m_pTargetHead;        // 0x4FC
    int m_nField500;                   // 0x500
    int m_nField504;                   // 0x504
    int m_nPad508[3];                  // 0x508..0x513
    unsigned char m_bFlag514;          // 0x514
    unsigned char m_pad515[3];         // 0x515..0x517
    float m_fScale518;                 // 0x518
    int m_nField51C;                   // 0x51C
    CPositionTriplet m_vOffset520;     // 0x520..0x52B
    int m_nField52C;                   // 0x52C
    int m_nField530;                   // 0x530
    int m_nField534;                   // 0x534
    int m_nPad538;                     // 0x538
    CVarTable m_varTable2;             // 0x53C..0x597
    int m_nField598;                   // 0x598
    float m_fWeight59C;                // 0x59C
    int m_nField5A0;                   // 0x5A0

    CGameActor();
};

CGameActor::CGameActor()
:
    m_oidArea(g_nInvalidObjectId),
    m_oidTarget1(g_nInvalidObjectId),
    m_oidTarget2(g_nInvalidObjectId),
    m_oidTarget3(g_nInvalidObjectId),
    m_oidTarget4(g_nInvalidObjectId),
    m_oidOwner1(g_nInvalidObjectId),
    m_oidOwner2(g_nInvalidObjectId),
    m_oidOwner3(g_nInvalidObjectId)
{
    BindComponents();
    m_nField290 = 0;
    m_nField294 = 0;
    m_nField298 = 0;
    m_nField3C0 = 0;
    m_nField3CC = 0;
    m_nField28C = 0;
    m_oidTarget1 = g_nInvalidObjectId;
    m_oidTarget2 = g_nInvalidObjectId;
    m_oidTarget3 = g_nInvalidObjectId;
    m_oidTarget4 = g_nInvalidObjectId;
    m_nField470 = 0;
    m_nField42C = 1;
    m_oidArea = g_nInvalidObjectId;
    m_nField430 = 0;
    m_nField434 = -1;
    m_nField438 = 0;
    m_nField46C = 0;
    m_oidOwner1 = g_nInvalidObjectId;
    m_oidOwner2 = g_nInvalidObjectId;
    m_oidOwner3 = g_nInvalidObjectId;
    m_nField3E0 = 0;
    m_nField43C = 1;
    m_nField3F0 = 0;
    m_nField3F4 = 0;
    m_nField3F8 = -1;
    m_nField500 = 0;
    m_nField504 = 0;
    m_pTargetHead = new CTargetList(CObjectId(g_nInvalidObjectId));
    m_nField454 = 0;
    m_bFlag514 = 0;
    m_fScale518 = -1.0f;

    InitActionFlag();

    m_nField51C = 0;
    m_nField52C = 1;
    m_vOffset520.Set(0, 0, 0);
    m_nField530 = 0;
    m_nField534 = 0;
    m_sDescription.SetCustomString("");
    m_nField598 = 0;
    m_nField5A0 = 0;
    m_nField3E8 = -1;
    m_nField3E4 = 0;
    m_fWeight59C = 1.0f;
}

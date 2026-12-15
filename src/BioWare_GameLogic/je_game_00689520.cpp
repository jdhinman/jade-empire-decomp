// Function: je_game_00689520
// Address:  0x00689520 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:14:41.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689520
/*
 * Notes:
 * CSoundEmitterObject::CSoundEmitterObject (0x00689520, __thiscall, 0 stack args) is the default constructor for a game-logic audio emitter object derived from a 0x118-byte base class (constructed via 0x00686240) with vtable 0x007137D0.
 * 
 * Member Layout & Subobjects:
 * - +0x000..+0x117: CSoundObjectBase (base class with virtual destructor; EH state 0).
 * - +0x118..+0x12F: CResSoundHolder (CResRef at +0x118 via 0x00654D20, plus two zeroed fields at +0x128 and +0x12C; trivial destructor).
 * - +0x170..+0x17B: CExoArrayListSimple (zeroed m_pElements/m_nNum/m_nArraySize with non-trivial destructor; advances EH state to 1).
 * - +0x17C..+0x187: CVector3Zero (three zeroed 32-bit fields; trivial destructor).
 * - +0x18C..+0x19B: CResRef m_resFallback (constructed via 0x00654D20; trivial destructor).
 * - +0x1A8..+0x1B3 and +0x1B4..+0x1BF: two 12-byte CExoString track names (0x00653480; EH states 2 and 3).
 * - +0x1C0..+0x21B and +0x21C..+0x277: two 0x5C-byte CAudioStreamChannel members (0x006763C0; EH state 4).
 * 
 * Body & Codegen:
 * After member initialization, calls Reset() (0x006889C0) to set default sentinel/gain values (-1, 0, 1.0f). Marking Reset() throw() matches MSVC 7.1 (/O2 /EHsc) omitting an EH state 5 transition before the final call.
 */

class CResRef {
public:
    char m_resRef[16];
    CResRef();
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nLanguageId;

    CExoString();
    ~CExoString();
};

class CResSoundHolder {
public:
    CResRef m_resRef;
    uint32_t m_pResource;
    uint32_t m_bLoaded;

    CResSoundHolder() : m_pResource(0), m_bLoaded(0) {}
};

class CExoArrayListSimple {
public:
    uint32_t m_pElements;
    uint32_t m_nNum;
    uint32_t m_nArraySize;

    CExoArrayListSimple() : m_pElements(0), m_nNum(0), m_nArraySize(0) {}
    ~CExoArrayListSimple();
};

class CVector3Zero {
public:
    uint32_t x;
    uint32_t y;
    uint32_t z;

    CVector3Zero() : x(0), y(0), z(0) {}
};

class CAudioStreamChannel {
public:
    uint8_t m_data[0x5c];

    CAudioStreamChannel();
    ~CAudioStreamChannel();
};

class CSoundObjectBase {
public:
    uint8_t m_baseData[0x114];

    CSoundObjectBase();
    virtual ~CSoundObjectBase();
};

class CSoundEmitterObject : public CSoundObjectBase {
public:
    CResSoundHolder m_resSound;
    uint8_t m_pad130[0x40];
    CExoArrayListSimple m_activeList;
    CVector3Zero m_vPositionOffset;
    uint32_t m_nReserved188;
    CResRef m_resFallback;
    uint8_t m_pad19c[0x0c];
    CExoString m_sPrimaryTrack;
    CExoString m_sSecondaryTrack;
    CAudioStreamChannel m_primaryChannel;
    CAudioStreamChannel m_secondaryChannel;

    CSoundEmitterObject();
    void Reset() throw();
};

CSoundEmitterObject::CSoundEmitterObject() {
    Reset();
}

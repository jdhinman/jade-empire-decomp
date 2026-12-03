// Function: je_game_004b6a00
// Address:  0x004b6a00 (224 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:04:04.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6a00
/*
 * Notes:
 * CGameEntity::StartEffectChannel activates an entity-attached effect or audio channel identified by ID 0x1f50 (8016). It sets the entity state flag at offset +0x71c (m_bFlag71C) to 1 and queries virtual slot +0x84 (GetChannel(0x1f50)) to check IsActive(). If the channel is not already active, it constructs two 12-byte CExoString descriptors on the stack across EH states 0 and 1, builds a unit-Z CVector(0.0f, 0.0f, 1.0f) temporary, and invokes GetChannel(0x1f50)->Play(0, 0, 0, 0, -1, s2, s1, vUp) before unwinding both strings. Modders hooking channel 0x1f50 playback or adjusting the effect orientation vector can intercept Play or modify the unit-Z vector here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

struct CVector {
    float x, y, z;
    CVector(float a, float b, float c) : x(a), y(b), z(c) {}
};

class CAudioChannel {
public:
    int32_t IsActive();
    void Play(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, const CExoString& s2, const CExoString& s1, const CVector& v);
};

class CGameEntity {
public:
    uint8_t m_pad04[0x718];
    int32_t m_bFlag71C;

    virtual void V0();  virtual void V1();  virtual void V2();  virtual void V3();
    virtual void V4();  virtual void V5();  virtual void V6();  virtual void V7();
    virtual void V8();  virtual void V9();  virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32();
    virtual CAudioChannel* GetChannel(int32_t nChannelId);

    void StartEffectChannel();
};

void CGameEntity::StartEffectChannel() {
    m_bFlag71C = 1;
    if (!GetChannel(0x1f50)->IsActive()) {
        CExoString s1("a");
        CExoString s2("b");
        GetChannel(0x1f50)->Play(0, 0, 0, 0, -1, s2, s1, CVector(0.0f, 0.0f, 1.0f));
    }
}

// Function: je_crt_004b03e0
// Address:  0x004b03e0 (6092 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-17T16:13:46.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b03e0
/*
 * Notes:
 * Area-config INI loader for one named section. The section name comes from the object name provider at +0x20. Missing section returns immediately. Keys k01 through k29 fill the area record: paired floats, RGB-style triples, a quaternion-like k09 stored as xyz plus a separate w, bools parsed with AsInt()!=0 (k07 at +0x74 and k12 at +0x94), and resource refs. k10 and k48 copy through a temporary IniResRef so the assignment is a 16-byte member copy; k15 and k16 assign the ref directly. k11 defaults the scalar at +0x168 to 1.0 when the key is absent. k26 stores the parsed pair swapped.
 * 
 * k30 builds the camera spline. It allocates the 0x2C path object unconditionally, then the 0x1C4 spline only when k30 is present. Each cpN entry is nine floats: position, in-tangent, out-tangent. Both tangents are translated by the position before use. The segment call for point i>0 receives the previous position, the previous out-tangent (saved before this point overwrites it), the translated in-tangent, and the current position. A short parse logs line 0xa56 and skips the segment. k31-k36 are spline scalars plus the k36 direction vector. k37-k45 fill the 0x2C object, clamping k40 to 0..10, k41 to 1..10, k42 and k43 to 1..100, and k45 to 10..160. SetSpline attaches the spline, then the previous object at +0x19c is deleted and replaced.
 * 
 * k46 and k47 are resource refs with 2DA fallbacks when the key is absent: row 1 of column col1, and row 11 of column col2, on table 0. A non-positive table count logs line 0x72b. k48 is the last ref and uses the same temporary-copy assignment as k10.
 */

#include "je_common.h"

struct IniString {
    char* m_data;
    int32_t m_len;
    int32_t m_cap;

    IniString();
    IniString(const char* s);
    ~IniString();
    IniString& operator=(const char* s);
    char* CStr();
    int32_t AsInt();
    float AsFloat();
};

extern "C" void FormatIniString(IniString* dst, const char* fmt, ...);
extern "C" int32_t SscanfIni(const char* str, const char* fmt, ...);
extern "C" int32_t SnprintfIni(char* buf, int32_t size, const char* fmt, ...);

struct IniResRef {
    char d[16];

    IniResRef(const IniString& s);
    IniResRef operator=(const IniResRef& rhs);
    IniResRef operator=(const IniString& rhs);
};

struct IniVec3 {
    float x;
    float y;
    float z;

    IniVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    IniVec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    IniVec3 operator+(const IniVec3& rhs) const {
        return IniVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct IniSection;

struct IniFile {
    IniSection* GetSection(const char* name, int32_t create);
    int32_t GetEntry(char* outVal, IniSection* sec, const char* key, int32_t flag);
};

struct IniNameProvider {
    void GetName(IniString* out);
};

struct LogSink {
    void Log(int32_t line, const char* file, const char* msg);
};

struct LogHolder {
    uint8_t pad[8];
    LogSink* m_sink;
};

struct TwoDaTable {
    void GetStringEntry(int32_t row, const IniString* col, IniString* out);
};

struct TwoDaHolder {
    uint8_t pad_00[4];
    int32_t m_count;
    uint8_t pad_08[4];
    TwoDaTable** m_tables;
};

extern LogHolder* g_logHolder;
extern TwoDaHolder** g_twoDaPtr;

struct SubObj1C4 {
    uint8_t pad_00[0x180];
    int32_t m_180;
    int32_t m_184;
    uint8_t pad_188[0x24];
    float m_1ac;
    float m_1b0;
    float m_1b4;
    IniVec3 m_1b8;

    SubObj1C4();
    void AddSegment(const IniVec3* p0, const IniVec3* p1, const IniVec3* p2, const IniVec3* p3);
};

struct SubObj2C {
    uint8_t pad_00[4];
    float m_04;
    float m_08;
    float m_0c;
    float m_10;
    float m_14;
    float m_18;
    float m_1c;
    float m_20;
    int32_t m_24;
    int32_t m_28;

    SubObj2C();
    ~SubObj2C();
    void SetSpline(SubObj1C4* spline);
};

struct AreaConfigObj {
    uint8_t pad_00[0x20];
    IniNameProvider m_name;
    uint8_t pad_24[0x3c];
    float m_60;
    float m_64;
    float m_68;
    float m_6c;
    float m_70;
    int32_t m_74;
    float m_78;
    float m_7c;
    float m_80;
    float m_84;
    IniVec3 m_88;
    int32_t m_94;
    float m_98;
    float m_9c;
    float m_a0;
    IniResRef m_a4;
    IniResRef m_b4;
    float m_c4;
    float m_c8;
    float m_cc;
    float m_d0;
    float m_d4;
    float m_d8;
    float m_dc;
    float m_e0;
    float m_e4;
    float m_e8;
    float m_ec;
    float m_f0;
    float m_f4;
    float m_f8;
    float m_fc;
    float m_100;
    float m_104;
    float m_108;
    float m_10c;
    float m_110;
    float m_114;
    float m_118;
    float m_11c;
    float m_120;
    float m_124;
    float m_128;
    float m_12c;
    float m_130;
    float m_134;
    float m_138;
    float m_13c;
    IniVec3 m_140;
    IniVec3 m_14c;
    float m_158;
    float m_15c;
    float m_160;
    float m_164;
    float m_168;
    IniResRef m_16c;
    IniResRef m_17c;
    IniResRef m_18c;
    SubObj2C* m_19c;
    IniResRef m_1a0;
};

void sub_004b03e0(IniFile* ini, AreaConfigObj* obj) {
    IniString val;
    IniString secName;
    IniString key;

    val = "";
    obj->m_name.GetName(&secName);
    IniSection* sec = ini->GetSection(secName.CStr(), 1);
    if (sec == 0) {
        return;
    }

    float f0, f1, f2, f3;

    key = "k01";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f", &f0, &f1) == 2) {
            obj->m_15c = f1;
            obj->m_158 = f0;
        }
    }

    key = "k02";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_78 = f0;
            obj->m_7c = f1;
            obj->m_80 = f2;
        }
    }

    key = "k03";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_164 = val.AsFloat();
    }

    key = "k04";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_60 = val.AsFloat();
    }

    key = "k05";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_64 = val.AsFloat();
    }

    key = "k06";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_68 = f0;
            obj->m_6c = f1;
            obj->m_70 = f2;
        }
    }

    key = "k07";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        int32_t parsed = val.AsInt();
        obj->m_74 = parsed != 0;
    }

    key = "k08";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_160 = val.AsFloat();
    }

    key = "k09";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_88 = IniVec3(f0, f1, f2);
            obj->m_84 = f3;
        }
    }

    key = "k10";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        IniResRef r(val);
        obj->m_16c = IniResRef(r);
    }

    key = "k11";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_168 = val.AsFloat();
    } else {
        obj->m_168 = 1.0f;
    }

    key = "k12";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        int32_t parsed = val.AsInt();
        obj->m_94 = parsed != 0;
    }

    key = "k13";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_dc = val.AsFloat();
    }

    key = "k14";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_98 = val.AsFloat();
    }

    key = "k15";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_a4 = val;
    }

    key = "k16";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_b4 = val;
    }

    key = "k17";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_c4 = f0;
            obj->m_c8 = f1;
            obj->m_cc = f2;
        }
    }

    key = "k18";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_d0 = f0;
            obj->m_d4 = f1;
            obj->m_d8 = f2;
        }
    }

    key = "k19";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        obj->m_e0 = val.AsFloat();
    }

    key = "k20";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f", &f0, &f1) == 2) {
            obj->m_9c = f0;
            obj->m_a0 = f1;
        }
    }

    key = "k21";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_e4 = f0;
            obj->m_e8 = f1;
            obj->m_ec = f2;
            obj->m_f0 = f3;
        }
    }

    key = "k22";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_f4 = f0;
            obj->m_f8 = f1;
            obj->m_fc = f2;
            obj->m_100 = f3;
        }
    }

    key = "k23";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_104 = f0;
            obj->m_108 = f1;
            obj->m_10c = f2;
            obj->m_110 = f3;
        }
    }

    key = "k24";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_114 = f0;
            obj->m_118 = f1;
            obj->m_11c = f2;
            obj->m_120 = f3;
        }
    }

    key = "k25";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f %f", &f0, &f1, &f2, &f3) == 4) {
            obj->m_124 = f0;
            obj->m_128 = f1;
            obj->m_12c = f2;
            obj->m_130 = f3;
        }
    }

    key = "k26";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f", &f0, &f1) == 2) {
            obj->m_138 = f0;
            obj->m_134 = f1;
        }
    }

    key = "k27";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f", &f0) == 1) {
            obj->m_13c = f0;
        }
    }

    key = "k28";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_140 = IniVec3(f0, f1, f2);
        }
    }

    key = "k29";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        if (SscanfIni(val.CStr(), "%f %f %f", &f0, &f1, &f2) == 3) {
            obj->m_14c = IniVec3(f0, f1, f2);
        }
    }

    SubObj2C* sub2c = new SubObj2C();
    SubObj1C4* sub1c4 = 0;

    key = "k30";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        sub1c4 = new SubObj1C4();
        int32_t count = val.AsInt();
        IniVec3 pos;
        IniVec3 prevOut;
        IniVec3 curIn;
        IniVec3 inTan;
        IniVec3 outTan;
        IniVec3 prevPos;

        for (int32_t i = 0; i < count; ++i) {
            FormatIniString(&key, "cp%d", i);
            if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
                prevOut = outTan;
                if (SscanfIni(val.CStr(), "%f %f %f %f %f %f %f %f %f",
                    &pos.x, &pos.y, &pos.z,
                    &inTan.x, &inTan.y, &inTan.z,
                    &outTan.x, &outTan.y, &outTan.z) != 9) {
                    char msg[256];
                    SnprintfIni(msg, 0x100, "err %s %d", secName.CStr(), i);
                    LogSink* sink = g_logHolder->m_sink;
                    sink->Log(0xa56, "file.cpp", msg);
                } else {
                    inTan = inTan + pos;
                    outTan = outTan + pos;
                    curIn = inTan;
                    if (i > 0) {
                        sub1c4->AddSegment(&prevPos, &prevOut, &curIn, &pos);
                    }
                    prevPos = pos;
                }
            }
        }

        key = "k31";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            sub1c4->m_180 = val.AsInt();
        }

        key = "k32";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            sub1c4->m_184 = val.AsInt();
        }

        key = "k33";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            sub1c4->m_1b0 = val.AsFloat();
        }

        key = "k34";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            sub1c4->m_1b4 = val.AsFloat();
        }

        key = "k35";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            sub1c4->m_1ac = val.AsFloat();
        }

        key = "k36";
        if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
            IniVec3 v;
            if (SscanfIni(val.CStr(), "%f %f %f", &v.x, &v.y, &v.z) == 3) {
                sub1c4->m_1b8 = v;
            }
        }
    }

    key = "k37";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        sub2c->m_28 = val.AsInt();
    }

    key = "k38";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        sub2c->m_14 = val.AsFloat();
    }

    key = "k39";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float a, b;
        if (SscanfIni(val.CStr(), "%f %f", &a, &b) == 2) {
            sub2c->m_1c = a;
            sub2c->m_20 = b;
        }
    }

    key = "k40";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float v = val.AsFloat();
        if (v > 10.0f) v = 10.0f;
        else if (v < 0.0f) v = 0.0f;
        sub2c->m_10 = v;
    }

    key = "k41";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float v = val.AsFloat();
        if (v > 10.0f) v = 10.0f;
        else if (v < 1.0f) v = 1.0f;
        sub2c->m_08 = v;
    }

    key = "k42";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float v = val.AsFloat();
        if (v > 100.0f) v = 100.0f;
        else if (v < 1.0f) v = 1.0f;
        sub2c->m_0c = v;
    }

    key = "k43";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float v = val.AsFloat();
        if (v > 100.0f) v = 100.0f;
        else if (v < 1.0f) v = 1.0f;
        sub2c->m_18 = v;
    }

    key = "k44";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        sub2c->m_24 = val.AsInt();
    }

    key = "k45";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        float v = val.AsFloat();
        if (v > 160.0f) v = 160.0f;
        else if (v < 10.0f) v = 10.0f;
        sub2c->m_04 = v;
    }

    sub2c->SetSpline(sub1c4);
    if (obj->m_19c != 0) {
        delete obj->m_19c;
    }
    obj->m_19c = sub2c;

    key = "k46";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        IniResRef r(val);
        obj->m_17c = r;
    } else {
        IniString tmp;
        {
            IniString col("col1");
            TwoDaHolder* h = *g_twoDaPtr;
            if (h->m_count <= 0) {
                g_logHolder->m_sink->Log(0x72b, "file.cpp", 0);
            }
            TwoDaTable* table = h->m_tables[0];
            table->GetStringEntry(1, &col, &tmp);
        }
        IniResRef r(tmp);
        obj->m_17c = r;
    }

    key = "k47";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        IniResRef r(val);
        obj->m_18c = r;
    } else {
        IniString tmp;
        {
            IniString col("col2");
            TwoDaHolder* h = *g_twoDaPtr;
            if (h->m_count <= 0) {
                g_logHolder->m_sink->Log(0x72b, "file.cpp", 0);
            }
            TwoDaTable* table = h->m_tables[0];
            table->GetStringEntry(11, &col, &tmp);
        }
        IniResRef r(tmp);
        obj->m_18c = r;
    }

    key = "k48";
    if (ini->GetEntry(val.CStr(), sec, key.CStr(), 0) == 1) {
        IniResRef r(val);
        obj->m_1a0 = IniResRef(r);
    }
}

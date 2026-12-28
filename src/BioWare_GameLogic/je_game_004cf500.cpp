// Function: je_game_004cf500
// Address:  0x004cf500 (3884 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T22:13:05.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004cf500
/*
 * Notes:
 * CCreature::Activate initializes a creature in the active area. Henchman data can override the appearance before body and head setup. The creature resets and sorts its bone list, resolves a safe position, initializes model animation and callbacks, reads appearance table 3, and looks up texture table 29 column 1 for positive texture IDs. The radius fallback is 0.5. Main and optional head parts are 255 and 254. A pending spawn triggers effect 0x1fa8. Some names, table keys, literal identities and opaque field types are inferred. This is a matching source with unresolved external dependencies.
 */

typedef unsigned short Word;
struct CCreature;
struct Player;
struct Vector { float x, y, z; Vector(float a=0, float b=0, float c=0) : x(a), y(b), z(c) {} };
struct String {
    char* data;
    int size, capacity;
    String();
    String(const char*);
    ~String();
    String& operator=(const String&);
    String& operator=(const char*);
    const char* CStr() const;
};
struct Resource { unsigned id[4]; Resource(const char*); };
struct Debug {
    void Assert(int, const char*, const char*);
    void Warning(int, const char*, const char*);
};
struct System { int reserved[2]; Debug* debug; };
extern System* sys;
struct Cells {
    virtual void Begin();
    virtual void End();
    virtual void Seek();
    virtual int Read(int, int, String*) const;
};
struct Table {
    int reserved[7];
    Cells cells;
    int GetInt(int, const String&, int*);
    int GetFloat(int, const String&, float*);
    int GetString(int, const String&, String*);
};
struct Tables {
    int reserved, count, capacity;
    Table** entries;
    __forceinline Table* Get(int index) {
        if (index >= count) sys->debug->Assert(0x72b, "exobase.h", 0);
        return entries[index];
    }
};
struct Rules { Tables* tables; };
extern Rules* rules;
extern "C" void qsort(void*, unsigned, unsigned, int (*)(const void*,const void*));
int CompareBone(const void*,const void*);
struct Bone;
struct Bones {
    Bone** nodes;
    int count, capacity;
    __forceinline void Resize(int size) {
        Bone** old = nodes;
        int keep = count > size ? size : count;
        capacity = size;
        nodes = size > 0 ? new Bone*[size] : 0;
        for (int i = 0; i < keep; ++i) nodes[i] = old[i];
        if (old) delete[] old;
    }
    __forceinline void Clear() { Resize(0); count = 0; }
};
int CollectBone(Bone*);
void OnStep();
void OnHit();
typedef void (*Callback)();
struct Pose {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Pause();
    virtual void Resume();
    virtual bool Paused();
};
struct Model {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Advance(float);
    virtual void Play(const char*, float, int, int, float, int);
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual int Listen(Callback, const char*, CCreature*, float, int);
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCC();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void Slot108();
    virtual void Slot10C();
    virtual void Slot110();
    virtual void SetVisible(int);
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void SetScale(float, int);
    virtual void Slot14C();
    virtual void Slot150();
    virtual void Slot154();
    virtual void Slot158();
    virtual void Slot15C();
    virtual void Slot160();
    virtual void Slot164();
    virtual void Slot168();
    virtual void Slot16C();
    virtual void Slot170();
    virtual void Slot174();
    virtual void Slot178();
    virtual void Slot17C();
    virtual Pose* GetPose();
    virtual void Slot184();
    virtual void Slot188();
    virtual void Visit(int (*)(Bone*), Bones*);
    virtual void SetRadius(float);
    virtual void Slot194();
    virtual void Slot198();
    virtual void Slot19C();
    virtual void Slot1A0();
    virtual void Slot1A4();
    virtual void Slot1A8();
    virtual void Slot1AC();
    virtual void Slot1B0();
    virtual void Slot1B4();
    virtual void Slot1B8();
    virtual void Slot1BC();
    virtual void Slot1C0();
    virtual void Slot1C4();
    virtual void Slot1C8();
    virtual void Slot1CC();
    virtual void Slot1D0();
    virtual void Slot1D4();
    virtual void Slot1D8();
    virtual void Slot1DC();
    virtual void Slot1E0();
    virtual void Slot1E4();
    virtual void Slot1E8();
    virtual void Slot1EC();
    virtual void Slot1F0();
    virtual void SetTexture(const char*);
};
struct Visual {
    virtual void Slot00();
    virtual void Slot04();
    virtual void SetScene(struct Scene*);
    virtual Model* Part(int);
    virtual void Slot10();
    virtual void Remove(Model*);
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Fade(float, float);
};
struct Scene {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual float Scale(Model*);
};
struct WalkHit { int data[24]; int surface; int tail[2]; WalkHit(); };
struct Path;
struct Area {
    int reserved[114];
    Scene* scene;
    Scene* GetScene() { return scene; }
    int SafeLocation(Vector, float, Path*, int, Vector*, WalkHit*, int, int, int);
};
struct Campaign {
    int reserved[123];
    unsigned state;
    Area* ActiveArea();
    Player* GetPlayer();
};
struct Engine { int reserved[40]; Campaign* campaign; };
extern Engine* engine;
struct Body {
    int reserved[16];
    Model* model;
    void TintBody(const Vector&);
    void TintHead(const Vector&);
    void Radius(float value) { model->SetRadius(value); }
};
struct Appearance {
    Body* body;
    Body* GetBody() { return body; }
    int row;
    int Row() const { return row; }
    int reserved[19];
    int style;
    int Style() const { return style; }
    void CreateBody(int);
    void CreateHead(int, int);
    void Shadows(int);
    void SpawnCrust(int);
};
struct Blueprint {
    int reserved[58];
    int body, head;
    Vector tint;
};
struct Controller { int data[212]; Controller(CCreature*); };
struct Fighter { int data[25]; Fighter(CCreature*, int); };
struct Effect {
    int reserved[2];
    Word type, flags;
    int payload[61];
    Effect(int);
    void SetFloat(int, float);
};
extern const Word effectFlags, effectType;
extern unsigned invalidId;
struct EffectList { void Activate(); };
struct Effects {
    void Create(Word, int, int, unsigned, int, unsigned, const String&, const String&, const Vector&);
};
struct Animation { int reserved, state; void Set(Word, float, int, float, void*); };
struct Rewards { int data; void Load(CCreature*); };
struct SoundCue { int data[23]; SoundCue(); };
struct Source { int data; void Play(SoundCue*, const String&, unsigned, float, int); };
struct ObjectRef { int reserved[3]; unsigned id; };
struct ObjectLink { unsigned id; CCreature* owner; };
struct Path { int data; };
struct GameObject {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void SetPosition(const Vector&, int);
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual EffectList* GetEffectList();
    virtual Effects* GetEffects();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void UpdateArea();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual Visual* GetVisual();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual void SlotDC();
    virtual void SlotE0();
    virtual void SlotE4();
    virtual void SlotE8();
    virtual void SlotEC();
    virtual void SlotF0();
    virtual void SlotF4();
    virtual void SlotF8();
    virtual void SlotFC();
    virtual void Slot100();
    virtual void Slot104();
    virtual void SetResource(const Resource&, int);
    virtual void Slot10C();
    virtual void Slot110();
    virtual void Slot114();
    virtual void Slot118();
    virtual void Slot11C();
    virtual void Slot120();
    virtual void Slot124();
    virtual void Slot128();
    virtual void Slot12C();
    virtual void Slot130();
    virtual void Slot134();
    virtual void Slot138();
    virtual void Slot13C();
    virtual void Slot140();
    virtual void Slot144();
    virtual void Slot148();
    virtual void Slot14C();
    virtual void Slot150();
    virtual void SetEnabled(bool);
    unsigned flags, id;
    void Activate();
    Area* GetArea();
};
struct CCreature : GameObject {
    int reservedC[4];
    Blueprint* blueprint;
    int reserved20[6];
    int areaId;
    int AreaId() const { return areaId; }
    int reserved3C[2];
    Vector position, orientation;
    int reserved5C[103];
    Source source;
    int reserved1FC[87];
    Controller* controller;
    int reserved35C[6];
    int stepListener, hitListener;
    Fighter* fighter;
    float radius;
    int reserved384[1];
    Bones bones;
    int weapons;
    int reserved398[1];
    Rewards rewards;
    int reserved3A0[19];
    float light;
    Vector color;
    int reserved3FC[1];
    Path path;
    int reserved404[19];
    int moving, turning;
    int reserved458[2];
    int running;
    int reserved464[21];
    Vector lastPosition;
    int reserved4C4[2];
    int bodyId, headId, textureId, disabled;
    int TextureId() const { return textureId; }
    int reserved4DC[1];
    int bodyMaterial, headMaterial;
    int reserved4E8[13];
    int effectActive;
    Visual* visual;
    Appearance* appearance;
    Appearance* AppearanceInfo() { return appearance; }
    Animation animation;
    int reserved530[7];
    Model* replay;
    ObjectRef* link;
    unsigned replayId;
    float headArcV, headArcH;
    int headTrack;
    String headBone;
    int reserved570[41];
    float duration;
    int reserved618[2];
    ObjectLink* ownerLink;
    int reserved624[7];
    int timer;
    int reserved644[5];
    int ready;
    int reserved65C[41];
    SoundCue* cue;
    int reserved704[13];
    Word initialAnim, animFlags;
    int reserved73C[2];
    float scale;
    int reserved748[18];
    float opacity;
    int reserved794[1];
    int henchman, activation, spawn, pending;
    int reserved7A8[11];
    int playInitial;
    __forceinline int BodyId() {
        if (bodyId >= 0) return bodyId;
        if (!blueprint) sys->debug->Assert(0x40d, "creature.h", "body");
        return blueprint->body;
    }
    __forceinline int HeadId() {
        if (headId >= 0) return headId;
        if (!blueprint) sys->debug->Assert(0x40f, "creature.h", "head");
        return blueprint->head;
    }
    __forceinline const Vector& Tint() {
        if (!blueprint) sys->debug->Assert(0x411, "creature.h", "tint");
        return blueprint->tint;
    }
    __forceinline String& ResolveTexture(String& result) {
        rules->tables->Get(29)->cells.Read(TextureId(), 1, &result);
        return result;
    }
    void CheckStyleList();
    void OverrideBody(int);
    void OverrideHead(int);
    void ApplyPauseType();
    void EquipWeapons(int);
    void SetOrientationFar(const Vector&);
    void AttachAreaStuntModel();
    void RegisterSoundCallbacks();
    void LoadSharedCombatStuntModel();
    void DeleteReplayModelAnimState();
    int PlayAnimationBySpeed(int, int);
    void ApplyEffect(Effect*, int, int);
    void SetChiMode(int);
    void IlluminationSet(Vector, float);
    void Activate();
};
struct HenchmanInfo { int body; int reserved[34]; };
struct Player : CCreature {
    int reserved[182];
    HenchmanInfo party[4];
    int Index(CCreature*);
    void LoadLevel(int, CCreature*, int);
};

void CCreature::Activate()
{
    Area* area = engine->campaign->ActiveArea();
    if (!area) sys->debug->Assert(0x6dd, "creature.cpp", "area");
    GameObject::Activate();
    Player* player = engine->campaign->GetPlayer();
    if (player) {
        int index = player->Index(this);
        if (index != -1 && !activation) {
            player->LoadLevel(index, this, 0);
            henchman = 1;
            int body = player->party[index].body;
            if (body != -1) bodyId = body;
        }
    }
    if (henchman && !activation) {
        activation = 1;
        int different = 0;
        UpdateArea();
        if (player && player->areaId == -1) {
            player->UpdateArea();
            different = player->AreaId() != AreaId();
        }
        if (engine->campaign->state <= 0 && areaId < 0 && different) return;
    }

    pending = 0;
    CheckStyleList();
    ObjectRef* ref = link;
    ref->id = id;
    controller = new Controller(this);
    {
        Resource head("");
        SetResource(head, 0xfe);
    }
    AppearanceInfo()->CreateBody(BodyId());
    AppearanceInfo()->CreateHead(HeadId(), 0);
    {
        const Vector& tint = Tint();
        AppearanceInfo()->GetBody()->TintBody(tint);
    }
    {
        const Vector& tint = Tint();
        AppearanceInfo()->GetBody()->TintHead(tint);
    }
    AppearanceInfo()->Shadows(BodyId());
    AppearanceInfo()->SpawnCrust(BodyId());
    OverrideBody(bodyMaterial);
    OverrideHead(headMaterial);
    if (!GetVisual()) sys->debug->Warning(0x72a, "creature.cpp", "visual");
    GetVisual()->SetScene(area->GetScene());
    fighter = new Fighter(this, AppearanceInfo()->Style());
    ApplyPauseType();

    bones.Clear();
    visual->Part(0xff)->Visit(CollectBone, &bones);
    qsort(bones.nodes, bones.count, sizeof(Bone*), CompareBone);
    rules->tables->Get(3)->GetInt(appearance->Row(), "AlwaysPacking", &weapons);
    if (weapons) EquipWeapons(0);

    WalkHit hit;
    hit.surface = 0;
    Vector safe;
    if (area->SafeLocation(position, 1.0f, &path, 0, &safe, &hit, 1, 1, 1) == 1)
        SetPosition(safe, 1);
    else
        SetPosition(position, 1);
    areaId = -1;
    UpdateArea();
    SetOrientationFar(orientation);
    moving = 0;
    turning = 0;
    running = 0;
    Model* mainModel = GetVisual()->Part(0xff);
    AttachAreaStuntModel();
    RegisterSoundCallbacks();
    LoadSharedCombatStuntModel();
    Model* model = visual->Part(0xff);
    if (model) {
        model->Play("idle", 1.0f, 0, 0, 0, 0);
        Pose* pose = model->GetPose();
        bool paused = true;
        if (pose) {
            paused = model->GetPose()->Paused();
            model->GetPose()->Pause();
        }
        model->Advance(0.01f);
        model->Play("idle", 1.0f, 0x80, 0, -1.0f, 0);
        if (pose && !paused) model->GetPose()->Resume();
    }
    if (replay) {
        visual->Remove(replay);
        DeleteReplayModelAnimState();
    }
    replayId = invalidId;
    if (!rules->tables->Get(3)->GetInt(appearance->Row(), "HEADTRACK", &headTrack)) {
        headTrack = 0;
        headArcH = 0;
        headArcV = 0;
        headBone = "";
    } else {
        rules->tables->Get(3)->GetFloat(appearance->Row(), "HEAD_ARC_H", &headArcH);
        rules->tables->Get(3)->GetFloat(appearance->Row(), "HEAD_ARC_V", &headArcV);
        headBone = "hturn_g";
    }
    if (!rules->tables->Get(3)->GetFloat(appearance->Row(), "PERSPACE", &radius))
        radius = 0.5f;
    appearance->GetBody()->Radius(radius);
    if (PlayAnimationBySpeed(0, 2)) {
        if (model) model->Play(0, 1.0f, 0x1000, 0, -1.0f, 0);
    } else if (animation.state == 8) {
        animation.state = -1;
        if (!PlayAnimationBySpeed(0, 2)) animation.state = 8;
    }

    if (textureId >= 0 && textureId != 0) {
        String texture;
        texture = ResolveTexture(texture);
        GetVisual()->Part(0xff)->SetTexture(texture.CStr());
        if (GetVisual()->Part(0xfe))
            GetVisual()->Part(0xfe)->SetTexture(texture.CStr());
    }
    if (GetEffectList()) GetEffectList()->Activate();
    if (duration > 0.0f) {
        Effect* effect = new Effect(1);
        effect->flags = (effect->flags & ~7) | effectFlags;
        effect->type = effectType;
        effect->SetFloat(1, duration);
        ApplyEffect(effect, 1, 0);
        effectActive = 1;
    }
    ready = 1;
    timer = 0;
    stepListener = mainModel->Listen(OnStep, "*", this, 10.0f, 1);
    hitListener = mainModel->Listen(OnHit, "*", this, 10.0f, 1);
    String sound;
    if (rules->tables->Get(3)->GetString(appearance->Row(), "DefaultSoundCue", &sound)) {
        cue = new SoundCue;
        source.Play(cue, sound, -1, -1.0f, 0);
    }
    lastPosition = position;
    SetChiMode(2);
    if (initialAnim != 0xffff && playInitial) {
        flags &= ~0x10;
        animation.Set(initialAnim, 1.0f, 0x802, 0, 0);
    }
    float bodyScale = GetArea()->scene->Scale(GetVisual()->Part(0xff));
    GetVisual()->Part(0xff)->SetScale(bodyScale * scale, 1);
    if (GetVisual()->Part(0xfe)) {
        float headScale = GetArea()->scene->Scale(GetVisual()->Part(0xfe));
        GetVisual()->Part(0xfe)->SetScale(headScale * scale, 1);
    }
    if (light > 0.0f) IlluminationSet(color, light);
    ObjectLink* owner = ownerLink;
    owner->id = id;
    owner->owner = this;
    rewards.Load(this);
    SetEnabled(!disabled);
    if (opacity != 1.0) GetVisual()->Fade(opacity, 0.0f);
    if (henchman && activation == 1) {
        activation = 2;
        if (spawn) {
            GetEffects()->Create(0x1fa8, 1, 3, 0, 0, -1, "HeadBone", "Root", Vector());
            if (GetVisual()) {
                GetVisual()->Part(0xff)->SetVisible(0);
                if (GetVisual()->Part(0xfe)) GetVisual()->Part(0xfe)->SetVisible(0);
                GetVisual()->Fade(1.0f, 0.5f);
            }
            spawn = 0;
        }
    }
}

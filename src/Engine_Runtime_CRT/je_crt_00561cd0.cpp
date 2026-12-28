// Function: je_crt_00561cd0
// Address:  0x00561cd0 (5157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T21:56:52.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00561cd0
/*
 * Notes:
 * Character record panel constructor. It binds controls, configures event handlers, shows the localized player name, clamps the three attributes to at least one and the resource pairs to at least zero. The XP bar uses unsigned adjacent thresholds. The portrait override requires effect 72 or 29 plus an active entry. The name getter returns a localized object and the conversion produces the 12-byte text temporary. Control labels, handler names and some field meanings remain inferred from masked operands.
 */

struct PortraitId { int id; };

struct String {
    char* data;
    unsigned length, capacity;
    String();
    String(const char*);
    String(int);
    String(const String&);
    ~String();
    String& operator=(const String&);
    String operator+(const String&) const;
    __declspec(nothrow) const char* Text() const;
};
void Format(String*, const char*, ...);

struct Caption {
    int data[14];
    void Set(const String&);
    void Set(unsigned);
};

struct CharacterScreen;
typedef void (*Handler)();
struct EventSink {
    virtual ~EventSink();
    void Listen(int, void*, Handler);
};

struct Control : EventSink {
    Control();
    virtual ~Control();
    virtual void Attach(void*);
    int data04[13];
    unsigned flags;
    int data3c[95];
    Caption label;
    void Hide() { unsigned& f = flags; f = f & ~2u; }
};

struct Button;
struct ButtonView {
    int data[163];
    Caption caption;
};

struct Button : Control {
    Button();
    ~Button();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual ButtonView* View();
    void Hide() { flags &= ~2u; }
    int extra[53];
};

struct Bar : Control {
    Bar();
    ~Bar();
    int extra[15];
    void Range(int);
    void Value(int, int);
};
struct Meter : Control {
    Meter();
    ~Meter();
    int extra[59];
    void Range(int);
    void Value(int);
};
struct Indicator : Control {
    Indicator();
    ~Indicator();
    int state;
};
struct ScreenState {
    ScreenState(int);
    ~ScreenState();
};

struct Hint { void Show(int); };
struct Panels {
    int data[44];
    EventSink* detail;
    int dataB4[61];
    Hint* hint;
};
struct Interface {
    int data[35];
    Panels* panels;
};
struct Manager {
    virtual Interface* GetInterface();
};
struct ResRef { char name[16]; ResRef(const char*); };
struct Screen : EventSink {
    Screen(Manager*);
    virtual ~Screen();
    int data04[9];
    Manager* manager;
    int data2c[42];
    void Load(const ResRef&);
    void Bind(Control*, const String&, int);
    void Focus(Control*, int);
};
struct Resource {
    int data[2];
    char name[16];
};
struct Appearance {
    int data[17];
    Resource* portrait;
};
struct Appearances {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Appearance* Get(int);
};
struct Effect {
    int data[8];
    PortraitId portrait;
};
struct Effects {
    Effect* Current();
};
struct LocalizedString {
    String GetString(unsigned char gender) const;
};

struct Player {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual const LocalizedString& GetFullName() const;
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual Appearances* Models();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual int MaxHealth();
    virtual int MaxFocus();
    int data04[283];
    float health;
    int data474;
    float focus;
    int data47c[3];
    float maxChi, chi;
    int data490[22];
    int alignment;
    int data4ec[39];
    int locked;
    int data58c[67];
    Effects effects;
    int data69c[91];
    unsigned experience;
    int data80c[14];
    unsigned short data844;
    unsigned char level;
    int data848[61];
    int body, spirit, mind;
    int data948[4];
    int available;
    int data95c[565];
    int busy;
    int CanAdvance();
    float GetChi() const { return chi; }
    float GetMaxChi() const { return maxChi; }
    int Points();
    int HasEffect(int);
};
struct Party { Player* Leader(); };
struct Options {
    int data[34];
    int alternate;
};
struct Dialog { String Lookup(int, int, int); };
struct Engine {
    int data[40];
    Party* party;
    int dataA4[4];
    Options* options;
    int dataB8;
    Dialog* dialog;
};
struct Rules { unsigned Threshold(unsigned char); };
extern Engine* engine;
extern Rules* rules;
extern int hideLevel;

struct CharacterScreen : Screen {
    Control background;
    Control name;
    Control bodyTitle;
    Control spiritTitle;
    Control mindTitle;
    Control statsFrame;
    Control body;
    Control spirit;
    Control mind;
    Control healthTitle;
    Control chiTitle;
    Control focusTitle;
    Control health;
    Control chi;
    Control focus;
    Control levelTitle;
    Control level;
    Bar experience;
    Control experienceText;
    Control pointsTitle;
    Control points;
    Control bonus;
    Control bonusTitle;
    Control extraInfo;
    Button first;
    Button second;
    Button third;
    Button details;
    Button advance;
    Control alignmentTitle;
    Meter alignment;
    Control frame;
    Control portrait;
    Control left;
    Indicator right;
    Control marker;
    int selected;
    ScreenState state;

    CharacterScreen(Manager*);
    void RefreshButtons();
    void RefreshStats();
    void RefreshPortrait();
    void RefreshLayout();
    void SetPortrait(PortraitId);
    void SetPortrait(String);
    static void Select_first();
    static void Click_first();
    static void Enter_first();
    static void Leave_first();
    static void Select_second();
    static void Click_second();
    static void Enter_second();
    static void Leave_second();
    static void Select_third();
    static void Click_third();
    static void Enter_third();
    static void Leave_third();
    static void Select_details();
    static void Click_details();
    static void Enter_details();
    static void Leave_details();
    static void Select_advance();
    static void Click_advance();
    static void Enter_advance();
    static void Leave_advance();
    static void Cancel();
    static void Back();
};

CharacterScreen::CharacterScreen(Manager* owner)
    : Screen(owner), state(0)
{
    selected = 0;
    Player* player = engine->party->Leader();
    Load("character");
    Bind(&name, "name", 1);
    Bind(&bodyTitle, "bodyTitle", 1);
    Bind(&spiritTitle, "spiritTitle", 1);
    Bind(&mindTitle, "mindTitle", 1);
    Bind(&statsFrame, "statsFrame", 1);
    Bind(&body, "body", 1);
    Bind(&spirit, "spirit", 1);
    Bind(&mind, "mind", 1);
    Bind(&healthTitle, "healthTitle", 1);
    Bind(&chiTitle, "chiTitle", 1);
    Bind(&focusTitle, "focusTitle", 1);
    Bind(&health, "health", 1);
    Bind(&chi, "chi", 1);
    Bind(&focus, "focus", 1);
    Bind(&levelTitle, "levelTitle", 1);
    Bind(&level, "level", 1);
    Bind(&experience, "experience", 1);
    Bind(&experienceText, "experienceText", 1);
    experienceText.Attach(&experience.data04);
    Bind(&points, "points", 1);
    Bind(&bonus, "bonus", 1);
    Bind(&left, "left", 1);
    Bind(&right, "right", 1);
    Bind(&first, "first", 1);
    Bind(&second, "second", 1);
    Bind(&third, "third", 1);
    Bind(&details, "details", 1);
    Bind(&advance, "advance", 1);
    Options* options = engine->options;
    if (options->alternate)
        { ButtonView* view = details.View(); view->caption.Set(0x1c236u); }

    first.Listen(41, this, Select_first);
    first.Listen(5, this, Click_first);
    first.Listen(29, this, Enter_first);
    first.Listen(30, this, Leave_first);
    second.Listen(41, this, Select_second);
    second.Listen(5, this, Click_second);
    second.Listen(29, this, Enter_second);
    second.Listen(30, this, Leave_second);
    third.Listen(41, this, Select_third);
    third.Listen(5, this, Click_third);
    third.Listen(29, this, Enter_third);
    third.Listen(30, this, Leave_third);
    EventSink* panel = manager->GetInterface()->panels->detail;
    if (panel) {
        details.Listen(41, panel, Select_details);
        details.Listen(5, panel, Click_details);
        details.Listen(29, this, Enter_details);
        details.Listen(30, this, Leave_details);
        Listen(6, panel, Cancel);
        Listen(37, panel, Back);
    } else {
        details.Hide();
    }
    advance.Hide();
    Hint* hint = manager->GetInterface()->panels->hint;
    if (hint)
        hint->Show(0x1fc1f);
    Bind(&alignmentTitle, "alignmentTitle", 1);
    Bind(&alignment, "alignment", 1);
    alignmentTitle.Hide();
    alignment.Hide();
    Bind(&bonusTitle, "bonusTitle", 1);
    bonusTitle.Hide();
    Bind(&extraInfo, "extraInfo", 1);
    extraInfo.Hide();

    if (!player->locked && !player->busy && (player->CanAdvance() || player->available)) {
        advance.Listen(5, this, Click_advance);
        advance.Listen(41, this, Select_advance);
        advance.Listen(29, this, Enter_advance);
        advance.Listen(30, this, Leave_advance);
    }
    RefreshButtons();
    {
        String text;
        name.label.Set(player->GetFullName().GetString(0));
        body.label.Set(String(player->body < 1 ? 1 : player->body));
        spirit.label.Set(String(player->spirit < 1 ? 1 : player->spirit));
        mind.label.Set(String(player->mind < 1 ? 1 : player->mind));

        int current = int(player->health) < 0 ? 0 : int(player->health);
        int maximum = player->MaxHealth() < 0 ? 0 : player->MaxHealth();
        text = String(current) + "/" + String(maximum);
        health.label.Set(text);

        current = int(player->chi) < 0 ? 0 : int(player->GetChi());
        maximum = int(player->maxChi) < 0 ? 0 : int(player->GetMaxChi());
        text = String(current) + "/" + String(maximum);
        chi.label.Set(text);

        current = int(player->focus) < 0 ? 0 : int(player->focus);
        maximum = player->MaxFocus() < 0 ? 0 : player->MaxFocus();
        text = String(current) + "/" + String(maximum);
        focus.label.Set(text);

        bonus.label.Set(String(player->Points()));
        if (hideLevel)
            level.label.Set("?");
        else
            level.label.Set(String(player->level));
        unsigned xp = player->experience;
        int rank = player->level - 1;
        unsigned next;
        do {
            ++rank;
            next = rules->Threshold(rank + 1);
        } while (next < xp);
        unsigned base = rules->Threshold(rank);
        next -= base;
        unsigned progress = xp - base;
        experience.Range(next);
        experience.Value(progress, 0);
        String result, format;
        Dialog* dialog = engine->dialog;
        format = dialog->Lookup(0x19027, 1, 0);
        Format(&result, format.Text(), progress, next);
        experienceText.label.Set(result);
        RefreshStats();
        RefreshPortrait();
        alignment.Range(230);
        int value = player->alignment;
        alignment.Value(230 - value);
    }
    RefreshLayout();
    Effect* effect;
    if ((player->HasEffect(72) || player->HasEffect(29)) &&
        (effect = player->effects.Current())) {
        PortraitId id = effect->portrait;
        SetPortrait(id);
    } else {
        String resource(player->Models()->Get(255)->portrait->name);
        SetPortrait(resource);
    }
    if (advance.flags & 2)
        Focus(&advance, 0);
    else
        Focus(&first, 0);
}

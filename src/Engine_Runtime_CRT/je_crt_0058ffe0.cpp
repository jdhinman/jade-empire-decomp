// Function: je_crt_0058ffe0
// Address:  0x0058ffe0 (2604 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-28T22:42:53.626Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ffe0
/*
 * Notes:
 * CPanelWorldMap constructor. Initializes labels, four lists and three navigation controls. The world-mode toggle is disabled and dimmed to 0.3 when the player restriction at 0x588 is set. The back target is panel 44. Reads table 20, prepares the area texture if present, centers a 512 by 256 viewport and sizes the selection marker to 40 by 40. The startup mode at 0x75b908 controls the initial selection and map switch. The static variable defaults to zero here. Its original data value, some layout strings and callback names are inferred or unknown.
 */

struct String {
    char* data;
    unsigned length, capacity;
    String(const char*);
    String(const String&);
    ~String();
};
struct ResRef {
    unsigned name[4];
    ResRef(const char*);
};
struct Extent {
    int x, y, width, height;
    Extent() { height = 0; width = 0; y = 0; x = 0; }
};

struct Debug { void Assert(int, const char*, const char*); };
struct Services { int reserved[2]; Debug* debug; };
extern Services* services;

template<class T> struct List {
    int size, capacity;
    T* items;
    List() : size(0), capacity(0), items(0) {}
    ~List() { if (items) delete[] items; }
    T& operator[](int index) {
        if (index < 0 || index >= size)
            services->debug->Assert(0x72b, "exobase.h", 0);
        return items[index];
    }
};

struct Table;
struct Rules { int reserved; List<Table*> tables; };
struct Game { Rules* rules; };
extern Game* game;
struct Creature { int reserved[354]; int restricted; };
struct Image;
struct Area {
    int reserved[8];
    String tag;
    int data[89];
    Image* texture;
    int width, height;
};
struct Campaign {
    Creature* GetPlayerCreature();
    Area* GetActiveArea();
};
struct Options { int reserved[34]; int dialogMode; };
struct Client {
    int reserved[40];
    Campaign* campaign;
    int other[4];
    Options* options;
    Options* Settings() { return options; }
};
extern Client* client;
struct Mouse { void ShowMouseCursor(); };
extern Mouse mouse;
static int s_startOnWorldMap;
extern Extent viewport;

struct Bitfield {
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
    virtual void Resize(int, int);
    virtual void Slot38();
    virtual void Slot3C();
    virtual void SetImage(Image*);
};
Bitfield* NewBitfield();

struct GuiControl;
struct GuiObject {
    virtual void Destroy();
    typedef void (GuiObject::*Handler)(GuiControl*, int);
    void Legend(GuiControl*, int);
    void Toggle(GuiControl*, int);
    void Hover(GuiControl*, int);
    void Back(GuiControl*, int);
    void Navigate(GuiControl*, int);
    void Zoom(GuiControl*, int);
    void PanX(GuiControl*, int);
    void PanY(GuiControl*, int);
};
struct Panel;
struct Manager;
struct GuiManager { virtual Manager* Warriors(); };
struct Manager : GuiManager { Panel* GetPanel(int); };

struct GuiControl : GuiObject {
    virtual void SetExtent(const Extent&);
    Extent bounds;
    int data14[9];
    unsigned flags;
    int data3c[45];
    int alignment;
    void AddEvent(int, GuiObject*, Handler);
    void Hide() { flags &= ~2; }
    void Disable() { flags = (flags & ~0x38) | 4; }
};
struct Label : GuiControl {
    int dataF4[63];
    Label();
    ~Label();
};
struct Text { int data[14]; void SetString(int); };
struct Button : GuiControl {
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
    virtual Button* GetButton();
    int dataF4[6];
    float opacity;
    int data110[95];
    Text caption;
    void SetCaption(int id) { caption.SetString(id); }
    Button();
    ~Button();
};
struct Panel : GuiObject {
    int data04[52];
    Panel(GuiManager*);
    ~Panel();
    void StartLoadFromLayout(const ResRef&);
    void InitControl(GuiControl&, const String&, int required = 1);
    void AddEvent(int, GuiObject*, Handler);
    void StopLoadFromLayout();
    void BringControlToFront(GuiControl&);
};
struct Location;
struct Marker;
struct CPanelWorldMap : Panel {
    virtual void Destroy();
    int worldMode;
    Label frame, title, world, areaMap;
    List<Location*> locations;
    List<GuiControl*> subLocations;
    List<Marker*> markers;
    List<int> links;
    Label key, playerIcon, selection;
    Button legend, back, toggle;
    bool dragging, scrolling;
    Label text;
    int textState;
    Label playerArea, note, cloud, legendText, worldText, locationText;
    int showText, locationState, current, hover, index, previous;
    Table* mapTable;
    int centerX, centerY;
    int expanded, selected;
    Extent preview;
    int previewState;
    Bitfield* map;

    void AreaUpdate();
    Extent LocationExtent(int);
    void SetArea(String);
    void SelectLocation(int, int, int);
    void SwitchMap(int, int);
    void MoveCursor(int, int, int);
    void Focus(GuiControl&, int);
    CPanelWorldMap(Manager*);
};

CPanelWorldMap::CPanelWorldMap(Manager* manager) : Panel(manager)
{
    worldMode = s_startOnWorldMap != 0;
    expanded = 1;
    selected = -1;
    hover = -1;
    Creature* player = client->campaign->GetPlayerCreature();
    scrolling = false;
    dragging = false;

    StartLoadFromLayout("lti_worldmap");
    InitControl(legend, "ButtonLegend");
    legend.AddEvent(5, this, &GuiObject::Legend);
    legend.AddEvent(41, this, &GuiObject::Legend);
    legend.AddEvent(29, this, &GuiObject::Hover);
    InitControl(toggle, "ButtonToggle");
    if (player && player->restricted) {
        worldMode = 1;
        toggle.opacity = 0.3f;
        toggle.Disable();
    } else {
        toggle.AddEvent(5, this, &GuiObject::Toggle);
        toggle.AddEvent(41, this, &GuiObject::Toggle);
        toggle.AddEvent(29, this, &GuiObject::Hover);
        if (worldMode == 1)
            toggle.caption.SetString(0x1fc05);
        else
            toggle.caption.SetString(0x1fc06);
    }

    InitControl(back, "ButtonBack");
    if (client->Settings()->dialogMode)
        back.GetButton()->SetCaption(0x1c236);
    Manager* root = manager->Warriors();
    Panel* target = root->GetPanel(44);
    if (target) {
        back.AddEvent(5, target, &GuiObject::Back);
        back.AddEvent(41, target, &GuiObject::Back);
        back.AddEvent(29, this, &GuiObject::Hover);
        AddEvent(6, target, &GuiObject::Back);
        AddEvent(37, target, &GuiObject::Back);
    } else {
        back.opacity = 0.3f;
        back.Disable();
    }
    legend.AddEvent(25, this, &GuiObject::Navigate);
    legend.AddEvent(13, this, &GuiObject::Navigate);
    toggle.AddEvent(25, this, &GuiObject::Navigate);
    toggle.AddEvent(13, this, &GuiObject::Navigate);
    back.AddEvent(25, this, &GuiObject::Navigate);
    back.AddEvent(13, this, &GuiObject::Navigate);
    AddEvent(33, this, &GuiObject::Zoom);
    AddEvent(19, this, &GuiObject::PanX);
    AddEvent(23, this, &GuiObject::PanX);
    AddEvent(26, this, &GuiObject::PanY);
    AddEvent(14, this, &GuiObject::PanY);

    InitControl(title, "TitleArea");
    InitControl(world, "LabelMapImage");
    InitControl(areaMap, "LabelAreaMap");
    InitControl(key, "LegendLabel");
    InitControl(playerIcon, "LabelPlayer");
    InitControl(selection, "LabelSelect");
    InitControl(legendText, "Llegend");
    InitControl(worldText, "Lwor");
    showText = 0;
    InitControl(locationText, "Ltextna");
    locationText.Hide();
    InitControl(text, "LabelText");
    InitControl(playerArea, "LabelPlayerArea", 0);
    InitControl(note, "LabelMapNote");
    note.Hide();
    InitControl(cloud, "LabelCloud");
    cloud.Hide();

    mapTable = game->rules->tables[20];
    Area* area = client->campaign->GetActiveArea();
    if (area) {
        map = NewBitfield();
        map->Resize(area->width, area->height);
        map->SetImage(area->texture);
    } else {
        map = 0;
    }
    AreaUpdate();
    StopLoadFromLayout();

    viewport = world.bounds;
    viewport.x += (viewport.width - 512) / 2;
    viewport.y += (viewport.height - 256) / 2;
    viewport.width = 512;
    viewport.height = 256;
    world.SetExtent(viewport);
    areaMap.SetExtent(viewport);
    centerX = viewport.x + viewport.width / 2;
    centerY = viewport.y + viewport.height / 2;
    current = selected;
    preview = LocationExtent(selected);
    SetArea(client->campaign->GetActiveArea()->tag);
    SelectLocation(s_startOnWorldMap, 0, current);
    SwitchMap(!s_startOnWorldMap, 0);

    Extent cursor = selection.bounds;
    cursor.width = 40;
    cursor.height = 40;
    selection.alignment = 4;
    selection.SetExtent(cursor);
    MoveCursor(centerX, centerY, 1);
    world.AddEvent(29, this, &GuiObject::Hover);
    areaMap.AddEvent(29, this, &GuiObject::Hover);
    Focus(back, 0);
    mouse.ShowMouseCursor();
    BringControlToFront(text);
}

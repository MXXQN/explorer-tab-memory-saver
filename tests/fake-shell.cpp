// Replace only the Windows window and shell calls for deterministic timing.
// The release session state, navigation plan and restore loop run unchanged.
namespace Sim {
static std::vector<Tab> views;
static HWND selected;
static bool reject;
static bool interrupt;
static bool inPlace;
static Locations missing;
static std::wstring userDestination;
static int failAfter;
static HWND frame = reinterpret_cast<HWND>(11000);
static HWND handle(size_t n) { return reinterpret_cast<HWND>(100+n); }
static void open(const std::wstring& path) {
    views = {{{},{},path,handle(0)}};
    selected = handle(0);
    reject = false;
    interrupt = false;
    inPlace = false;
    missing.clear();
    userDestination.clear();
    failAfter = 0;
}
static bool ready(HWND h) { return h == frame; }
static size_t count(HWND) { return views.size(); }
static HWND active(HWND) { return selected; }
static bool slot(HWND,HWND h) {
    return std::any_of(views.begin(),views.end(),[h](auto& t){return t.handle==h;});
}
static std::vector<Tab> read(IShellWindows*, HWND) { return views; }
static std::wstring path(const Tab& t) {
    for (auto& item:views) if(item.handle==t.handle) return item.path;
    return {};
}
struct Folder {std::wstring path; explicit operator bool()const {return !path.empty();} const Folder* get()const{return this;}};
static Folder resolve(const std::wstring& p) {
    if (std::find(missing.begin(),missing.end(),p)!=missing.end()) return {};
    return {p};
}
static bool visit(Tab& t,const std::wstring& target,const Folder*) {
    for (auto& item:views) if(item.handle==t.handle) {t.path=item.path=target; return true;}
    return false;
}
static HWND add(HWND, const Tab& anchor, const Folder* id, const std::vector<HWND>&,bool* rejected) {
    if(reject) {*rejected=true;return nullptr;}
    if(inPlace) {
        for(auto& view : views) if(view.handle==anchor.handle)
            view.path=userDestination.empty() ? id->path : userDestination;
        return nullptr;
    }
    if(failAfter && views.size()==static_cast<size_t>(failAfter)) return nullptr;
    HWND h=handle(views.size());
    views.push_back({{},{},id->path,h});
    if(interrupt) selected=h;
    return h;
}
static bool reg(IShellWindows*,HWND,HWND h,std::vector<Tab>& tabs) {
    if(views.back().handle!=h)return false;
    tabs.push_back(views.back());return true;
}
static bool blank(IShellWindows*,HWND,std::vector<Tab>& tabs) {
    selected=handle(views.size());
    views.push_back({{},{},L"::{20d04fe0-3aea-1069-a2d8-08002b30309d}",selected});
    tabs.push_back(views.back());return true;
}
static void choose(HWND,size_t index){ selected=views.at(index).handle; }
}
#define IsWindowVisible Sim::ready
#define IsWindowEnabled Sim::ready
#define tabCount Sim::count
#define activeTab Sim::active
#define hasTabSlot Sim::slot
#define readTabs Sim::read
#define resolveFolder Sim::resolve
#define navigate Sim::visit
#define showFolder(tab) ((void)0)
#define openBackgroundTab Sim::add
#define registerTab Sim::reg
#define addBlankTab Sim::blank
#define selectTabByIndex Sim::choose
#define stopped(delay) false

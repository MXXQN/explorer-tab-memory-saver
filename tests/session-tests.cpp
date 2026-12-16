#include <cstdio>
#include <cassert>

int wmain(int argc, wchar_t** argv) {
    assert(argc >= 2);
    std::wstring file = argv[1];
    const std::wstring home = L"::{f874310e-b6b7-47dc-bc84-b9e6b38f5903}";
    const std::wstring pc = L"::{20d04fe0-3aea-1069-a2d8-08002b30309d}";
    const Locations saved{L"C:\\A", L"C:\\B", L"C:\\A", pc};
    auto landing = planRestore(saved, 2, home);
    assert(landing.select == 2 && landing.folders == saved);
    assert(planRestore(saved, 2, pc).select == 2);
    auto link = planRestore(saved, 0, L"c:\\b");
    assert(link.select == 1 && link.folders == saved);
    assert(planRestore(saved, 2, L"C:\\A").select == 2);
    auto extra = planRestore(saved, 3, L"C:\\Z");
    assert(extra.folders.size() == 5 && extra.select == 4 && extra.folders.back() == L"C:\\Z");
    assert(planRestore(saved, 99, home).select == 0);
    assert(!saveSession(file.c_str(), {}, 0));
    assert(!saveSession(file.c_str(), saved, 4));
    DWORD selected = 0;
    for (DWORD i = 0; i < 100; ++i) {
        assert(saveSession(file.c_str(), saved, i % 4));
        assert(loadSession(file.c_str(), selected) == saved && selected == i % 4);
    }
    auto one = reinterpret_cast<HWND>(1);
    auto two = reinterpret_cast<HWND>(2);
    auto three = reinterpret_cast<HWND>(3);
    std::vector<Tab> views{{{}, {}, saved[1], two}, {{}, {}, saved[2], three}, {{}, {}, saved[0], one}};
    std::vector<HWND> order{one, two, three};
    Locations actual;
    assert(snapshotOf(views, three, order, actual, selected));
    assert(selected == 2 && actual == Locations(saved.begin(), saved.begin() + 3));
    assert(!snapshotOf(views, nullptr, order, actual, selected));
    assert(!snapshotOf(views, reinterpret_cast<HWND>(4), order, actual, selected));
    Session session(file, true, L"Software\\Test-ExplorerTabMemory-EmptyKey");
    session.lastFrame = one;
    session.preservePending = true;
    session.snapshot = {home};
    session.tick(nullptr,{});
    assert(loadSession(file.c_str(), selected) == saved && selected == 3);
    session.lastFrame = two;
    session.snapshot = saved;
    session.activeIndex = 1;
    session.tick(nullptr,{});
    assert(loadSession(file.c_str(), selected) == saved && selected == 1);
    puts("100 encrypted round trips, landing pages, duplicate folders, links, tab identity, interrupted restore and close passed");
    for (bool serial : {false,true}) {
        assert(saveSession(file.c_str(),saved,1));
        Session replay(file,true,L"Software\\Test-ExplorerTabMemory-EmptyKey");
        for(DWORD n=0; n<50; ++n) {
            assert(replay.settling());
            Sim::open(n%2 ? home : pc);
            Sim::reject=serial;
            replay.tick(nullptr,{Sim::frame});
            assert(!replay.preservePending && replay.snapshot==saved && replay.activeIndex==(n+1)%4);
            assert(!replay.settling());
            Sim::choose(Sim::frame,(n+2)%4);
            replay.tick(nullptr,{Sim::frame});
            replay.tick(nullptr,{});
            assert(loadSession(file.c_str(), selected)==saved && selected==(n+2)%4);
        }
        for (bool userSwitch : {false,true}) {
            auto last=replay.savedIndex;
            Sim::open(home);
            Sim::interrupt=userSwitch;
            Sim::failAfter=userSwitch ? 0 : 2;
            replay.tick(nullptr,{Sim::frame});
            assert(replay.preservePending);
            replay.tick(nullptr,{});
            assert(loadSession(file.c_str(),selected)==saved && selected==last);
        }
        Sim::open(L"C:\\B");
        replay.tick(nullptr,{Sim::frame});
        assert(replay.snapshot==saved && replay.activeIndex==1);
        replay.tick(nullptr,{});
        Sim::open(L"C:\\New");
        replay.tick(nullptr,{Sim::frame});
        assert(replay.activeIndex==4 && replay.snapshot.size()==5 && replay.snapshot[4]==L"C:\\New");
        replay.tick(nullptr,{});
        Sim::open(home);
        replay.tick(nullptr,{Sim::frame});
        assert(replay.snapshot.size()==5 && replay.activeIndex==4);
    }
    puts("100 simulated close and reopen cycles using the actual restore loop, background and fallback, mid-restore cancellation, links and duplicates passed");
    const Locations all{L"C:\\One",L"C:\\Two",L"C:\\Three",L"C:\\Four"};
    for (bool serial : {false,true}) {
        for (unsigned mask=1; mask<16; ++mask) {
            for (DWORD target=0; target<4; ++target) {
                assert(saveSession(file.c_str(),all,target));
                Session replay(file,true,L"Software\\Test-ExplorerTabMemory-EmptyKey");
                Sim::open(home);
                Sim::reject=serial;
                Locations reachable;
                for (DWORD i=0; i<4; ++i) {
                    if (mask & (1u<<i)) Sim::missing.push_back(all[i]);
                    else reachable.push_back(all[i]);
                }
                replay.tick(nullptr,{Sim::frame});
                assert(replay.preservePending);
                if (reachable.empty()) reachable.push_back(home);
                assert(Sim::views.size()==reachable.size());
                auto wanted = (mask & (1u<<target)) ? reachable.front() : all[target];
                for(size_t i=0;i<reachable.size();++i) {
                    assert(Sim::views[i].path==reachable[i]);
                    if (Sim::views[i].handle==Sim::selected) assert(reachable[i]==wanted);
                }
                replay.settleUntil=0;
                replay.tick(nullptr,{Sim::frame});
                assert(!replay.settling());
                replay.tick(nullptr,{});
                assert(loadSession(file.c_str(),selected)==all && selected==target);
                Sim::open(home);
                replay.tick(nullptr,{Sim::frame});
                assert(replay.snapshot==all && replay.activeIndex==target);
            }
        }
    }
    for(bool userChange:{false,true}) {
        assert(saveSession(file.c_str(),all,2));
        Session replay(file,true,L"Software\\Test-ExplorerTabMemory-EmptyKey");
        Sim::open(all[2]);
        Sim::inPlace=true;
        if(userChange) Sim::userDestination=L"C:\\Other";
        replay.tick(nullptr,{Sim::frame});
        if(userChange) {
            assert(replay.preservePending && Sim::views.size()==1);
            assert(Sim::views[0].path==Sim::userDestination);
        } else {
            assert(!replay.preservePending && replay.activeIndex==2 && replay.snapshot==all);
        }
    }
    puts("120 missing-folder and reconnection cases, in-place navigation and user takeover passed");
    return 0;
}

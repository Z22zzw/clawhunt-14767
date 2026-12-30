#include "Roofline.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRooflineRulesReplay, "Arcade.Roofline.RulesReplay",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FRooflineRulesReplay::RunTest(const FString& Parameters)
{
    using Studio::Game;
    using Studio::Keys;
    using Studio::Pad;
    int32 SeenCases = 0;
    bool bAllPassed = true;
    const auto VerifyStep = [&](bool bResult, const char* Label)
    {
        ++SeenCases;
        bAllPassed &= TestTrue(UTF8_TO_TCHAR(Label), bResult);
    };
    Game a;Pad p;Keys b{};b.enter=true;p.next(a,b);b={};b.up=true;
    for(int i=0;i<75;i++)p.next(a,b);
    VerifyStep(a.speed>17&&a.meters>10,"acceleration");
    b={};b.down=true;p.next(a,b);VerifyStep(a.speed<18,"braking");
    b.p=true;float old=a.meters;p.next(a,b);VerifyStep(p.pause&&a.meters==old,"frozen");
    a=Game();a.pos=1.04f;a.speed=52;a.step({},{});VerifyStep(a.crashes==1&&a.penalty==65&&a.speed<30,"rail cost");
    a.pos=1.05f;a.step({},{});VerifyStep(a.crashes==1,"collision cooldown");
    a=Game();a.meters=224.99f;a.speed=52;a.pos=.55f;a.step({},{});VerifyStep(a.penalty==122&&a.gate==1&&a.gatesOK==0,"miss gate");
    a=Game();a.meters=159.99f;a.pos=a.lane(0);a.speed=58;a.step({},{});VerifyStep(a.ramps==1&&a.air>0&&a.boost==76,"launch");
    a=Game();a.speed=40;b={};b.right=true;b.space=true;a.step(b,{});VerifyStep(a.skid&&a.vx>0,"drift");
    b={};b.j=true;a.step(b,{});VerifyStep(a.burst>0&&a.boost==25,"boost paid once");
    a=Game();a.tick=4799;a.step({},{});VerifyStep(a.over&&!a.won,"timeout");
    a=Game();a.gate=15;a.gatesOK=11;a.meters=3599.9f;a.speed=62;a.step({},{});VerifyStep(a.over&&!a.won,"12 not enough");
    a=Game();p=Pad();p.start=true;int ReplayBudget = 12000;
    while(!a.over && ReplayBudget-- > 0) { p.next(a,a.demo()); }
    if(!a.over) { AddError(TEXT("Replay exceeded 12000 simulation ticks")); return false; }
    VerifyStep(a.won&&a.gate==16&&a.gatesOK>=13,"two lap replay");
    b={};b.r=true;p.next(a,b);VerifyStep(!a.over&&a.meters==0,"restart");
    const bool bComplete = TestEqual(TEXT("Independent rule case count"), SeenCases, 13);
    return bAllPassed && bComplete;
}
#endif

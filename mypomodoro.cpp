#include <iostream>
#include <unistd.h>
#include <string>
#include <sstream>
#include <iomanip>

#include "mypomodoro.h"

void PomodoroIO::ClearScreen()
{
    std::cout << "\033[2J\033[1;1H";
}

void PomodoroIO::PlayBell()
{
    int ret;
    ret = system("(speaker-test -t sine -f 244 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    ret += system("(speaker-test -t sine -f 444 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    ret += system("(speaker-test -t sine -f 644 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    ret += system("(speaker-test -t sine -f 844 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    ret += system("(speaker-test -t sine -f 644 1>/dev/null)& pid=$!; sleep 0.3s; kill -9 $pid");
    if (ret) {
        std::cerr << "Error playing a bell indicator";
    }
}

std::string PomodoroIO::RemainingTimeFormat(uint32_t remaining_time)
{
    std::stringstream _s;

    const auto hours = remaining_time / 3600;
    remaining_time %= 3600;
    const auto minutes = remaining_time / 60;
    remaining_time %= 60;
    const auto seconds = remaining_time;

    if (hours) {
        _s << std::setw(2) << std::to_string(hours) << "h ";
    }
    if (hours || minutes) {
        _s << std::setw(2) << std::to_string(minutes) << "min ";
    }
    _s << std::setw(2) << std::to_string(seconds) << "s";
    return _s.str();
}

std::string PomodoroIO::Padding(uint32_t remaining_time)
{
    uint32_t padding_size = 0;

    auto hours = remaining_time / 3600;
    if (hours) {
        padding_size = 18;
    }

    remaining_time %= 3600;
    auto minutes = remaining_time / 60;
    if (!padding_size && minutes) {
        padding_size = 20;
    }

    if (!padding_size) {
        padding_size = 22;
    }

    // padding when only the seconds are being shown
    return std::string(padding_size, ' ');
}

void PomodoroIO::ShowMessage(std::string s, unsigned int remaining)
{
    ClearScreen();

    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅" << std::endl;
    std::cout << "🍅 🍅 🍅 🍅 🍅   Pomodoro   app   🍅 🍅 🍅 🍅 🍅" << std::endl;
    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅" << std::endl;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;

    std::cout << s << std::endl;

    if (remaining) {
        std::cout << std::endl;
        std::cout << Padding(remaining) << RemainingTimeFormat(remaining) << std::endl;
    }

    else {
        std::cout << std::endl;
        std::cout << std::endl;
    }
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅";
    std::cout.flush();
}

Pomodoro::PomodoroFSM::PomodoroStep Pomodoro::PomodoroFSM::GetNextFSMStep()
{
    switch (s) {
        case PomodoroStep::initial:
            return PomodoroStep::active;

        case PomodoroStep::active:
            Transition();
            return PomodoroStep::rest;

        case PomodoroStep::rest:
            Transition();
            return PomodoroStep::active;

        default:
            std::cerr << "Invalid pomodoro step. Restarting" << std::endl;
            return PomodoroStep::initial;
    }
}

void Pomodoro::PomodoroFSM::RunInitialState()
{
    PomodoroIO::ShowMessage("    ⌚ ⌚    Starting Pomodoro App     ⌚ ⌚");
}

void Pomodoro::PomodoroFSM::RunActiveState()
{
    PomodoroIO::ShowMessage("    💪 💪    It is now time to focus   💪 💪", t);
}

void Pomodoro::PomodoroFSM::RunRestState()
{
    PomodoroIO::ShowMessage("    😌 😌    It is now time to rest    😌 😌", t);
}

void Pomodoro::PomodoroFSM::Transition()
{
    PomodoroIO::PlayBell();
}

void Pomodoro::PomodoroFSM::RunFSMStep()
{
    switch (s) {

        case PomodoroStep::initial:
            RunInitialState();
            break;

        case PomodoroStep::active:
            RunActiveState();
            break;

        case PomodoroStep::rest:
            RunRestState();
            break;

        default:
            std::cerr << "Invalid pomodoro step." << std::endl;
    }
}

Pomodoro::PomodoroFSM::PomodoroFSM()
{
    s = PomodoroStep::initial;
    t = 0;
}

void Pomodoro::PomodoroFSM::NextStep()
{
    s = GetNextFSMStep();
}

void Pomodoro::PomodoroFSM::Run(const bool ascii_app)
{
    if (ascii_app) {
        RunFSMStep();
    }
    t--;
}

Pomodoro::PomodoroFSM::PomodoroStep Pomodoro::PomodoroFSM::GetCurrentStep()
{
    return s;
}

time_t Pomodoro::PomodoroFSM::GetTimer() const
{
    return t;
}

void Pomodoro::PomodoroFSM::SetTimer(const time_t _t)
{
    t = _t;
}

Pomodoro::Pomodoro(const unsigned int _focus_time, const unsigned int _rest_time,
                   const unsigned int _cycles, const bool _ascii_app)
    : focus_time(_focus_time),
      rest_time(_rest_time),
      cycles(_cycles),
      ascii_app(_ascii_app),
      timer(0)
{
    fsm = PomodoroFSM();
    fsm.SetTimer(focus_time);
    infinite_pomodoro = (cycles == 0);
}

time_t Pomodoro::GetRemainingTime() const
{
    return fsm.GetTimer();
}
void Pomodoro::Tick()
{
    fsm.Run(ascii_app);
    timer++;

    auto step = fsm.GetCurrentStep();
    if (step == PomodoroFSM::PomodoroStep::initial) {
        fsm.NextStep();
        step = fsm.GetCurrentStep();
        timer = 0;
    }

    if (step == PomodoroFSM::PomodoroStep::active && timer >= focus_time) {
        fsm.NextStep();
        fsm.SetTimer(rest_time);
        timer = 0;
        cycles--;
    }
    if (step == PomodoroFSM::PomodoroStep::rest && timer >= rest_time) {
        fsm.NextStep();
        fsm.SetTimer(focus_time);
        timer = 0;
        cycles--;
    }
}

Pomodoro::PomodoroFSM::PomodoroStep Pomodoro::currentStep()
{
    return fsm.GetCurrentStep();
}

bool Pomodoro::HasEnded()
{
    if (infinite_pomodoro) {
        return false;
    }

    return (cycles <= 0);
}

void Pomodoro::Run()
{
    while (!HasEnded()) {
        sleep(1);
        Tick();
    }
}

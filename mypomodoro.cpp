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
    system("(speaker-test -t sine -f 244 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    system("(speaker-test -t sine -f 444 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    system("(speaker-test -t sine -f 644 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    system("(speaker-test -t sine -f 844 1>/dev/null)& pid=$!; sleep 0.2s; kill -9 $pid");
    system("(speaker-test -t sine -f 644 1>/dev/null)& pid=$!; sleep 0.3s; kill -9 $pid");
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

    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅" << std::endl;
    std::cout << "🍅 🍅 🍅 🍅 🍅   Pomodoro   app   🍅 🍅 🍅 🍅" << std::endl;
    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅" << std::endl;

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
    std::cout << "🍅 🍅 🍅 🍅 🍅 🍅 🍅 🍅  🍅 🍅 🍅 🍅 🍅 🍅 🍅";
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

void Pomodoro::PomodoroFSM::Run()
{
    RunFSMStep();
    t--;
}

Pomodoro::PomodoroFSM::PomodoroStep Pomodoro::PomodoroFSM::GetCurrentStep()
{
    return s;
}

void Pomodoro::PomodoroFSM::SetTimer(const time_t _t)
{
    t = _t;
}

Pomodoro::Pomodoro(const unsigned int _active_time, const unsigned int _rest_time,
                   const unsigned int _cycles)
    : active_time(_active_time), rest_time(_rest_time), cycles(_cycles), timer(0)
{
    fsm = PomodoroFSM();
    fsm.SetTimer(active_time);
    infinite_pomodoro = (cycles == 0);
}

void Pomodoro::Run()
{

    while (cycles > 0 || infinite_pomodoro) {
        fsm.Run();
        sleep(1);
        timer++;

        auto step = fsm.GetCurrentStep();
        if (step == PomodoroFSM::PomodoroStep::initial) {
            fsm.NextStep();
            step = fsm.GetCurrentStep();
            timer = 0;
        }

        if (step == PomodoroFSM::PomodoroStep::active && timer >= active_time) {
            fsm.NextStep();
            fsm.SetTimer(rest_time);
            timer = 0;
            cycles--;
        }
        if (step == PomodoroFSM::PomodoroStep::rest && timer >= rest_time) {
            fsm.NextStep();
            fsm.SetTimer(active_time);
            timer = 0;
            cycles--;
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 4 && argc != 3) {
        std::cout << "Usage: " << argv[0] << " active_time rest_time [cycles]" << std::endl;
        return 1;
    }

    const unsigned int active_time = atol(argv[1]) * 60;
    const unsigned int rest_time = atol(argv[2]) * 60;
    const unsigned int cycles = (argc == 4) ? atol(argv[3]) : 0;

    auto pomodoro = Pomodoro(active_time, rest_time, cycles);
    pomodoro.Run();
}

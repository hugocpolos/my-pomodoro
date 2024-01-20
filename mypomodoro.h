#include <iostream>

namespace PomodoroIO {

void ClearScreen();
void PlayBell();
std::string RemainingTimeFormat(uint32_t remaining_time);
std::string Padding(uint32_t remaining_time);
void ShowMessage(std::string s, unsigned int remaining = 0);

}  // namespace PomodoroIO

class Pomodoro {

    class PomodoroFSM {
       public:
        enum class PomodoroStep { initial, active, rest };

       private:
        PomodoroStep s;
        time_t t;

        PomodoroStep GetNextFSMStep();

        void RunInitialState();
        void RunActiveState();
        void RunRestState();
        void Transition();
        void RunFSMStep();

       public:
        PomodoroFSM();
        ~PomodoroFSM() = default;

        void NextStep();
        void Run();
        PomodoroStep GetCurrentStep();
        void SetTimer(const time_t _t);
    };

   private:
    unsigned int active_time;
    unsigned int rest_time;
    unsigned int cycles;

    time_t timer;
    PomodoroFSM fsm;

    bool infinite_pomodoro;

   public:
    Pomodoro(const unsigned int _active_time, const unsigned int _rest_time,
             const unsigned int _cycles);
    ~Pomodoro() = default;

    void Run();
};

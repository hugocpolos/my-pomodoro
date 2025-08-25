/* #include <iostream> */
/* #include <unistd.h> */
/* #include <string> */
/* #include <sstream> */
/* #include <iomanip> */

#include "mypomodoro.h"

int main(int argc, char **argv)
{
    if (argc != 4 && argc != 3) {
        std::cout << "Usage: " << argv[0] << " focus_time rest_time [cycles]" << std::endl;
        return 1;
    }

    const unsigned int focus_time = std::atol(argv[1]) * 60;
    const unsigned int rest_time = std::atol(argv[2]) * 60;
    const unsigned int cycles = (argc == 4) ? std::atol(argv[3]) : 0;

    auto pomodoro = Pomodoro(focus_time, rest_time, cycles, true);
    pomodoro.Run();
}

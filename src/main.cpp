#include <chrono>
#include "pet_engine.hpp"
#include "display_driver.hpp"

#include <unistd.h>
#include <termios.h>
#include <iostream>
#include <thread>

char get_keyboard_input_without_blocking()
{
    struct termios oldt, newt;
    char ch = '\0';

    // Get current terminal settings
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    // Disable canonical buffering and local echo
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 0;  // Don't block waiting for characters
    newt.c_cc[VTIME] = 0; // Don't wait for a timeout

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Read a single byte from standard input
    read(STDIN_FILENO, &ch, 1);

    // Restore original terminal settings immediately
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return ch;
}

int main()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(33));
    Pet myPet;
    DisplayDriver display;

    auto last_time = std::chrono::steady_clock::now();

    bool running = true;

    while (running)
    {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<float> elapsed = current_time - last_time;
        float delta = elapsed.count();
        last_time = current_time;

        char inputChar = get_keyboard_input_without_blocking();
        if (inputChar == 'f')
        {
            myPet.feed();
        }
        if (inputChar == 'p')
        {
            myPet.play();
        }
        if (inputChar == 'q')
        {
            running = false;
        }
        myPet.update(delta);
        display.render(myPet);
    }
}
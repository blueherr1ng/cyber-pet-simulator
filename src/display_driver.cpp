#include "display_driver.hpp"
#include <iostream>

void DisplayDriver::render(const Pet &pet) const
{
    std::cout << "\033[2J\033[1;1H"; // clear terminal

    // stats or smth
    std::cout << "stats\n";
    std::cout << "=============================\n";
    std::cout << "hunger:  " << pet.getHunger() << " / 100\n";
    std::cout << "boredom: " << pet.getBoredom() << " / 100\n";

    std::cout << "Status:  ";
    switch (pet.getState())
    {
    case IDLE:
        std::cout << "idling\n";
        break;
    case EATING:
        std::cout << "eating\n";
        break;
    case PLAYING:
        std::cout << "playing\n";
        break;
    case SLEEPING:
        std::cout << "sleeping\n";
        break;
    }

    std::cout << "=============================\n";
    std::cout << "[f] feed  |  [p] play  |  [q] quit\n";
}
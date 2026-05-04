#include "GameUI.h"
#include <iostream>
using namespace std;

int main()
{
    try
    {
        // Create UI object (allocates window, fonts, game objects)
        GameUI ui;

        // Enter main game loop (blocking until window closes)
        ui.run();
    }
    catch (const exception& e)
    {
        cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
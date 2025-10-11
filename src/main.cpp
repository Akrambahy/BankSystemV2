#include <iostream>
#include <iomanip>
#include "include/ui/main/clsLoginScreen.h"
#include <filesystem>

using namespace std;

void init_paths() {
    filesystem::path exePath = filesystem::current_path();
    cout << "Current working directory: " << exePath << endl;
}

int main()
{
    init_paths();
    
    while (true)
    {
        clsLoginScreen::ShowLoginScreen();
        
    }


 return 0;
}
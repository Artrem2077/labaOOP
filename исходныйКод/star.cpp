#include "GameLauncher.h"
#include <cstdlib>
#include <ctime>



int main(){
    srand(time(nullptr));

    GameLauncher launcher;
    return launcher.run();
}

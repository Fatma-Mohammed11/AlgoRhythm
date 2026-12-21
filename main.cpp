#include <iostream>
#include "PlaybackHistory.h"
using namespace std;

int main() {
    PlaybackHistory player;

    player.play(10);
    player.undo();

    return 0;
}
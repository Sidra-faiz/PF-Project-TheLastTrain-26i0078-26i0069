#include "level.h"
int main() {
    char h[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char e[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int c[NUM_FLOORS][ROOMS_PER_FLOOR];
    loadBuildingMap("data/building.txt", h, e, c);
    return 0;
}
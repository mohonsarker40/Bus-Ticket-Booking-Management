#ifndef BUS_H
#define BUS_H

struct Bus {
    int busId;
    char busName[50];
    char route[50];
    int totalSeat;
};
void addBus();
void viewBus();
#endif // BUS_H

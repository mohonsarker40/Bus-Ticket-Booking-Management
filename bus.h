#ifndef BUS_H
#define BUS_H

struct Bus {
    int busId;
    char busName[50];
    char route[50];
    int totalSeat;

    char departureDate[20];
    char departureTime[20];
};


void addBus();
void viewBus();




#endif

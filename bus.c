//Bus File Handle
#include <stdio.h>
#include "bus.h"

void addBus(){
    struct Bus b;
    FILE *fp = fopen("data/bus.dat", "ab");

    if(fp == NULL){
        printf("Error In FILE Openning!\n");
        return;
    }

    printf("Enter Bus Id: ");
    scanf("%d", &b.busId);
    printf("Enter Bus Name: ");
    scanf(" %[^\n]", b.busName);
    printf("Enter Bus Route: ");
    scanf(" %[^\n]", b.route);
    printf("Total Seat: ");
    scanf("%d", &b.totalSeat);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);
    printf("Bus Succesfully added\n");
}


void viewBus(){
    struct Bus b;
    FILE *fp = fopen("data/bus.dat", "rb");

    if(fp == NULL){
        printf("Bus not found\n");
    }

    printf("\n---Bus Lists---\n");
    while(fread(&b, sizeof(b), 1, fp)){
        printf("BusId: %d | BusName: %s | BusRoute: %s | Seat: %d\n", b.busId, b.busName, b.route, b.totalSeat);
    }
    printf("\n==============================");
    fclose(fp);
}

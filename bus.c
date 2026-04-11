#include <stdio.h>
#include "bus.h"
#include "booking.h"

void addBus(){
    struct Bus b;
    FILE *fp = fopen("data/bus.dat", "ab+");

    if(fp == NULL){
        printf("Error In FILE Opening!\n");
        return;
    }

    // auto generate id
    struct Bus temp;
    int lastId = 0;

    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        lastId = temp.busId;
    }

    b.busId = lastId + 1;

    printf("Bus ID (Auto): %d\n", b.busId);

    printf("Enter Bus Name: ");
    scanf(" %[^\n]", b.busName);

    printf("Enter Bus Route: ");
    scanf(" %[^\n]", b.route);

    printf("Total Seat: ");
    scanf("%d", &b.totalSeat);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Bus Successfully added\n");
}


void viewBus(){
    struct Bus b;
    struct Booking bk;

    FILE *busFp = fopen("data/bus.dat", "rb");
    FILE *bookFp = fopen("data/booking.dat", "rb");

    if(busFp == NULL){
        printf("Bus not found\n");
        return;
    }

    printf("\n---Bus Lists---\n");

    while(fread(&b, sizeof(b), 1, busFp)){

        int booked = 0;

        // count booked bus seats
        if(bookFp != NULL){
            rewind(bookFp);
            while(fread(&bk, sizeof(bk), 1, bookFp)){
                if(bk.busId == b.busId){
                    booked++;
                }
            }
        }

        int remaining = b.totalSeat - booked;

        printf("BusId: %d | Name: %s | Route: %s | Total: %d | Booked: %d | Remaining: %d\n",
               b.busId, b.busName, b.route, b.totalSeat, booked, remaining);
    }

    fclose(busFp);
    if(bookFp != NULL) fclose(bookFp);

    printf("\n==============================");
}
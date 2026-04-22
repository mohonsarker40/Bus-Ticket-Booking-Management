#include <stdio.h>
#include <string.h>
#include "bus.h"
#include "booking.h"
#include "auth.h"

void addBus(){
    if(strcmp(currentUserRole, "admin") != 0){
        printf("Only admin can add bus!\n");
        return;
    }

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

    printf("Enter Departure Date (DD-MM-YYYY): ");
    scanf("%s", b.departureDate);

    printf("Enter Departure (HH:MM -24 hrs): ");
    scanf("%s", b.departureTime);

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
        printf("\nNo Bus Service Available!\n");
        return;
    }

    int found = 0;

    printf("\n================= BUS LIST ==============================\n\n");

    printf("%-5s %-12s %-40s %-15s %-10s\n",
           "ID", "Name", "Route", "Seat Left", "Total");

    printf("-----------------------------------------------------------------------------------------\n");

    while(fread(&b, sizeof(b), 1, busFp)){

        found = 1;

        int booked = 0;

        if(bookFp != NULL){
            rewind(bookFp);
            while(fread(&bk, sizeof(bk), 1, bookFp)){
                if(bk.busId == b.busId){
                    booked++;
                }
            }
        }

        int remaining = b.totalSeat - booked;

        printf("%-5d %-12s %-40s %-15d %-10d\n",
               b.busId,
               b.busName,
               b.route,
               remaining,
               b.totalSeat);
    }

    if(!found){
        printf("\nNo Bus Service Available!\n");
    }

    printf("-----------------------------------------------------------------------------------------\n");

    fclose(busFp);
    if(bookFp != NULL) fclose(bookFp);
}
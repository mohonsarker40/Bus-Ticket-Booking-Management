#include <stdio.h>
#include "booking.h"
#include "bus.h"

void bookTicket(){
    struct Booking bk;
    struct Bus b;

    FILE *fp = fopen("data/booking.dat", "ab+");
    FILE *busFp = fopen("data/bus.dat", "rb");

    if(fp == NULL || busFp == NULL){
        printf("File error\n");
        return;
    }

    // auto booking id
    struct Booking temp;
    int lastId = 0;

    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        lastId = temp.bookingId;
    }

    printf("Enter Bus Id: ");
    scanf("%d", &bk.busId);

    // checking bus exist and Also get total seat
    int found = 0, totalSeat = 0;

    while(fread(&b, sizeof(b), 1, busFp)){
        if(b.busId == bk.busId){
            found = 1;
            totalSeat = b.totalSeat;
            break;
        }
    }

    if(!found){
        printf("Invalid Bus ID!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    // counting already booked seats
    int booked = 0;
    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        if(temp.busId == bk.busId){
            booked++;
        }
    }

    int remaining = totalSeat - booked;

    if(remaining <= 0){
        printf("No seats available!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    int numSeats;
    printf("Available seats: %d\n", remaining);
    printf("How many seats you want to book: ");
    scanf("%d", &numSeats);

    if(numSeats > remaining){
        printf("Not enough seats available!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    printf("Enter Passenger name: ");
    scanf(" %[^\n]", bk.passengerName);

    for(int i = 0; i < numSeats; i++){

        printf("Enter Seat No: ");
        scanf("%d", &bk.seatNum);

        // checking seat limit 
        if(bk.seatNum > totalSeat){
            printf("Seat exceeds limit!\n");
            i--;
            continue;
        }

        // checking duplicate seat
        int duplicate = 0;
        rewind(fp);
        while(fread(&temp, sizeof(temp), 1, fp)){
            if(temp.busId == bk.busId && temp.seatNum == bk.seatNum){
                duplicate = 1;
                break;
            }
        }

        if(duplicate){
            printf("Seat already booked!\n");
            i--;
            continue;
        }

        bk.bookingId = ++lastId;

        fwrite(&bk, sizeof(bk), 1, fp);
        printf("Seat %d booked successfully\n", bk.seatNum);
    }

    fclose(fp);
    fclose(busFp);
}





void viewBooking(){
    struct Booking bk;
    FILE *fp = fopen("data/booking.dat", "rb");

    if(fp == NULL){
        printf("No booking here\n");
        return;
    }

    printf("\n---Booking List---\n");

    while(fread(&bk, sizeof(bk), 1, fp)){
        printf("BookingId: %d | BusId: %d | PassengerName: %s | SeatNo: %d\n",
               bk.bookingId, bk.busId, bk.passengerName, bk.seatNum);
    }

    printf("\n==============================");
    fclose(fp);
}
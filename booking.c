#include <stdio.h>
#include "booking.h"

void bookTicket(){
    struct Booking bk;
    FILE *fp = fopen("data/booking.dat", "ab");

    if(fp == NULL){
        printf("Booking file errror\n");
        return;
    }

    printf("Enter Booking Id: ");
    scanf("%d", &bk.bookingId);
    printf("Enter Bus Id: ");
    scanf("%d", &bk.busId);
    printf("Enter Passenger name: ");
    scanf(" %[^\n]", bk.passengerName);
    printf("Enter Seat No: ");
    scanf("%d", &bk.seatNum);

    fwrite(&bk, sizeof(bk), 1, fp);
    fclose(fp);
    printf("Ticket Succesfully booked\n");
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
        printf("BookingId: %d | BusId: %d | PassengerName: %s | SeatNo: %d\n", bk.bookingId, bk.busId, bk.passengerName, bk.seatNum);
    };
    printf("\n==============================");
    fclose(fp);
}

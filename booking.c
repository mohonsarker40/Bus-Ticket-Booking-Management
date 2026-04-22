#include <stdio.h>
#include <string.h>
#include "helper.h"
#include "booking.h"
#include "bus.h"

// =======================
// SEAT UI
// =======================
void printSeats(int seats[], int totalSeat){

    printf("\n========= Seat Layout =========\n\n");

    for(int i = 1; i <= totalSeat; i++){

        if(seats[i] == 1) printf(" X ");
        else if(seats[i] == 2) printf(" * ");
        else printf("%2d ", i);

        if(i % 2 == 0) printf("   ");
        if(i % 4 == 0) printf("\n");
    }

    printf("\n");
}


// =======================
// BOOK TICKET
// =======================
void bookTicket(){

    char inputRoute[50];
    char inputDate[20];

    struct Booking bk, temp;
    struct Bus b;

    FILE *fp = fopen("data/booking.dat", "ab+");
    FILE *busFp = fopen("data/bus.dat", "rb");

    if(fp == NULL || busFp == NULL){
        printf("No Service Available!\n");
        return;
    }

    int lastId = 0;

    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        lastId = temp.bookingId;
    }

    printf("Enter Route: ");
    scanf(" %[^\n]", inputRoute);

    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%s", inputDate);

    printf("\n================= AVAILABLE BUSES =================\n\n");

    printf("%-5s %-12s %-10s %-10s\n",
        "ID", "Name", "Time", "Seats");

    printf("----------------------------------------------------\n");

    int found = 0;

    rewind(busFp);

    while(fread(&b, sizeof(b), 1, busFp)){

        if(formatString(b.route, inputRoute) &&
        formatString(b.departureDate, inputDate)){

            int booked = 0;
            rewind(fp);

            while(fread(&temp, sizeof(temp), 1, fp)){
                if(temp.busId == b.busId){
                    booked++;
                }
            }

            int remaining = b.totalSeat - booked;

            if(remaining > 0){
                found = 1;

                printf("%-5d %-12s %-10s %-10d\n",
                    b.busId,
                    b.busName,
                    b.departureTime,
                    remaining);
            }
        }
    }

    printf("----------------------------------------------------\n");

    if(!found){
        printf("\nNo Bus Available!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    int selectedBusId;
    printf("\nSelect Bus ID: ");
    scanf("%d", &selectedBusId);

    int totalSeat = 0;
    int valid = 0;

    rewind(busFp);

    while(fread(&b, sizeof(b), 1, busFp)){
        if(b.busId == selectedBusId){
            totalSeat = b.totalSeat;
            valid = 1;
            break;
        }
    }

    if(!valid){
        printf("Invalid Bus!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    int seats[200] = {0};

    rewind(fp);
    while(fread(&temp, sizeof(temp), 1, fp)){
        if(temp.busId == selectedBusId){
            seats[temp.seatNum] = 1;
        }
    }

    int booked = 0;
    for(int i = 1; i <= totalSeat; i++){
        if(seats[i] == 1) booked++;
    }

    int remaining = totalSeat - booked;

    printf("\nAvailable seats: %d\n", remaining);
    printf("How many seats you want to book: ");

    int numSeats;
    scanf("%d", &numSeats);

    if(numSeats > remaining){
        printf("Not enough seats!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    printf("Enter Passenger Name: ");
    scanf(" %[^\n]", bk.passengerName);

    bk.busId = selectedBusId;

    // show layout
    printSeats(seats, totalSeat);

    int selectedSeats[50];
    int bookedSeats[50];   // <-- store successful bookings
    int count = 0;
    int successCount = 0;

    printf("\nSelect Seat No: ");

    while(count < numSeats){
        int s;
        scanf("%d", &s);

        if(s <= 0 || s > totalSeat){
            printf("Invalid seat!\n");
            continue;
        }

        if(seats[s] == 1){
            printf("Seat %d already booked!\n", s);
            continue;
        }

        if(seats[s] == 2){
            printf("Seat %d already selected!\n", s);
            continue;
        }

        seats[s] = 2;
        selectedSeats[count++] = s;

        printSeats(seats, totalSeat);
    }

    // confirm
    char confirm[20];
    printf("\nType 'confirm' to book: ");
    scanf("%s", confirm);

    if(strcmp(confirm, "confirm") != 0){
        printf("Booking Cancelled!\n");
        fclose(fp);
        fclose(busFp);
        return;
    }

    // save bookings
    for(int i = 0; i < count; i++){

        int seat = selectedSeats[i];

        bk.seatNum = seat;
        bk.bookingId = ++lastId;

        fwrite(&bk, sizeof(bk), 1, fp);

        bookedSeats[successCount++] = seat;
    }

    // 🔥 FINAL OUTPUT (MAIN FIX)
    printf("\nSeat ");
    for(int i = 0; i < successCount; i++){
        printf("%d ", bookedSeats[i]);
    }
    printf("booked!\n");

    printf("\nBooking Completed Successfully!\n");

    fclose(fp);
    fclose(busFp);
}


void viewBooking(){

    struct Booking bk;
    struct Bus b;

    FILE *bookFp = fopen("data/booking.dat", "rb");
    FILE *busFp  = fopen("data/bus.dat", "rb");

    if(bookFp == NULL){
        printf("\nNo Booking Data Found!\n");
        return;
    }

    if(busFp == NULL){
        printf("\nNo Bus Data Found!\n");
        fclose(bookFp);
        return;
    }

    int found = 0;

    printf("\n======= Booking List ======\n\n");

    while(fread(&b, sizeof(b), 1, busFp)){

        int hasBooking = 0;

        rewind(bookFp);
        while(fread(&bk, sizeof(bk), 1, bookFp)){
            if(bk.busId == b.busId){
                hasBooking = 1;
                break;
            }
        }

        if(!hasBooking) continue;

        found = 1;

        printf("Bus: %s (ID:%d)\n", b.busName, b.busId);
        printf("-----------------------------------------------------------------\n");

        rewind(bookFp);

        // group seats by passenger
        struct {
            char name[50];
            int seats[100];
            int count;
        } group[50];

        int gCount = 0;

        while(fread(&bk, sizeof(bk), 1, bookFp)){

            if(bk.busId == b.busId){

                int foundGroup = 0;

                for(int i = 0; i < gCount; i++){
                    if(strcmp(group[i].name, bk.passengerName) == 0){
                        group[i].seats[group[i].count++] = bk.seatNum;
                        foundGroup = 1;
                        break;
                    }
                }

                if(!foundGroup){
                    strcpy(group[gCount].name, bk.passengerName);
                    group[gCount].seats[0] = bk.seatNum;
                    group[gCount].count = 1;
                    gCount++;
                }
            }
        }

        // print grouped result
        for(int i = 0; i < gCount; i++){

            printf("Passenger: %-10s | Seat: ", group[i].name);

            for(int j = 0; j < group[i].count; j++){
                printf("%d", group[i].seats[j]);

                if(j != group[i].count - 1){
                    printf(" ");
                }
            }

            printf("\n");
        }

        printf("\n");
    }

    if(!found){
        printf("No Booking Found!\n");
    }

    fclose(bookFp);
    fclose(busFp);
}
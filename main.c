#include <stdio.h>
#include <string.h>
#include "bus.h"
#include "booking.h"
#include "auth.h"
#include <stdlib.h>

int main()
{
    // ensure data folder exists (safe check optional)
    FILE *fp = fopen("data/user.dat", "rb");

    if(fp == NULL){
        seedAdmin(); // first time only
    } else {
        fclose(fp);
    }

    loginOrRegister();

    int MyChoice;

    if(strcmp(currentUserRole, "admin") == 0){
        printf("\n[ADMIN MODE]\n");
    } else {
        printf("\n[USER MODE]\n");
    }

    do{
        printf("\n==============================");

        if(strcmp(currentUserRole, "admin") == 0){
            printf("\n1. Add A Bus");
        }

        printf("\n2. Book A Ticket");
        printf("\n3. View All Bus");
        printf("\n4. View All Bookings");

        if(strcmp(currentUserRole, "admin") == 0){
            printf("\n5. View All Users");
        }

        printf("\n0. Exit");
        printf("\n\nSelect option: ");
        scanf("%d", &MyChoice);

        switch(MyChoice){

            case 1:
                if(strcmp(currentUserRole, "admin") == 0){
                    addBus();
                } else {
                    printf("Access Denied!\n");
                }
                break;

            case 2:
                bookTicket();
                break;

            case 3:
                viewBus();
                break;

            case 4:
                viewBooking();
                break;

            case 5:
                if(strcmp(currentUserRole, "admin") == 0){
                    viewAllUsers();
                } else {
                    printf("Access Denied!\n");
                }
                break;

            case 0:
                printf("Exit...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (MyChoice != 0);

    return 0;
}
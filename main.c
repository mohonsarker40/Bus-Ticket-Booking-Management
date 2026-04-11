#include <stdio.h>
#include "bus.h"
#include "booking.h"
#include <stdlib.h>
#include "auth.h"

int main()
{
    loginOrRegister();
    int MyChoice;

    do{
        printf("\n==============================");
        printf("\n1. Add A Bus");
        printf("\n2. Book A Ticket");
        printf("\n3. View All Bus");
        printf("\n4. View All Bookings");
        printf("\n0. Exit");
        printf("\n\nSelect option: ");
        scanf("%d", &MyChoice);

        switch(MyChoice){
            case 1: addBus();
            break;
            case 2: bookTicket();
            break;
            case 3: viewBus();
            break;
            case 4: viewBooking();
            break;
            case 0: printf("Exit\n");
            break;
            default: printf("Invalid\n");
        }
    } while (MyChoice != 0);
    return 0;
}

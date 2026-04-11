#ifndef BOOKING_H
#define BOOKING_H

struct Booking {
    int bookingId;
    int busId;
    char passengerName[50];
    int seatNum;
};


void bookTicket();
void viewBooking();



#endif

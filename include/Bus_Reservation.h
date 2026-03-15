#ifndef BUS_RESERVATION_H
#define BUS_RESERVATION_H

#include "Standard_Types.h"

/* ── Bus structure ── */
typedef struct Bus {
    int   busNumber;
    char  source[50];
    char  destination[50];
    int   totalSeats;
    int   availableSeats;
    float fare;
} Bus;

/* ── User structure ── */
typedef struct User {
    char username[50];
    char password[50];
} User;

/* ── Passenger structure ── */
typedef struct Passenger {
    char name[50];
    int  age;
    int  busNumber;
    int  seatNumber;
} Passenger;

/* ── Prototypes ── */
s32  loginUser     (User users[], u32 numUsers, char username[], char password[]);
void bookTicket    (Bus buses[], u32 numBuses, Passenger passengers[], u32 *numPassengers);
void cancelTicket  (Bus buses[], u32 numBuses, Passenger passengers[], u32 *numPassengers);
void checkBusStatus(Bus buses[], u32 numBuses);

#endif /* BUS_RESERVATION_H */

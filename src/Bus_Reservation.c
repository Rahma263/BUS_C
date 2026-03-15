#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/Bus_Reservation.h"

#define MAX_SEATS 40

/* ────────────────────────────────────────────
 * loginUser
 * Searches the users array for a matching
 * username and password.
 * Returns index if found, -1 if not found.
 * ──────────────────────────────────────────── */
s32 loginUser(User users[], u32 numUsers, char username[], char password[])
{
    for (u32 i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0)
        {
            return (s32)i; /* match found → return index */
        }
    }
    return -1; /* no match found */
}

/* ────────────────────────────────────────────
 * bookTicket
 * Asks for bus number, name, and age.
 * Assigns a seat and saves the passenger.
 * ──────────────────────────────────────────── */
void bookTicket(Bus buses[], u32 numBuses, Passenger passengers[], u32 *numPassengers)
{
    int busNumber;
    printf("\nEnter bus number to book: ");
    scanf("%d", &busNumber);

    for (u32 i = 0; i < numBuses; i++)
    {
        if (buses[i].busNumber == busNumber)
        {
            /* check if seats are available */
            if (buses[i].availableSeats > 0)
            {
                Passenger p;

                printf("Enter your name: ");
                scanf("%s", p.name);

                printf("Enter your age: ");
                scanf("%d", &p.age);

                /* assign seat number and link to bus */
                p.busNumber  = busNumber;
                p.seatNumber = buses[i].totalSeats - buses[i].availableSeats + 1;

                /* save passenger and update seat count */
                passengers[*numPassengers] = p;
                (*numPassengers)++;
                buses[i].availableSeats--;

                printf("\nTicket booked! Seat number: %d | Remaining seats: %d\n",
                       p.seatNumber, buses[i].availableSeats);
            }
            else
            {
                printf("\nSorry, no seats available on this bus.\n");
            }
            return;
        }
    }
    printf("\nBus number not found.\n");
}

/* ────────────────────────────────────────────
 * cancelTicket
 * Searches for a passenger by name.
 * Removes the entry and frees the seat.
 * ──────────────────────────────────────────── */
void cancelTicket(Bus buses[], u32 numBuses, Passenger passengers[], u32 *numPassengers)
{
    char name[50];
    printf("\nEnter passenger name to cancel: ");
    scanf("%s", name);

    for (u32 i = 0; i < *numPassengers; i++)
    {
        if (strcmp(passengers[i].name, name) == 0)
        {
            int busNumber = passengers[i].busNumber;

            /* free the seat on the bus */
            for (u32 j = 0; j < numBuses; j++)
            {
                if (buses[j].busNumber == busNumber)
                {
                    buses[j].availableSeats++;
                    break;
                }
            }

            /* remove passenger by shifting array */
            for (u32 k = i; k < *numPassengers - 1; k++)
            {
                passengers[k] = passengers[k + 1];
            }
            (*numPassengers)--;

            printf("\nTicket cancelled successfully for %s.\n", name);
            return;
        }
    }
    printf("\nPassenger not found.\n");
}

/* ────────────────────────────────────────────
 * checkBusStatus
 * Asks for a bus number and displays its info.
 * ──────────────────────────────────────────── */
void checkBusStatus(Bus buses[], u32 numBuses)
{
    int busNumber;
    printf("\nEnter bus number to check: ");
    scanf("%d", &busNumber);

    for (u32 i = 0; i < numBuses; i++)
    {
        if (buses[i].busNumber == busNumber)
        {
            printf("\n--- Bus Status ---\n");
            printf("Bus Number     : %d\n",   buses[i].busNumber);
            printf("Source         : %s\n",   buses[i].source);
            printf("Destination    : %s\n",   buses[i].destination);
            printf("Total Seats    : %d\n",   buses[i].totalSeats);
            printf("Available Seats: %d\n",   buses[i].availableSeats);
            printf("Fare           : %.2f\n", buses[i].fare);
            return;
        }
    }
    printf("\nBus number not found.\n");
}

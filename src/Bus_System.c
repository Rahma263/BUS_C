#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/Bus_Reservation.h"
#include "../include/Bus_System.h"

/* ────────────────────────────────────────────
 * displayMainMenu
 * Shown when no user is logged in.
 * ──────────────────────────────────────────── */
void displayMainMenu(void)
{
    printf("\n============================\n");
    printf("   Bus Reservation System   \n");
    printf("============================\n");
    printf("1. Login\n");
    printf("2. Exit\n");
    printf("Enter choice: ");
}

/* ────────────────────────────────────────────
 * displayUserMenu
 * Shown after a successful login.
 * ──────────────────────────────────────────── */
void displayUserMenu(void)
{
    printf("\n============================\n");
    printf("         User Menu          \n");
    printf("============================\n");
    printf("1. Book a Ticket\n");
    printf("2. Cancel a Ticket\n");
    printf("3. Check Bus Status\n");
    printf("4. Logout\n");
    printf("Enter choice: ");
}


void Bus_Reservation_System(void)
{

    User users[] = {
        {"admin", "1234"},
        {"rorty", "5678"},
        {"ahmed", "0000"}
    };


    Bus buses[] = {
        {101, "Cairo",      "Alexandria", 30, 30, 50.0f},
        {102, "Cairo",      "Aswan",      25, 25, 120.0f},
        {103, "Alexandria", "Luxor",      20, 20, 90.0f}
    };


    Passenger passengers[100];

    u32 numUsers      = 3;
    u32 numBuses      = 3;
    u32 numPassengers = 0;

    s32 loggedInIndex = -1;
    u8  running       = 1;


    while (running)
    {
        if (loggedInIndex == -1)
        {

            displayMainMenu();

            u8 choice;
            scanf("%hhu", &choice);

            if (choice == 1)
            {

                char username[50];
                char password[50];

                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);

                loggedInIndex = loginUser(users, numUsers, username, password);

                if (loggedInIndex >= 0)
                    printf("\nWelcome, %s!\n", users[loggedInIndex].username);
                else
                    printf("\nLogin failed. Please try again.\n");
            }
            else if (choice == 2)
            {

                running = 0;
            }
            else
            {
                printf("\nInvalid choice.\n");
            }
        }
        else
        {

            displayUserMenu();

            u8 choice;
            scanf("%hhu", &choice);

            switch (choice)
            {
                case 1:

                    bookTicket(buses, numBuses, passengers, &numPassengers);
                    break;

                case 2:

                    cancelTicket(buses, numBuses, passengers, &numPassengers);
                    break;

                case 3:

                    checkBusStatus(buses, numBuses);
                    break;

                case 4:

                    printf("\nLogged out successfully. Goodbye, %s!\n",
                           users[loggedInIndex].username);
                    loggedInIndex = -1;
                    break;

                default:
                    printf("\nInvalid choice. Please try again.\n");
                    break;
            }
        }
    }

    printf("\nThank you for using Bus Reservation System. Goodbye!\n");
}

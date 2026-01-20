#include <stdio.h>
#include <string.h>

// Global counters
int c = 0, b = 0, t = 0;
float balance = 0.00;

// Structure to store entry/exit time
struct TimeLog {
    int slot;
    char vNo[10];
    float entryTime;
    float exitTime;
};

// Function to check if vehicle number already exists
int vehicle_exists(struct TimeLog timeLog[3][5], char vno[]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (strcmp(timeLog[i][j].vNo, vno) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to handle vehicle entry
void entry(int parking_lot[3][5], struct TimeLog timeLog[3][5], char vno[],
           char uservehicle[6], float entryTime, int slot) {
    char vehicletypes[3][6] = {"car", "bike", "truck"};

    if (strcmp(uservehicle, vehicletypes[0]) == 0) {
        c++;
        balance += 20;
        printf("Vehicle Type: Car | Vehicle no: %s | Arrival Time: %.2f\n", vno, entryTime);
    } else if (strcmp(uservehicle, vehicletypes[1]) == 0) {
        b++;
        balance += 10;
        printf("Vehicle Type: Bike | Vehicle no: %s | Arrival Time: %.2f\n", vno, entryTime);
    } else if (strcmp(uservehicle, vehicletypes[2]) == 0) {
        t++;
        balance += 30;
        printf("Vehicle Type: Truck | Vehicle no: %s | Arrival Time: %.2f\n", vno, entryTime);
    } else {
        printf("Unknown vehicle type: %s\n", uservehicle);
        return;
    }

    int row = slot / 5;
    int col = slot % 5;

    parking_lot[row][col] = 1; // Mark slot as occupied
    strcpy(timeLog[row][col].vNo, vno);
    timeLog[row][col].slot = slot;
    timeLog[row][col].entryTime = entryTime;
    timeLog[row][col].exitTime = 0;

    printf("Slot %d reserved for Vehicle.No %s.\n", slot, vno);
}

// Function to handle vehicle exit
void vehicleExit(int parking_lot[3][5], struct TimeLog timeLog[3][5],int slot, float exitTime ,char uservehicle[6]) {
    float toPay;
    char vehicletypes[3][6] = {"car", "bike", "truck"};
    if (slot < 0 || slot >= 15) {
        printf("Invalid slot %d\n", slot);
        return;
    }

    int row = slot / 5;
    int col = slot % 5;

    if (parking_lot[row][col] == 0) {
        printf("Slot %d is already empty.\n", slot);
        return;
    }
    if (strcmp(uservehicle, vehicletypes[0]) == 0) {
        toPay=20.00;
    } else if (strcmp(uservehicle, vehicletypes[1]) == 0) {
        toPay=10.00;
    } else if (strcmp(uservehicle, vehicletypes[2]) == 0) {
       toPay=30.00;
    } 
    

    timeLog[row][col].exitTime = exitTime;
    printf("Vehicle.No %s exited from slot %d | Entry: %.2f | Exit: %.2f | amount : %.2f\n",
           timeLog[row][col].vNo, slot, timeLog[row][col].entryTime, exitTime, toPay);

    parking_lot[row][col] = 0;
    strcpy(timeLog[row][col].vNo, ""); // Clear vehicle number
}

// Report function
int report(int parking_lot[3][5]) {
    int count = 0;
    float SlotUsagePercentage;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            if (parking_lot[i][j] != 0) {
                count++;
            }
        }
    }

    SlotUsagePercentage = (count / 15.0) * 100.0;
    printf("\n------ REPORT ------\n");
    printf("Total Cars Parked: %d\n", c);
    printf("Total Bikes Parked: %d\n", b);
    printf("Total Trucks Parked: %d\n", t);
    printf("Total Revenue: %.2f\n", balance);
    printf("Current Slot Usage: %.2f%%\n", SlotUsagePercentage);
    printf("--------------------\n");

    return 0;
}

// Function to display free slots in table format
void show_free_slots(int parking_lot[3][5]) {
    printf("\nFree Parking Slots:\n");
    printf("------------------------------\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {
            int slot = i * 5 + j;
            if (parking_lot[i][j] == 0) {
                printf("Slot %2d: FREE\t", slot);
            } else {
                printf("Slot %2d: OCCUPIED\t", slot);
            }
        }
        printf("\n");
    }
    printf("------------------------------\n");
}

// Main function
int main() {
    int choice = 0, slot;
    int parking_lot[3][5] = {0};
    struct TimeLog timeLog[3][5] = {0};
    float entryTime, exitTime;
    char uservehicle[6];
    char vno[8];

    do {
        printf("\n========= MENU OPTIONS =========\n");
        printf("1. Entry\n");
        printf("2. Exit\n");
        printf("3. Report\n");
        printf("4. Exit Program\n");
        printf("================================\n");

        show_free_slots(parking_lot);

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter vehicle type (car/bike/truck), entry time, and vehicle number (e.g., KA123456): ");
                scanf("%5s %f %8s", uservehicle, &entryTime, vno);

                if (vehicle_exists(timeLog, vno)) {
                    printf("Vehicle number %s is already parked!\n", vno);
                    break;
                }

                printf("Enter parking slot number (0–14): ");
                scanf("%d", &slot);

                if (slot >= 0 && slot < 15) {
                    if (parking_lot[slot / 5][slot % 5] == 0) {
                        entry(parking_lot, timeLog, vno, uservehicle, entryTime, slot);
                    } else {
                        printf("Slot %d is already occupied!\n", slot);
                    }
                } else {
                    printf("Invalid slot number!\n");
                }
                break;

            case 2:
                printf("Enter slot number and exit time: ");
                scanf("%d %f", &slot, &exitTime);
                vehicleExit(parking_lot, timeLog, slot, exitTime,uservehicle);
                break;

            case 3:
                report(parking_lot);
                break;

            case 4:
                printf("Exiting system...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
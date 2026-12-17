
#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10

/* EXTERN storage class */
extern int totalSlots;
int totalSlots = MAX_SLOTS;

/* UNION */
union VehicleID
{
    char mobile[15];
    int passID;
};

/* STRUCTURE 1 */
struct Vehicle
{
    char number[20];
    int idType;
    union VehicleID id;
    int occupied;
};

/* STRUCTURE 2 */
struct ParkingSlot
{
    int slotNumber;
    int available;
};

/* STRUCTURE 3 */
struct ParkingRecord
{
    char vehicleNumber[20];
    int slotNumber;
    int hours;
    float fee;
    char status[10];
};

struct Vehicle vehicles[MAX_SLOTS];
struct ParkingSlot slots[MAX_SLOTS];

FILE *fp;

/* STATIC storage class */
static int totalEntries = 0;
static int totalExits = 0;

/* Find vehicle */
int findVehicle(char number[])
{
    register int i;

    for(i = 0; i < totalSlots; i++)
    {
        if(vehicles[i].occupied == 1 &&
           strcmp(vehicles[i].number, number) == 0)
            return i;
    }

    return -1;
}

/* Allocate parking slot */
int allocateSlot()
{
    int i;

    for(i = 0; i < totalSlots; i++)
    {
        if(slots[i].available == 1)
            return i;
    }

    return -1;
}

/* Vehicle entry */
void vehicleEntry()
{
    int position, choice;
    struct Vehicle *p;

    char number[20];

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    if(findVehicle(number) != -1)
    {
        printf("\nVehicle Already Parked!\n");
        return;
    }

    position = allocateSlot();

    if(position == -1)
    {
        printf("\nParking is Full!\n");
        return;
    }

    p = &vehicles[position];

    strcpy(p->number, number);

    printf("\n1. Mobile Number");
    printf("\n2. Parking Pass ID");
    printf("\nChoose ID Type: ");
    scanf("%d", &choice);

    if(choice == 1)
    {
        p->idType = 1;
        printf("Enter Mobile Number: ");
        scanf("%14s", p->id.mobile);
    }
    else if(choice == 2)
    {
        p->idType = 2;
        printf("Enter Parking Pass ID: ");
        scanf("%d", &p->id.passID);
    }
    else
    {
        printf("\nInvalid ID Type!\n");
        return;
    }

    p->occupied = 1;
    slots[position].available = 0;

    totalEntries++;

    fp = fopen("parking_records.txt", "a");

    if(fp != NULL)
    {
        fprintf(fp, "ENTRY: Vehicle %s, Slot %d\n",
                p->number, position + 1);
        fclose(fp);
    }

    printf("\nVehicle Entry Successful!");
    printf("\nAllocated Slot: %d\n", position + 1);
}

/* Display slots */
void displaySlots()
{
    int i, available = 0;

    printf("\n========== PARKING STATUS ==========\n");

    for(i = 0; i < totalSlots; i++)
    {
        printf("\nSlot %d: ", slots[i].slotNumber);

        if(slots[i].available == 1)
        {
            printf("Available\n");
            available++;
        }
        else
        {
            printf("Occupied - %s\n", vehicles[i].number);
        }
    }

    printf("\nAvailable Slots: %d\n", available);
    printf("Occupied Slots: %d\n", totalSlots - available);
}

/* Search vehicle */
void searchVehicle()
{
    char number[20];
    int position;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    position = findVehicle(number);

    if(position != -1)
    {
        printf("\nVehicle Found!");
        printf("\nVehicle Number: %s", vehicles[position].number);
        printf("\nParking Slot: %d\n", position + 1);

        if(vehicles[position].idType == 1)
            printf("Mobile Number: %s\n",
                   vehicles[position].id.mobile);
        else
            printf("Parking Pass ID: %d\n",
                   vehicles[position].id.passID);
    }
    else
        printf("\nVehicle Not Found!\n");
}

/* Calculate parking fee */
float calculateParkingFee(int hours)
{
    auto float fee;

    if(hours <= 0)
        return 0;

    if(hours == 1)
        fee = 20;
    else
        fee = 20 + (hours - 1) * 10;

    return fee;
}

/* Vehicle exit */
void vehicleExit()
{
    char number[20];
    int position, hours;
    float fee;

    struct Vehicle *p;
    struct ParkingRecord record;

    printf("\nEnter Vehicle Number: ");
    scanf("%19s", number);

    position = findVehicle(number);

    if(position == -1)
    {
        printf("\nVehicle Not Found!\n");
        return;
    }

    p = &vehicles[position];

    printf("\nEnter Parking Duration in Hours: ");
    scanf("%d", &hours);

    if(hours <= 0)
    {
        printf("\nInvalid Duration!\n");
        return;
    }

    fee = calculateParkingFee(hours);

    strcpy(record.vehicleNumber, p->number);
    record.slotNumber = position + 1;
    record.hours = hours;
    record.fee = fee;
    strcpy(record.status, "EXIT");

    printf("\n========== PARKING BILL ==========");
    printf("\nVehicle: %s", record.vehicleNumber);
    printf("\nSlot: %d", record.slotNumber);
    printf("\nHours: %d", record.hours);
    printf("\nFee: Rs. %.2f\n", record.fee);

    fp = fopen("parking_records.txt", "a");

    if(fp != NULL)
    {
        fprintf(fp,
                "EXIT: Vehicle %s, Slot %d, Hours %d, Fee Rs. %.2f\n",
                record.vehicleNumber, record.slotNumber,
                record.hours, record.fee);
        fclose(fp);
    }

    p->occupied = 0;
    slots[position].available = 1;

    totalExits++;

    printf("\nVehicle Exited Successfully!");
    printf("\nSlot Released!\n");
}

/* Display parking history */
void displayRecords()
{
    char line[200];

    fp = fopen("parking_records.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Records Found!\n");
        return;
    }

    printf("\n========== PARKING HISTORY ==========\n");

    while(fgets(line, sizeof(line), fp) != NULL)
        printf("%s", line);

    fclose(fp);
}

/* Parking report */
void parkingReport()
{
    int i, occupied = 0;

    for(i = 0; i < totalSlots; i++)
    {
        if(slots[i].available == 0)
            occupied++;
    }

    printf("\n========== PARKING REPORT ==========");
    printf("\nTotal Slots: %d", totalSlots);
    printf("\nOccupied Slots: %d", occupied);
    printf("\nAvailable Slots: %d", totalSlots - occupied);
    printf("\nTotal Entries: %d", totalEntries);
    printf("\nTotal Exits: %d\n", totalExits);
}

/* MAIN FUNCTION */
int main()
{
    int i, choice;

    /* Initialize parking slots */
    for(i = 0; i < totalSlots; i++)
    {
        slots[i].slotNumber = i + 1;
        slots[i].available = 1;
        vehicles[i].occupied = 0;
    }

    do
    {
        printf("\n====================================");
        printf("\n   SMART PARKING MANAGEMENT SYSTEM");
        printf("\n====================================");

        printf("\n1. Vehicle Entry");
        printf("\n2. Display Parking Slots");
        printf("\n3. Search Vehicle");
        printf("\n4. Vehicle Exit and Billing");
        printf("\n5. Display Parking History");
        printf("\n6. Parking Report");
        printf("\n7. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: vehicleEntry(); break;
            case 2: displaySlots(); break;
            case 3: searchVehicle(); break;
            case 4: vehicleExit(); break;
            case 5: displayRecords(); break;
            case 6: parkingReport(); break;
            case 7:
                printf("\nThank You!\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 7);

    return 0;
}


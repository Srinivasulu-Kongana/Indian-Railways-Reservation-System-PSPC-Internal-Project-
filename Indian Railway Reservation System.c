#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_TRAINS 100
#define MAX_PASSENGERS 500
#define MAX_ORDERS 500
typedef struct {
    int train_no;
    char train_name[50];
    char source[50];
    char destination[50];
    int sleeper_seats;
    int ac_seats;
    int seater_seats;
    float sleeper_fare;
    float ac_fare;
    float seater_fare;
} Train;
typedef struct {
    char pnr[11];
    char name[50];
    int age;
    char gender;
    int train_no;
    char class_type[20];
    float fare;
    char date_of_journey[15];
    int seat_number;
} Passenger;
typedef struct {
    char pnr[11];
    char food_item[50];
    float price;
    char delivery_station[50];
    int delivered;
} FoodOrder;

Train trains[MAX_TRAINS];
Passenger passengers[MAX_PASSENGERS];
FoodOrder food_orders[MAX_ORDERS];

int train_count = 0;
int passenger_count = 0;
int food_order_count = 0;

void add_train();
void modify_train();
void display_trains();
void book_ticket();
void cancel_ticket();
void display_passengers();
void save_data();
void load_data();
void generate_random_pnr(char *pnr);
int get_next_seat_number(int train_no, const char *class_type);
void book_food();
void deliver_food();
void display_food_orders();

int main() {
    int choice;
    srand((unsigned int)time(NULL)); 
    load_data();

    while (1) {
        printf("\n==============================\n");
        printf(" INDIAN RAILWAYS RESERVATION \n");
        printf("==============================\n");
        printf("1. Add Train Details\n");
        printf("2. Modify Train Details\n");
        printf("3. Display Train Details\n");
        printf("4. Book Ticket\n");
        printf("5. Cancel Ticket\n");
        printf("6. Display Passenger Details\n");
        printf("7. Book Food via PNR\n");
        printf("8. Deliver Food\n");
        printf("9. Display Food Orders\n");
        printf("10. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Exiting.\n");
            break;
        }

        switch (choice) {
            case 1: add_train(); break;
            case 2: modify_train(); break;
            case 3: display_trains(); break;
            case 4: book_ticket(); break;
            case 5: cancel_ticket(); break;
            case 6: display_passengers(); break;
            case 7: book_food(); break;
            case 8: deliver_food(); break;
            case 9: display_food_orders(); break;
            case 10:
                save_data();
                printf("Thank you for using Indian Railways System!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void add_train() {
    if (train_count >= MAX_TRAINS) {
        printf("Train limit reached!\n");
        return;
    }

    Train t;
    printf("Enter train number: ");
    scanf("%d", &t.train_no);
    getchar();

    printf("Enter train name: ");
    fgets(t.train_name, sizeof(t.train_name), stdin);
    t.train_name[strcspn(t.train_name, "\n")] = '\0';

    printf("Enter source station: ");
    fgets(t.source, sizeof(t.source), stdin);
    t.source[strcspn(t.source, "\n")] = '\0';

    printf("Enter destination station: ");
    fgets(t.destination, sizeof(t.destination), stdin);
    t.destination[strcspn(t.destination, "\n")] = '\0';

    printf("Enter number of sleeper seats: ");
    scanf("%d", &t.sleeper_seats);
    printf("Enter number of AC seats: ");
    scanf("%d", &t.ac_seats);
    printf("Enter number of seater seats: ");
    scanf("%d", &t.seater_seats);

    printf("Enter sleeper class fare: ");
    scanf("%f", &t.sleeper_fare);
    printf("Enter AC class fare: ");
    scanf("%f", &t.ac_fare);
    printf("Enter seater class fare: ");
    scanf("%f", &t.seater_fare);

    trains[train_count++] = t;
    printf("Train added successfully!\n");
    save_data();
}

void modify_train() {
    int train_no, found = 0;
    printf("Enter train number to modify: ");
    scanf("%d", &train_no);

    for (int i = 0; i < train_count; i++) {
        if (trains[i].train_no == train_no) {
            found = 1;
            printf("Modify details for %s:\n", trains[i].train_name);
            printf("Enter new sleeper seats: ");
            scanf("%d", &trains[i].sleeper_seats);
            printf("Enter new AC seats: ");
            scanf("%d", &trains[i].ac_seats);
            printf("Enter new seater seats: ");
            scanf("%d", &trains[i].seater_seats);
            printf("Enter new sleeper fare: ");
            scanf("%f", &trains[i].sleeper_fare);
            printf("Enter new AC fare: ");
            scanf("%f", &trains[i].ac_fare);
            printf("Enter new seater fare: ");
            scanf("%f", &trains[i].seater_fare);
            printf("Train details updated successfully!\n");
            save_data();
            return;
        }
    }
    if (!found)
        printf("Train not found!\n");
}

void display_trains() {
    if (train_count == 0) {
        printf("No train details available.\n");
        return;
    }

    printf("\n%-10s %-20s %-15s %-15s %-10s %-10s %-10s\n",
           "Train No", "Train Name", "Source", "Destination", "Sleeper", "AC", "Seater");
    for (int i = 0; i < train_count; i++) {
        printf("%-10d %-20s %-15s %-15s %-10d %-10d %-10d\n",
               trains[i].train_no, trains[i].train_name,
               trains[i].source, trains[i].destination,
               trains[i].sleeper_seats, trains[i].ac_seats, trains[i].seater_seats);
    }
}

void generate_random_pnr(char *pnr) {
    for (int i = 0; i < 10; i++) {
        pnr[i] = '0' + rand() % 10;
    }
    pnr[10] = '\0';
}

int get_next_seat_number(int train_no, const char *class_type) {
    int count = 0;
    for (int i = 0; i < passenger_count; i++) {
        if (passengers[i].train_no == train_no &&
            strcmp(passengers[i].class_type, class_type) == 0) {
            count++;
        }
    }
    return count + 1;
}

void book_ticket() {
    int train_no, i, found = 0;
    char class_type[20];
    Passenger p;

    printf("Enter train number: ");
    scanf("%d", &train_no);

    for (i = 0; i < train_count; i++) {
        if (trains[i].train_no == train_no) {
            found = 1;
            printf("Enter class type (Sleeper/AC/Seater): ");
            scanf("%s", class_type);

            if (strcmp(class_type, "Sleeper") == 0 && trains[i].sleeper_seats > 0) {
                p.fare = trains[i].sleeper_fare;
                trains[i].sleeper_seats--;
            } else if (strcmp(class_type, "AC") == 0 && trains[i].ac_seats > 0) {
                p.fare = trains[i].ac_fare;
                trains[i].ac_seats--;
            } else if (strcmp(class_type, "Seater") == 0 && trains[i].seater_seats > 0) {
                p.fare = trains[i].seater_fare;
                trains[i].seater_seats--;
            } else {
                printf("No seats available in this class!\n");
                return;
            }

            p.train_no = train_no;
            strcpy(p.class_type, class_type);
            p.seat_number = get_next_seat_number(train_no, class_type);
            generate_random_pnr(p.pnr);

            getchar();
            printf("Enter passenger name: ");
            fgets(p.name, sizeof(p.name), stdin);
            p.name[strcspn(p.name, "\n")] = '\0';

            printf("Enter age: ");
            scanf("%d", &p.age);
            printf("Enter gender (M/F): ");
            scanf(" %c", &p.gender);
            getchar();
            printf("Enter date of journey (DD-MM-YYYY): ");
            fgets(p.date_of_journey, sizeof(p.date_of_journey), stdin);
            p.date_of_journey[strcspn(p.date_of_journey, "\n")] = '\0';

            passengers[passenger_count++] = p;

            printf("\n✅ Ticket booked successfully!\n");
            printf("----------------------------------------\n");
            printf("PNR: %s\n", p.pnr);
            printf("Name: %s\n", p.name);
            printf("Train No: %d\n", p.train_no);
            printf("Class: %s\n", p.class_type);
            printf("Seat Number: %d\n", p.seat_number);
            printf("Date of Journey: %s\n", p.date_of_journey);
            printf("Fare: ₹%.2f\n", p.fare);
            printf("----------------------------------------\n");

            save_data();
            return;
        }
    }
    if (!found)
        printf("Train not found!\n");
}

void cancel_ticket() {
    char pnr[11];
    int found = 0;
    printf("Enter PNR number to cancel: ");
    scanf("%s", pnr);

    for (int i = 0; i < passenger_count; i++) {
        if (strcmp(passengers[i].pnr, pnr) == 0) {
            found = 1;
            for (int j = 0; j < train_count; j++) {
                if (trains[j].train_no == passengers[i].train_no) {
                    if (strcmp(passengers[i].class_type, "Sleeper") == 0)
                        trains[j].sleeper_seats++;
                    else if (strcmp(passengers[i].class_type, "AC") == 0)
                        trains[j].ac_seats++;
                    else if (strcmp(passengers[i].class_type, "Seater") == 0)
                        trains[j].seater_seats++;
                }
            }
            printf("Ticket with PNR %s cancelled successfully.\n", pnr);
            passengers[i] = passengers[passenger_count - 1];
            passenger_count--;
            save_data();
            return;
        }
    }
    if (!found)
        printf("PNR not found!\n");
}

void display_passengers() {
    if (passenger_count == 0) {
        printf("No passengers found.\n");
        return;
    }

    printf("\n%-12s %-20s %-5s %-7s %-10s %-10s %-6s %-12s %-6s\n",
           "PNR", "Name", "Age", "Gender", "Train No", "Class", "Seat", "Journey Date", "Fare");

    for (int i = 0; i < passenger_count; i++) {
        printf("%-12s %-20s %-5d %-7c %-10d %-10s %-6d %-12s ₹%-6.2f\n",
               passengers[i].pnr, passengers[i].name, passengers[i].age,
               passengers[i].gender, passengers[i].train_no,
               passengers[i].class_type, passengers[i].seat_number,
               passengers[i].date_of_journey, passengers[i].fare);
    }
}

void book_food() {
    char entered_pnr[11];
    int found = 0;
    if (food_order_count >= MAX_ORDERS) {
        printf("Food order limit reached!\n");
        return;
    }

    printf("Enter your PNR to book food: ");
    scanf("%s", entered_pnr);

    for (int i = 0; i < passenger_count; i++) {
        if (strcmp(passengers[i].pnr, entered_pnr) == 0) {
            found = 1;
            FoodOrder f;
            strcpy(f.pnr, entered_pnr);

            printf("PNR Found! Passenger: %s | Seat: %d | Train: %d\n",
                   passengers[i].name, passengers[i].seat_number, passengers[i].train_no);

            printf("\nAvailable Food Menu:\n");
            printf("1. Veg Thali - ₹120\n");
            printf("2. Non-Veg Thali - ₹150\n");
            printf("3. Snacks Combo - ₹80\n");
            printf("4. Tea/Coffee - ₹30\n");
            int choice;
            printf("Enter your choice (1-4): ");
            scanf("%d", &choice);

            switch (choice) {
                case 1: strcpy(f.food_item, "Veg Thali"); f.price = 120; break;
                case 2: strcpy(f.food_item, "Non-Veg Thali"); f.price = 150; break;
                case 3: strcpy(f.food_item, "Snacks Combo"); f.price = 80; break;
                case 4: strcpy(f.food_item, "Tea/Coffee"); f.price = 30; break;
                default: printf("Invalid choice!\n"); return;
            }

            printf("Enter delivery station: ");
            scanf("%s", f.delivery_station);
            f.delivered = 0;
            food_orders[food_order_count++] = f;

            printf("\n✅ Food Order Placed Successfully!\n");
            printf("PNR: %s | Food: %s | Amount: ₹%.2f | Delivery: %s\n",
                   f.pnr, f.food_item, f.price, f.delivery_station);
            save_data();
            return;
        }
    }
    if (!found)
        printf("❌Invalid PNR. Passenger not found.\n");
}

void deliver_food() {
    char entered_pnr[11];
    int found = 0;

    printf("Enter PNR to mark food delivered: ");
    scanf("%s", entered_pnr);

    for (int i = 0; i < food_order_count; i++) {
        if (strcmp(food_orders[i].pnr, entered_pnr) == 0) {
            found = 1;
            food_orders[i].delivered = 1;
            printf("✅ Food for PNR %s delivered successfully to respective seat.\n", entered_pnr);
            save_data();
            return;
        }
    }
    if (!found)
        printf("No food order found for this PNR.\n");
}

void display_food_orders() {
    if (food_order_count == 0) {
        printf("No food orders found.\n");
        return;
    }

    printf("\n%-12s %-20s %-10s %-15s %-10s\n",
           "PNR", "Food Item", "Price", "Station", "Status");

    for (int i = 0; i < food_order_count; i++) {
        printf("%-12s %-20s ₹%-8.2f %-15s %-10s\n",
               food_orders[i].pnr, food_orders[i].food_item,
               food_orders[i].price, food_orders[i].delivery_station,
               food_orders[i].delivered ? "Delivered" : "Pending");
    }
}

void save_data() {
    FILE *ft = fopen("trains.dat", "wb");
    FILE *fp = fopen("passengers.dat", "wb");
    FILE *ff = fopen("foodorders.dat", "wb");

    if (ft) {
        fwrite(&train_count, sizeof(int), 1, ft);
        fwrite(trains, sizeof(Train), train_count, ft);
        fclose(ft);
    }
    if (fp) {
        fwrite(&passenger_count, sizeof(int), 1, fp);
        fwrite(passengers, sizeof(Passenger), passenger_count, fp);
        fclose(fp);
    }
    if (ff) {
        fwrite(&food_order_count, sizeof(int), 1, ff);
        fwrite(food_orders, sizeof(FoodOrder), food_order_count, ff);
        fclose(ff);
    }
}

void load_data() {
    FILE *ft = fopen("trains.dat", "rb");
    FILE *fp = fopen("passengers.dat", "rb");
    FILE *ff = fopen("foodorders.dat", "rb");

    if (ft) {
        fread(&train_count, sizeof(int), 1, ft);
        fread(trains, sizeof(Train), train_count, ft);
        fclose(ft);
    }
    if (fp) {
        fread(&passenger_count, sizeof(int), 1, fp);
        fread(passengers, sizeof(Passenger), passenger_count, fp);
        fclose(fp);
    }
    if (ff) {
        fread(&food_order_count, sizeof(int), 1, ff);
        fread(food_orders, sizeof(FoodOrder), food_order_count, ff);
        fclose(ff);
    }
}

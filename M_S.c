#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define MAX_TRANSACTIONS 100
#define MAX_CUSTOMERS 100
#define MAX_STAFF 50

struct Medicine {
    int id, price, quantity;
    char medicineName[100], Company[100], Mfg_Date[11], Exp_Date[11], info[500];
};

struct Transaction {
    int transactionId;
    int medicineId;
    int quantity;
    int totalPrice;
    char customerName[100];
};

struct Staff {
    int id;
    char name[100];
    char position[50];
};

struct Customer {
    int id;
    char name[100];
};

struct Medicine medicines[MAX_MEDICINES];
struct Transaction transactions[MAX_TRANSACTIONS];
struct Staff staff[MAX_STAFF];
struct Customer customers[MAX_CUSTOMERS];

int medicineCount = 0;
int transactionCount = 0;
int staffCount = 0;
int customerCount = 0;

// Function Prototypes
void adminLogin();//194
void mainMenu();//76
void customerMenu();//102
void adminMenu();//135
void purchaseMedicine();//206
void addMedicine();//270
void deleteMedicine();//305
void changeMedicineDetails();//330
void stockOfMedicine();//423
void knowInfoAboutMedicine();//484
void recordTransaction(int medicineId, int quantity, int totalPrice, char *customerName);//242
void enterInfoAboutMedicine();//423
void addStaff();//511
void deleteStaff();
void viewStaff();//557
//void addCustomer();
//void viewCustomers();
void generateSalesReport();//570
//void checkLowStock();
void saveData();//600
void loadData();//648
void printReceipt(struct Transaction transaction);//261

int main() {
    loadData(); // Load data from file at program start
    mainMenu(); // Start the main menu
    saveData(); // Save data to file before exiting
    return 0;
}

void mainMenu() {
    int choice;
    do {
        printf("\nMedical Store Management System\n");
        printf("1. Admin Panel\n");
        printf("2. Customer Panel\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
    switch(choice) {
            case 1:
                adminLogin();
                adminMenu();
                break;
            case 2:
                customerMenu();
                break;
            case 3:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 3);
}

void customerMenu() {
    int choice;

    while (1) {
        printf("\nCustomer Panel :\n");
        printf("1 - Purchase Medicine\n");
        printf("2 - Medicine Information\n");
        printf("3 - Back to Main Menu\n");
        printf("Please check the medicine id first from the medicine information to purchase and check the availability.\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                purchaseMedicine();
                break;
            case 2:
                knowInfoAboutMedicine();
                break;
            case 3:
                printf("Redirecting to Main Menu...\n");
                printf("-----------------------------------------------------------------------------\n");
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void adminMenu() {
    int choice;
    while (1) {
        printf("\nAdmin Panel :\n");
        printf("1 - Add Medicine\n");
        printf("2 - Delete Medicine\n");
        printf("3 - Change Medicine Details\n");
        printf("4 - Stock of Medicines\n");
        printf("5 - Enter Information about a Medicine\n");
        printf("6 - Add Staff\n");
        printf("7 - Delete Staff\n");
        printf("8 - View Staff\n");
        printf("9 - Sales Report\n");
        printf("10 - Back to Main Menu\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                addMedicine();
                break;
            case 2:
                deleteMedicine();
                break;
            case 3:
                changeMedicineDetails();
                break;
            case 4:
                stockOfMedicine();
                break;
            case 5:
                enterInfoAboutMedicine();
                break;
            case 6:
                addStaff();
                break;
            case 7:
                deleteStaff();
                break;
            case 8:
                viewStaff();
                break;
            case 9:
                generateSalesReport();
                break;
            case 10:
                printf("Redirecting to Main Menu...\n");
                printf("-----------------------------------------------------------------------------\n");
                return;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 10);
}

void adminLogin() {
    char password[20];

    printf("Enter Admin Password: ");
    scanf("%s", password);

    if (strcmp(password, "admin") != 0) {
        printf("Incorrect password! Exiting...\n");
        exit(0);
    }
}

void purchaseMedicine() {
    int id, quantity, found = 0;
    char customerName[100];
    printf("Enter the Medicine ID to purchase: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }

    for (int i = 0; i < medicineCount; i++) {
        if (medicines[i].id == id) {
            found = 1;
            printf("Enter Quantity to Purchase: ");
            if (scanf("%d", &quantity) != 1) {
                printf("Invalid input for Quantity.\n");
                return;
            }

            if (medicines[i].quantity >= quantity) {
                int totalPrice = medicines[i].price * quantity;
                printf("Total Price: %d\n", totalPrice);
                printf("Purchase successful!\n");
                medicines[i].quantity -= quantity; // Update stock
                recordTransaction(id, quantity, totalPrice, customerName);
            } else {
                printf("Insufficient stock! Available quantity: %d\n", medicines[i].quantity);
            }
            break;
        }
    }

    if (!found) {
        printf("Medicine with ID %d not found.\n", id);
    }
}

void recordTransaction(int medicineId, int quantity, int totalPrice, char *customerName) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction log is full!\n");
        return;
    }

    struct Transaction t;
    t.transactionId = transactionCount + 1;
    t.medicineId = medicineId;
    t.quantity = quantity;
    t.totalPrice = totalPrice;
    strcpy(t.customerName, customerName);

    transactions[transactionCount] = t;
    transactionCount++;

    printReceipt(t);
}

void printReceipt(struct Transaction transaction) {
    printf("\n--- Purchase Receipt ---\n");
    printf("Transaction ID: %d\n", transaction.transactionId);
    printf("Medicine ID: %d\n", transaction.medicineId);
    printf("Quantity: %d\n", transaction.quantity);
    printf("Total Price: %d\n", transaction.totalPrice);
    printf("-------------------------\n");
}

void addMedicine() {
    if (medicineCount >= MAX_MEDICINES) {
        printf("Medicine store is full!\n");
        return;
    }

    struct Medicine newMedicine;
    printf("Enter Medicine Id: ");
    if (scanf("%d", &newMedicine.id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }
    printf("Enter Medicine Name: ");
    scanf(" %[^\n]s", newMedicine.medicineName);
    printf("Enter Company Name: ");
    scanf(" %[^\n]s", newMedicine.Company);
    printf("Enter Manufactured Date (DD-MM-YYYY): ");
    scanf(" %[^\n]s", newMedicine.Mfg_Date);
    printf("Enter Expiry Date (DD-MM-YYYY): ");
    scanf(" %[^\n]s", newMedicine.Exp_Date);
    printf("Enter Quantity: ");
    if (scanf("%d", &newMedicine.quantity) != 1) {
        printf("Invalid input for Quantity.\n");
        return;
    }
    printf("Enter Price: ");
    if (scanf("%d", &newMedicine.price) != 1) {
        printf("Invalid input for Price.\n");
        return;
    }
        strcpy(newMedicine.info, "");
    medicines[medicineCount++] = newMedicine;
    printf("Medicine added successfully!\n");
}

void deleteMedicine() {
    int id, found = 0;
    printf("Enter the Medicine ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }

    for (int i = 0; i < medicineCount; i++) {
        if (medicines[i].id == id) {
            for (int j = i; j < medicineCount - 1; j++) {
                medicines[j] = medicines[j + 1];
            }
            medicineCount--;
            found = 1;
            printf("Medicine deleted successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Medicine with ID %d not found.\n", id);
    }
}

void changeMedicineDetails() {
    int id, choice, i;
    printf("Enter the Medicine ID to change details: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }

    for (i = 0; i < medicineCount; i++) {
        if (medicines[i].id == id && medicines[i].id != 0) {
            do {
                printf("Enter\n1 - Change Quantity\n2 - Change Price\n3 - Change Name\n4 - Change Company\n5 - Change Manufacturing Date\n6 - Change Expiry Date\n7 - Change Info\nAny other number to exit: ");
                if (scanf("%d", &choice) != 1) {
                    printf("Invalid input for choice.\n");
                    return;
                }

                switch (choice) {
                    case 1: {
                        int quantity;
                        printf("Enter new Quantity: ");
                        if (scanf("%d", &quantity) != 1) {
                            printf("Invalid input for Quantity.\n");
                            return;
                        }
                        medicines[i].quantity = quantity;
                        printf("Quantity changed successfully.\n");
                        break;
                    }
                    case 2: {
                        int price;
                        printf("Enter new Price: ");
                        if (scanf("%d", &price) != 1) {
                            printf("Invalid input for Price.\n");
                            return;
                        }
                        medicines[i].price = price;
                        printf("Price changed successfully.\n");
                        break;
                    }
                    case 3: {
                        char name[100];
                        printf("Enter new Name: ");
                        scanf(" %[^\n]s", name);
                        strcpy(medicines[i].medicineName, name);
                        printf("Medicine Name changed successfully.\n");
                        break;
                    }
                    case 4: {
                        char company[100];
                        printf("Enter new Company Name: ");
                        scanf(" %[^\n]s", company);
                        strcpy(medicines[i].Company, company);
                        printf("Company changed successfully.\n");
                        break;
                    }
                    case 5: {
                        char mfg[11];
                        printf("Enter new Manufacturing Date (DD-MM-YYYY): ");
                        scanf(" %[^\n]s", mfg);
                        strcpy(medicines[i].Mfg_Date, mfg);
                        printf("Manufacturing Date changed successfully.\n");
                        break;
                    }
                    case 6: {
                        char exp[11];
                        printf("Enter new Expiry Date (DD-MM-YYYY): ");
                        scanf(" %[^\n]s", exp);
                        strcpy(medicines[i].Exp_Date, exp);
                        printf("Expiry Date changed successfully.\n");
                        break;
                    }
                    case 7: {
                        char info[100];
                        printf("Enter new Info (less than 100 characters): ");
                        scanf(" %[^\n]s", info);
                        strcpy(medicines[i].info, info);
                        printf("Info changed successfully.\n");
                        break;
                    }
                    default:
                        printf("Exiting...\n");
                        return;
                }
                printf("Enter 1 to change other details or any other number to exit: ");
            } while (scanf("%d", &choice) == 1 && choice == 1);
            return;
        }
    }

    printf("Medicine with ID %d not found.\n", id);
}

void stockOfMedicine() {
    if (medicineCount == 0) {
        printf("No medicines in stock!\n");
        return;
    }

    printf("\nStock of Medicines:\n");
    for (int i = 0; i < medicineCount; i++) {
        printf("ID: %d\nName: %s\nPrice: %d\nAvailable Quantity: %d\nCompany: %s\nMfg Date: %s\nExp Date: %s\n",
               medicines[i].id, medicines[i].medicineName, medicines[i].price, medicines[i].quantity, medicines[i].Company, medicines[i].Mfg_Date, medicines[i].Exp_Date);
        if (strcmp(medicines[i].info, "") != 0) {
            printf("Review or Info: %s\n", medicines[i].info);
        } else {
            printf("Review or Info: Not available\n");
        }
        printf("\n");
    }
}

void enterInfoAboutMedicine() {
    int i, flag = 0, c;
    char name[100], info[100];
    printf("Enter the name of the medicine you want to review or add info about: ");
    scanf(" %[^\n]s", name);

    for (i = 0; i < medicineCount; i++) {
        if (strcmp(medicines[i].medicineName, name) == 0) {
            flag = 1;
            printf("These are the details of the Medicine:\n");
            printf("Name: %s\nPrice: %d\nAvailable Quantity: %d\nCompany: %s\nMfg Date: %s\nExp Date: %s\n",
                   medicines[i].medicineName, medicines[i].price, medicines[i].quantity, medicines[i].Company, medicines[i].Mfg_Date, medicines[i].Exp_Date);

            if (strcmp(medicines[i].info, "") != 0) {
                printf("Review already available!\nIf you want to add a review, enter 1; else enter any other number: ");
                if (scanf("%d", &c) != 1) {
                    printf("Invalid input.\n");
                    return;
                }
            } else {
                printf("Enter review (less than 100 characters): ");
                scanf(" %[^\n]s", medicines[i].info);  // Reads string with spaces until newline
                printf("Review added successfully!\n");
                return;
            }

            if (c == 1) {
                printf("Enter additional review (less than 100 characters): ");
                scanf(" %[^\n]s", info);
                strcat(medicines[i].info, "; ");
                strcat(medicines[i].info, info);
                printf("Additional review added successfully!\n");
            }
            return;
        }
    }

    if (flag == 0) {
        printf("Medicine with name '%s' not found.\n", name);
    }
}

void knowInfoAboutMedicine() {
    int id, flag = 0;
    char name[100];

    printf("Enter the name of the medicine you want to see the information about: ");
    scanf(" %[^\n]s", name);

    for (int i = 0; i < medicineCount; i++) {
        if (strcmp(medicines[i].medicineName, name) == 0) {
            flag = 1;
            printf("These are the details of the Medicine:\n");
            printf("Name: %s\nID: %d\nPrice: %d\nAvailable Quantity: %d\nCompany: %s\nMfg Date: %s\nExp Date: %s\n",
                   medicines[i].medicineName,medicines[i].id, medicines[i].price,medicines[i].quantity, medicines[i].Company, medicines[i].Mfg_Date, medicines[i].Exp_Date);
            if (strcmp(medicines[i].info, "") != 0) {
                printf("Review or Info: %s\n", medicines[i].info);
            } else {
                printf("Review or Info: Not available\n");
            }
            return;
        }
    }

    if (flag == 0) {
        printf("Medicine with name '%s' not found.\n", name);
    }
}

void addStaff() {
    if (staffCount >= MAX_STAFF) {
        printf("Staff capacity is full!\n");
        return;
    }

    struct Staff newStaff;
    printf("Enter Staff ID: ");
    if (scanf("%d", &newStaff.id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }
    printf("Enter Staff Name: ");
    scanf(" %[^\n]s", newStaff.name);
    printf("Enter Staff Position: ");
    scanf(" %[^\n]s", newStaff.position);

    staff[staffCount++] = newStaff;
    printf("Staff added successfully!\n");
}

void deleteStaff() {
    int id, found = 0;
    printf("Enter the Staff ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input for ID.\n");
        return;
    }

    for (int i = 0; i < staffCount; i++) {
        if (staff[i].id == id) {
                        for (int j = i; j < staffCount - 1; j++) {
                staff[j] = staff[j + 1];
            }
            staffCount--;
            found = 1;
            printf("Staff deleted successfully!\n");
            break;
        }
    }

    if (!found) {
        printf("Staff with ID %d not found.\n", id);
    }
}

void viewStaff() {
    if (staffCount == 0) {
        printf("No staff members found!\n");
        return;
    }

    printf("\nStaff List:\n");
    for (int i = 0; i < staffCount; i++) {
        printf("ID: %d\nName: %s\nPosition: %s\n", staff[i].id, staff[i].name, staff[i].position);
        printf("\n");
    }
}

void generateSalesReport() {
    if (transactionCount == 0) {
        printf("No transactions to report!\n");
        return;
    }

    printf("\nSales Report:\n");
    for (int i = 0; i < transactionCount; i++) {
        printf("Transaction ID: %d\nMedicine ID: %d\nQuantity: %d\nTotal Price: %d\n",
               transactions[i].transactionId, transactions[i].medicineId, transactions[i].quantity, transactions[i].totalPrice);
        printf("\n");
    }
}

/*void checkLowStock() {
    int threshold;
    printf("Enter the stock threshold to check: ");
    if (scanf("%d", &threshold) != 1) {
        printf("Invalid input for threshold.\n");
        return;
    }

    printf("\nLow Stock Medicines:\n");
    for (int i = 0; i < medicineCount; i++) {
        if (medicines[i].quantity <= threshold) {
            printf("ID: %d, Name: %s, Quantity: %d\n", medicines[i].id, medicines[i].medicineName, medicines[i].quantity);
        }
    }
}*/

void saveData() {
    FILE *file = fopen("data.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open the data file for saving.\n");
        return;
    }

    // Save medicines
    fprintf(file, "%d\n", medicineCount);
    for (int i = 0; i < medicineCount; i++) {
        fprintf(file, "%d %s %s %s %s %d %d %s\n",
                medicines[i].id,
                medicines[i].medicineName,
                medicines[i].Company,
                medicines[i].Mfg_Date,
                medicines[i].Exp_Date,
                medicines[i].price,
                medicines[i].quantity,
                medicines[i].info);
    }

    // Save transactions
    fprintf(file, "%d\n", transactionCount);
    for (int i = 0; i < transactionCount; i++) {
        fprintf(file, "%d %d %d %d %s\n",
                transactions[i].transactionId,
                transactions[i].medicineId,
                transactions[i].quantity,
                transactions[i].totalPrice,
                transactions[i].customerName);
    }

    // Save staff
    fprintf(file, "%d\n", staffCount);
    for (int i = 0; i < staffCount; i++) {
        fprintf(file, "%d %s %s\n", staff[i].id, staff[i].name, staff[i].position);
    }

    // Save customers
    fprintf(file, "%d\n", customerCount);
    for (int i = 0; i < customerCount; i++) {
        fprintf(file, "%d %s\n", customers[i].id, customers[i].name);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadData() {
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        return; // No data file found, start with empty data
    }

    // Load medicines
    fscanf(file, "%d\n", &medicineCount);
    for (int i = 0; i < medicineCount; i++) {
        fscanf(file, "%d %s %s %s %s %d %d %[^\n]s",
               &medicines[i].id,
               medicines[i].medicineName,
               medicines[i].Company,
               medicines[i].Mfg_Date,
               medicines[i].Exp_Date,
               &medicines[i].price,
               &medicines[i].quantity,
               medicines[i].info);
    }

    // Load transactions
    fscanf(file, "%d\n", &transactionCount);
    for (int i = 0; i < transactionCount; i++) {
        fscanf(file, "%d %d %d %d %[^\n]s",
               &transactions[i].transactionId,
               &transactions[i].medicineId,
               &transactions[i].quantity,
               &transactions[i].totalPrice,
               transactions[i].customerName);
    }

    // Load staff
    fscanf(file, "%d\n", &staffCount);
    for (int i = 0; i < staffCount; i++) {
        fscanf(file, "%d %s %s\n", &staff[i].id, staff[i].name, staff[i].position);
    }

    // Load customers
    fscanf(file, "%d\n", &customerCount);
    for (int i = 0; i < customerCount; i++) {
        fscanf(file, "%d %s\n", &customers[i].id, customers[i].name);
    }

    fclose(file);
    printf("Data loaded successfully!\n");
}

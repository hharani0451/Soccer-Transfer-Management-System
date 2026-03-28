#pragma warning(disable : 4996)

#include <mysql.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include"main.h"

#define CREATE 1
#define READ 2
#define UPDATE 3
#define DELETE_RECORD 4
#define COMPLEX_QUERY 5
#define EXIT 10

#define MAX_STRING_SIZE 500

int main() {
    MYSQL* databaseObject = mysql_init(NULL);
    const char* server = "localhost";
    const char* user = "root";
    const char* password = "14082004@Het";
    const char* database = "SPTMS";

    if (databaseObject == NULL || !mysql_real_connect(databaseObject, server, user, password, database, 3306, NULL, 0)) {
        printf("Error initializing or connecting to the MySQL database: %s\n", mysql_error(databaseObject));
        return EXIT_FAILURE;
    }

    printf("Connected to MySQL database successfully.\n");

    int mainMenuChoice = 0;
    while (mainMenuChoice != EXIT) {
        printf("\n-------- SPTMS Management System --------\n");
        printf("1. Manage Players\n");
        printf("2. Manage Clubs\n");
        printf("3. Manage Officials\n");
        printf("4. Manage Leagues\n");
        printf("5. Manage Transfers\n");
        printf("6. Manage Financial Transactions\n");
        printf("7. Manage Player History\n");
        printf("8. Manage Contracts\n");
        printf("9. Execute Complex Queries\n");
        printf("10. Exit\n");
        printf("Select an option (1-10): ");

        mainMenuChoice = getNum();

        switch (mainMenuChoice) {
        case 1:
            managePlayers(databaseObject);
            break;
        case 2:
            manageClubs(databaseObject);
            break;
        case 3:
            manageOfficials(databaseObject);
            break;
        case 4:
            manageLeagues(databaseObject);
            break;
        case 5:
            manageTransfers(databaseObject);
            break;
        case 6:
            manageFinancialTransactions(databaseObject);
            break;
        case 7:
            managePlayerHistory(databaseObject);
            break;
        case 8:
            manageContracts(databaseObject);
            break;
        case 9:
            executeComplexQuery(databaseObject);
            break;
        case EXIT:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid option. Please try again.\n");
        }
    }

    mysql_close(databaseObject);
    return 0;
}

// Utility Functions
int getNum(void) {
    char record[121];
    int number;

    while (1) {
        fgets(record, sizeof(record), stdin);
        if (sscanf(record, "%d", &number) == 1 && number > 0) {
            return number;
        }
        printf("Invalid input. Please enter a positive number: ");
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int recordExists(MYSQL* databaseObject, const char* table, const char* column, int id) {
    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "SELECT COUNT(*) FROM %s WHERE %s = %d", table, column, id);

    if (mysql_query(databaseObject, query)) {
        printf("Error executing query to check record existence: %s\n", mysql_error(databaseObject));
        return 0;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving query result: %s\n", mysql_error(databaseObject));
        return 0;
    }

    MYSQL_ROW row = mysql_fetch_row(res);
    int exists = atoi(row[0]);
    mysql_free_result(res);
    return exists > 0;
}

int isValidDate(const char* date) {
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) {
        return 0;
    }
    if (year < 1900 || year > 2100 || month < 1 || month > 12 || day < 1 || day > 31) {
        return 0; 
    }
    return 1; 
}

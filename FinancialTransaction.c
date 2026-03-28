#pragma warning(disable : 4996)

#include <mysql.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CREATE 1
#define READ 2
#define UPDATE 3
#define DELETE_RECORD 4
#define COMPLEX_QUERY 5
#define EXIT 10

#define MAX_STRING_SIZE 500
//CRUD for FinancialTransections

void createFinancialTransaction(MYSQL* databaseObject) {
    char transactionDate[11], transactionCategory[255];
    int transferId;

    printf("Enter Transaction Date (YYYY-MM-DD): ");
    scanf("%s", transactionDate);
    printf("Enter Transaction Category: ");
    scanf("%s", transactionCategory);
    printf("Enter Transfer ID: ");
    transferId = getNum();

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO FinancialTransaction (TransactionDate, TransactionCategory, TransferID) "
        "VALUES ('%s', '%s', %d)",
        transactionDate, transactionCategory, transferId);

    if (mysql_query(databaseObject, query)) {
        printf("Error inserting financial transaction: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Financial transaction added successfully.\n");
    }
}

void readFinancialTransactions(MYSQL* databaseObject) {
    const char* query = "SELECT * FROM FinancialTransaction";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading financial transactions: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    printf("\n%-15s %-15s %-25s %-15s\n",
        "TransactionID", "Date", "Category", "TransferID");
    printf("-----------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-15s %-15s %-25s %-15s\n",
            row[0], row[1], row[2], row[3]);
    }
    mysql_free_result(res);
}

void updateFinancialTransaction(MYSQL* databaseObject) {
    int transactionId;
    char transactionDate[11] = "", transactionCategory[255] = "";

    printf("Enter Transaction ID to update: ");
    transactionId = getNum();

    // Check if the transaction exists
    if (!recordExists(databaseObject, "FinancialTransaction", "TransactionID", transactionId)) {
        printf("Transaction ID %d does not exist.\n", transactionId);
        return;
    }

    // Gather user input for optional updates
    printf("Enter new Transaction Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(transactionDate, sizeof(transactionDate), stdin);
    transactionDate[strcspn(transactionDate, "\n")] = '\0';

    printf("Enter new Transaction Category (leave empty to keep current): ");
    fgets(transactionCategory, sizeof(transactionCategory), stdin);
    transactionCategory[strcspn(transactionCategory, "\n")] = '\0';

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE FinancialTransaction SET ");
    int changesMade = 0;

    if (strlen(transactionDate) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "TransactionDate = '%s'", transactionDate);
        changesMade++;
    }
    if (strlen(transactionCategory) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "TransactionCategory = '%s'", transactionCategory);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE TransactionID = %d", transactionId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating financial transaction: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Financial transaction updated successfully.\n");
    }
}

void deleteFinancialTransaction(MYSQL* databaseObject) {
    int transactionId;
    printf("Enter Transaction ID to delete: ");
    transactionId = getNum();

    if (!recordExists(databaseObject, "FinancialTransaction", "TransactionID", transactionId)) {
        printf("Transaction ID %d does not exist.\n", transactionId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM FinancialTransaction WHERE TransactionID = %d", transactionId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting financial transaction: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Financial transaction deleted successfully.\n");
    }
}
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

//CRUD for Transfers

void createTransfer(MYSQL* databaseObject) {
    int playerId, clubId;
    char transferDate[11], transferFeeStr[20], transferStatus[50];

    printf("Enter Player ID: ");
    playerId = getNum();
    printf("Enter Club ID: ");
    clubId = getNum();
    printf("Enter Transfer Date (YYYY-MM-DD): ");
    scanf("%s", transferDate);
    printf("Enter Transfer Fee: ");
    scanf("%s", transferFeeStr);
    printf("Enter Transfer Status (Rumor, Pending, Completed, Failed): ");
    scanf("%s", transferStatus);

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO Transfer (PlayerID, ClubID, TransferDate, TransferFee, TransferStatus) "
        "VALUES (%d, %d, '%s', %s, '%s')",
        playerId, clubId, transferDate, transferFeeStr, transferStatus);

    if (mysql_query(databaseObject, query)) {
        printf("Error inserting transfer: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Transfer added successfully.\n");
    }
}

void readTransfers(MYSQL* databaseObject) {
    const char* query = "SELECT * FROM Transfer";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading transfers: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    printf("\n%-10s %-10s %-10s %-12s %-15s %-15s\n",
        "TransferID", "PlayerID", "ClubID", "Date", "Fee", "Status");
    printf("----------------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-10s %-10s %-10s %-12s %-15s %-15s\n",
            row[0], row[1], row[2], row[3], row[4], row[5]);
    }
    mysql_free_result(res);
}

void updateTransfer(MYSQL* databaseObject) {
    int transferId;
    char transferDate[11] = "", transferFeeStr[20] = "", transferStatus[50] = "";

    printf("Enter Transfer ID to update: ");
    transferId = getNum();

    // Check if the transfer exists
    if (!recordExists(databaseObject, "Transfer", "TransferID", transferId)) {
        printf("Transfer ID %d does not exist.\n", transferId);
        return;
    }

    // Gather user input for optional updates
    printf("Enter new Transfer Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(transferDate, sizeof(transferDate), stdin);
    transferDate[strcspn(transferDate, "\n")] = '\0';

    printf("Enter new Transfer Fee (leave empty to keep current): ");
    fgets(transferFeeStr, sizeof(transferFeeStr), stdin);
    transferFeeStr[strcspn(transferFeeStr, "\n")] = '\0';

    printf("Enter new Transfer Status (leave empty to keep current): ");
    fgets(transferStatus, sizeof(transferStatus), stdin);
    transferStatus[strcspn(transferStatus, "\n")] = '\0';

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE Transfer SET ");
    int changesMade = 0;

    if (strlen(transferDate) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "TransferDate = '%s'", transferDate);
        changesMade++;
    }
    if (strlen(transferFeeStr) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "TransferFee = %s", transferFeeStr);
        changesMade++;
    }
    if (strlen(transferStatus) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "TransferStatus = '%s'", transferStatus);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE TransferID = %d", transferId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating transfer: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Transfer updated successfully.\n");
    }
}


void deleteTransfer(MYSQL* databaseObject) {
    int transferId;
    printf("Enter Transfer ID to delete: ");
    transferId = getNum();

    if (!recordExists(databaseObject, "Transfer", "TransferID", transferId)) {
        printf("Transfer ID %d does not exist.\n", transferId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM Transfer WHERE TransferID = %d", transferId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting transfer: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Transfer deleted successfully.\n");
    }
}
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
// Contract CRUD

void createContract(MYSQL* databaseObject) {
    char startDate[11], endDate[11];
    float salary, signingBonus, releaseClause;
    int contractDuration, playerId, clubId;

    // Get input from the user
    printf("Enter Start Date (YYYY-MM-DD): ");
    scanf("%10s", startDate);

    printf("Enter End Date (YYYY-MM-DD): ");
    scanf("%10s", endDate);

    printf("Enter Salary: ");
    scanf("%f", &salary);

    printf("Enter Signing Bonus: ");
    scanf("%f", &signingBonus);

    printf("Enter Release Clause: ");
    scanf("%f", &releaseClause);

    printf("Enter Contract Duration (in months): ");
    contractDuration = getNum();

    printf("Enter Player ID: ");
    playerId = getNum();

    printf("Enter Club ID: ");
    clubId = getNum();

    // Construct the SQL query
    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO Contract (StartDate, EndDate, Salary, SigningBonus, ReleaseClause, ContractDuration, PlayerID, ClubID) "
        "VALUES ('%s', '%s', %.2f, %.2f, %.2f, %d, %d, %d)",
        startDate, endDate, salary, signingBonus, releaseClause, contractDuration, playerId, clubId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error inserting contract: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Contract added successfully.\n");
    }
}


void readContracts(MYSQL* databaseObject) {
    const char* query = "SELECT ContractID, StartDate, EndDate, Salary, SigningBonus, ReleaseClause, ContractDuration, PlayerID, ClubID FROM Contract";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading contracts: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    // Print the headers with fixed-width formatting
    printf("\n%-12s %-12s %-12s %-10s %-15s %-15s %-12s %-10s %-10s\n",
        "ContractID", "StartDate", "EndDate", "Salary", "SigningBonus", "ReleaseClause", "Duration", "PlayerID", "ClubID");
    printf("--------------------------------------------------------------------------------------------------------------------\n");

    // Print each row with fixed-width formatting
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-12s %-12s %-12s %-10s %-15s %-15s %-12s %-10s %-10s\n",
            row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7], row[8]);
    }
    mysql_free_result(res);
}

void updateContract(MYSQL* databaseObject) {
    int contractId;
    char startDate[11] = "", endDate[11] = "", buffer[20];
    float salary = -1, signingBonus = -1, releaseClause = -1;
    int contractDuration = -1, playerId = -1, clubId = -1;

    printf("Enter Contract ID to update: ");
    contractId = getNum();

    if (!recordExists(databaseObject, "Contract", "ContractID", contractId)) {
        printf("Contract ID %d does not exist.\n", contractId);
        return;
    }

    printf("Enter new Start Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(startDate, sizeof(startDate), stdin);
    startDate[strcspn(startDate, "\n")] = '\0';

    printf("Enter new End Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(endDate, sizeof(endDate), stdin);
    endDate[strcspn(endDate, "\n")] = '\0';

    printf("Enter new Salary (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%f", &salary) != 1) salary = -1;

    printf("Enter new Signing Bonus (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%f", &signingBonus) != 1) signingBonus = -1;

    printf("Enter new Release Clause (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%f", &releaseClause) != 1) releaseClause = -1;

    printf("Enter new Contract Duration (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &contractDuration) != 1) contractDuration = -1;

    printf("Enter new Player ID (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &playerId) != 1) playerId = -1;

    printf("Enter new Club ID (leave empty to keep current): ");
    fgets(buffer, sizeof(buffer), stdin);
    if (sscanf(buffer, "%d", &clubId) != 1) clubId = -1;

    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE Contract SET ");
    int changesMade = 0;

    if (strlen(startDate) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "StartDate = '%s'", startDate);
        changesMade++;
    }
    if (strlen(endDate) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "EndDate = '%s'", endDate);
        changesMade++;
    }
    if (salary > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Salary = %.2f", salary);
        changesMade++;
    }
    if (signingBonus > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "SigningBonus = %.2f", signingBonus);
        changesMade++;
    }
    if (releaseClause > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "ReleaseClause = %.2f", releaseClause);
        changesMade++;
    }
    if (contractDuration > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "ContractDuration = %d", contractDuration);
        changesMade++;
    }
    if (playerId > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "PlayerID = %d", playerId);
        changesMade++;
    }
    if (clubId > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "ClubID = %d", clubId);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE ContractID = %d", contractId);

    if (mysql_query(databaseObject, query)) {
        printf("Error updating contract: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Contract updated successfully.\n");
    }
}


void deleteContract(MYSQL* databaseObject) {
    int contractId;
    printf("Enter Contract ID to delete: ");
    contractId = getNum();

    if (!recordExists(databaseObject, "Contract", "ContractID", contractId)) {
        printf("Contract ID %d does not exist.\n", contractId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM Contract WHERE ContractID = %d", contractId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting contract: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Contract deleted successfully.\n");
    }
}
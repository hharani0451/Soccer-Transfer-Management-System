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
//CRUD fro Player History

void createPlayerHistory(MYSQL* databaseObject) {
    int playerId, clubId;
    char startDate[11], endDate[11], position[255], achievements[255];

    printf("Enter Player ID: ");
    playerId = getNum();
    printf("Enter Club ID: ");
    clubId = getNum();
    printf("Enter Start Date (YYYY-MM-DD): ");
    scanf("%s", startDate);
    printf("Enter End Date (YYYY-MM-DD): ");
    scanf("%s", endDate);
    printf("Enter Position: ");
    scanf("%s", position);
    printf("Enter Achievements: ");
    scanf("%s", achievements);

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO PlayerHistory (PlayerID, ClubID, StartDate, EndDate, Position, Achievements) "
        "VALUES (%d, %d, '%s', '%s', '%s', '%s')",
        playerId, clubId, startDate, endDate, position, achievements);

    if (mysql_query(databaseObject, query)) {
        printf("Error inserting player history: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player history added successfully.\n");
    }
}

void readPlayerHistory(MYSQL* databaseObject) {
    const char* query = "SELECT * FROM PlayerHistory";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading player histories: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    printf("\n%-10s %-10s %-10s %-12s %-12s %-15s %-15s\n",
        "HistoryID", "PlayerID", "ClubID", "StartDate", "EndDate", "Position", "Achievements");
    printf("------------------------------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-10s %-10s %-10s %-12s %-12s %-15s %-15s\n",
            row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
    }
    mysql_free_result(res);
}

void updatePlayerHistory(MYSQL* databaseObject) {
    int historyId;
    char startDate[11] = "", endDate[11] = "", position[255] = "", achievements[255] = "";

    // Prompt user for History ID
    printf("Enter History ID to update: ");
    historyId = getNum();

    // Check if the history record exists
    if (!recordExists(databaseObject, "PlayerHistory", "HistoryID", historyId)) {
        printf("History ID %d does not exist.\n", historyId);
        return;
    }

    // Gather user input for fields to update
    printf("Enter new Start Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(startDate, sizeof(startDate), stdin);
    startDate[strcspn(startDate, "\n")] = '\0';

    printf("Enter new End Date (YYYY-MM-DD, leave empty to keep current): ");
    fgets(endDate, sizeof(endDate), stdin);
    endDate[strcspn(endDate, "\n")] = '\0';

    printf("Enter new Position (leave empty to keep current): ");
    fgets(position, sizeof(position), stdin);
    position[strcspn(position, "\n")] = '\0';

    printf("Enter new Achievements (leave empty to keep current): ");
    fgets(achievements, sizeof(achievements), stdin);
    achievements[strcspn(achievements, "\n")] = '\0';

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE PlayerHistory SET ");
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
    if (strlen(position) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Position = '%s'", position);
        changesMade++;
    }
    if (strlen(achievements) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Achievements = '%s'", achievements);
        changesMade++;
    }

    // If no changes were made, exit the function
    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE HistoryID = %d", historyId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating player history: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player history updated successfully.\n");
    }
}


void deletePlayerHistory(MYSQL* databaseObject) {
    int historyId;
    printf("Enter History ID to delete: ");
    historyId = getNum();

    if (!recordExists(databaseObject, "PlayerHistory", "HistoryID", historyId)) {
        printf("History ID %d does not exist.\n", historyId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM PlayerHistory WHERE HistoryID = %d", historyId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting player history: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player history deleted successfully.\n");
    }
}
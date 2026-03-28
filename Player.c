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

//Player CRUD

void createPlayer(MYSQL* databaseObject) {
    char firstName[255], lastName[255], nationality[255], position[255];
    char dateOfBirth[11];
    float marketValue;

    printf("Enter First Name: ");
    fgets(firstName, sizeof(firstName), stdin);
    firstName[strcspn(firstName, "\n")] = '\0';
    printf("Enter Last Name: ");
    fgets(lastName, sizeof(lastName), stdin);
    lastName[strcspn(lastName, "\n")] = '\0';

    do {
        printf("Enter Date of Birth (YYYY-MM-DD): ");
        scanf("%s", dateOfBirth);
        if (!isValidDate(dateOfBirth)) {
            printf("Invalid date format. Please use YYYY-MM-DD.\n");
        }
    } while (!isValidDate(dateOfBirth));

    clearInputBuffer(); 

    printf("Enter Nationality: ");
    fgets(nationality, sizeof(nationality), stdin);
    nationality[strcspn(nationality, "\n")] = '\0';

    printf("Enter Position: ");
    fgets(position, sizeof(position), stdin);
    position[strcspn(position, "\n")] = '\0';

    printf("Enter Market Value: ");
    scanf("%f", &marketValue);

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO Player (FirstName, LastName, DateOfBirth, Nationality, Position, MarketValue) "
        "VALUES ('%s', '%s', '%s', '%s', '%s', %.2f)",
        firstName, lastName, dateOfBirth, nationality, position, marketValue);

    if (mysql_query(databaseObject, query)) {
        printf("Error inserting player: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player added successfully.\n");
    }
}

void updatePlayer(MYSQL* databaseObject) {
    int playerId;
    char firstName[255] = "", lastName[255] = "", nationality[255] = "", position[255] = "";
    char dateOfBirth[11] = "";
    float marketValue = 0;

    // Prompt user for the Player ID
    printf("Enter Player ID to update: ");
    playerId = getNum();

    // Check if the player exists
    if (!recordExists(databaseObject, "Player", "PlayerID", playerId)) {
        printf("Player ID %d does not exist.\n", playerId);
        return;
    }

    // Gather user input for fields to update
    printf("Enter new First Name (leave empty to keep current): ");
    fgets(firstName, sizeof(firstName), stdin);
    firstName[strcspn(firstName, "\n")] = '\0'; // Remove newline character

    printf("Enter new Last Name (leave empty to keep current): ");
    fgets(lastName, sizeof(lastName), stdin);
    lastName[strcspn(lastName, "\n")] = '\0';

    printf("Enter new Date of Birth (YYYY-MM-DD, leave empty to keep current): ");
    fgets(dateOfBirth, sizeof(dateOfBirth), stdin);
    dateOfBirth[strcspn(dateOfBirth, "\n")] = '\0';

    printf("Enter new Nationality (leave empty to keep current): ");
    fgets(nationality, sizeof(nationality), stdin);
    nationality[strcspn(nationality, "\n")] = '\0';

    printf("Enter new Position (leave empty to keep current): ");
    fgets(position, sizeof(position), stdin);
    position[strcspn(position, "\n")] = '\0';

    printf("Enter new Market Value (0 to keep current): ");
    scanf("%f", &marketValue);
    clearInputBuffer();

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE Player SET ");
    int changesMade = 0;

    if (strlen(firstName) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "FirstName = '%s'", firstName);
        changesMade++;
    }
    if (strlen(lastName) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "LastName = '%s'", lastName);
        changesMade++;
    }
    if (strlen(dateOfBirth) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "DateOfBirth = '%s'", dateOfBirth);
        changesMade++;
    }
    if (strlen(nationality) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Nationality = '%s'", nationality);
        changesMade++;
    }
    if (strlen(position) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Position = '%s'", position);
        changesMade++;
    }
    if (marketValue > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "MarketValue = %.2f", marketValue);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE PlayerID = %d", playerId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating player: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player updated successfully.\n");
    }
}

void readPlayers(MYSQL* databaseObject) {
    const char* query = "SELECT PlayerID, FirstName, LastName, DateOfBirth, Nationality, Position, MarketValue FROM Player";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading players: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    // Print the headers with fixed-width formatting
    printf("\n%-10s %-15s %-15s %-15s %-15s %-15s %-15s\n",
        "PlayerID", "FirstName", "LastName", "DateOfBirth", "Nationality", "Position", "MarketValue");
    printf("----------------------------------------------------------------------------------------------------------\n");

    // Print each row with fixed-width formatting
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-10s %-15s %-15s %-15s %-15s %-15s %-15s\n",
            row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
    }
    mysql_free_result(res);
}

// Updated deletePlayer function
void deletePlayer(MYSQL* databaseObject) {
    int playerId;
    printf("Enter Player ID to delete: ");
    playerId = getNum();

    if (!recordExists(databaseObject, "Player", "PlayerID", playerId)) {
        printf("Player ID %d does not exist.\n", playerId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM Player WHERE PlayerID = %d", playerId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting player: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Player deleted successfully.\n");
    }
}



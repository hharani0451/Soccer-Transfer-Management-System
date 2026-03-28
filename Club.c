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

//Club CRUD

void createClub(MYSQL* databaseObject) {
    char clubName[255], country[255], director[255];
    float playerBudget;
    int officialId, leagueId;

    printf("Enter new Club Name: ");
    fgets(clubName, sizeof(clubName), stdin);
    clubName[strcspn(clubName, "\n")] = '\0';

    printf("Enter new Country: ");
    fgets(country, sizeof(country), stdin);
    country[strcspn(country, "\n")] = '\0';

    printf("Enter new Director: ");
    fgets(director, sizeof(director), stdin);
    director[strcspn(director, "\n")] = '\0';

    printf("Enter new Player Budget: ");
    scanf("%f", &playerBudget);
    clearInputBuffer();

    printf("\nAvailable Officials:\n");
    readOfficials(databaseObject);

    // Get Official ID with validation
    do {
        printf("Enter new Official ID: ");
        officialId = getNum();
        if (!recordExists(databaseObject, "Officials", "OfficialID", officialId)) {
            printf("Invalid Official ID. Please enter a valid ID.\n");
        }
    } while (!recordExists(databaseObject, "Officials", "OfficialID", officialId));

    printf("\nAvailable Leagues:\n");
    readLeagues(databaseObject);

    // Get League ID with validation
    do {
        printf("Enter new League ID: ");
        leagueId = getNum();
        if (!recordExists(databaseObject, "League", "LeagueID", leagueId)) {
            printf("Invalid League ID. Please enter a valid ID.\n");
        }
    } while (!recordExists(databaseObject, "League", "LeagueID", leagueId));

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO Club (ClubName, Country, Director, PlayerBudget, OfficialID, LeagueID) "
        "VALUES ('%s', '%s', '%s', %.2f, %d, %d)",
        clubName, country, director, playerBudget, officialId, leagueId);

    if (mysql_query(databaseObject, query)) {
        printf("Error inserting club: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Club added successfully.\n");
    }
}

void readClubs(MYSQL* databaseObject) {
    const char* query = "SELECT ClubID, ClubName, Country, Director, PlayerBudget, OfficialID, LeagueID FROM Club";
    if (mysql_query(databaseObject, query)) {
        printf("Error reading clubs: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (res == NULL) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    // Print the headers with fixed-width formatting
    printf("\n%-10s %-20s %-15s %-15s %-15s %-15s %-15s\n",
        "ClubID", "ClubName", "Country", "Director", "PlayerBudget", "OfficialID", "LeagueID");
    printf("---------------------------------------------------------------------------------------------------------\n");

    // Print each row with fixed-width formatting
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-10s %-20s %-15s %-15s %-15s %-15s %-15s\n",
            row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
    }
    mysql_free_result(res);
}

void updateClub(MYSQL* databaseObject) {
    int clubId;
    char clubName[255] = "", country[255] = "", director[255] = "";
    float playerBudget = 0;
    int officialId = 0, leagueId = 0;

    printf("Enter Club ID to update: ");
    clubId = getNum();

    if (!recordExists(databaseObject, "Club", "ClubID", clubId)) {
        printf("Club ID %d does not exist.\n", clubId);
        return;
    }

    // Gather user input for fields to update
    printf("Enter new Club Name (leave empty to keep current): ");
    fgets(clubName, sizeof(clubName), stdin);
    clubName[strcspn(clubName, "\n")] = '\0';

    printf("Enter new Country (leave empty to keep current): ");
    fgets(country, sizeof(country), stdin);
    country[strcspn(country, "\n")] = '\0';

    printf("Enter new Director (leave empty to keep current): ");
    fgets(director, sizeof(director), stdin);
    director[strcspn(director, "\n")] = '\0';

    printf("Enter new Player Budget (0 to keep current): ");
    scanf("%f", &playerBudget);
    clearInputBuffer();

    printf("Enter new Official ID (leave empty to keep current): ");
    char input[20]; // Temporary buffer to store user input
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if (strlen(input) == 0) {
        officialId = 0; // Keep current value
    }
    else {
        officialId = atoi(input);
        if (!recordExists(databaseObject, "Officials", "OfficialID", officialId)) {
            printf("Invalid Official ID. Please enter a valid ID.\n");
            return;
        }
    }

    printf("Enter new League ID (leave empty to keep current): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    if (strlen(input) == 0) {
        leagueId = 0; // Keep current value
    }
    else {
        leagueId = atoi(input);
        if (!recordExists(databaseObject, "League", "LeagueID", leagueId)) {
            printf("Invalid League ID. Please enter a valid ID.\n");
            return;
        }
    }

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE Club SET ");
    int changesMade = 0;

    if (strlen(clubName) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "ClubName = '%s'", clubName);
        changesMade++;
    }

    if (strlen(country) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Country = '%s'", country);
        changesMade++;
    }

    if (strlen(director) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Director = '%s'", director);
        changesMade++;
    }

    if (playerBudget > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "PlayerBudget = %.2f", playerBudget);
        changesMade++;
    }

    if (officialId > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "OfficialID = %d", officialId);
        changesMade++;
    }

    if (leagueId > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "LeagueID = %d", leagueId);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE ClubID = %d", clubId);

    // Execute the query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating club: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Club updated successfully.\n");
    }
}


void deleteClub(MYSQL* databaseObject) {
    int clubId;
    printf("Enter Club ID to delete: ");
    clubId = getNum();

    if (!recordExists(databaseObject, "Club", "ClubID", clubId)) {
        printf("Club ID %d does not exist.\n", clubId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM Club WHERE ClubID = %d", clubId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting club: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Club deleted successfully.\n");
    }
}
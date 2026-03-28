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
// League CRUD
void createLeague(MYSQL* databaseObject) {
    char leagueName[255], country[255], tier[255];

    printf("Enter League Name: ");
    fgets(leagueName, sizeof(leagueName), stdin);
    leagueName[strcspn(leagueName, "\n")] = '\0';
    printf("Enter Country: ");
    fgets(country, sizeof(country), stdin);
    country[strcspn(country, "\n")] = '\0';
    printf("Enter Tier: ");
    fgets(tier, sizeof(tier), stdin);
    tier[strcspn(tier, "\n")] = '\0';

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO League (LeagueName, Country, Tier) VALUES ('%s', '%s', '%s')",
        leagueName, country, tier);

    if (mysql_query(databaseObject, query)) {
        printf("Error adding league: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("League added successfully.\n");
    }
}

void readLeagues(MYSQL* databaseObject) {
    const char* query = "SELECT LeagueID, LeagueName, Country, Tier FROM League";
    if (mysql_query(databaseObject, query)) {
        printf("Error fetching leagues: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (!res) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    printf("\n%-12s %-20s %-20s %-15s\n", "LeagueID", "LeagueName", "Country", "Tier");
    printf("--------------------------------------------------------------\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-12s %-20s %-20s %-15s\n", row[0], row[1], row[2], row[3]);
    }
    mysql_free_result(res);
}

void updateLeague(MYSQL* databaseObject) {
    int leagueId;
    char leagueName[255] = "", country[255] = "", tier[255] = "";

    printf("Enter League ID to update: ");
    leagueId = getNum();

    if (!recordExists(databaseObject, "League", "LeagueID", leagueId)) {
        printf("Error: League ID %d does not exist.\n", leagueId);
        return;
    }

    // Gather user input for optional updates
    printf("Enter new League Name (leave empty to keep current): ");
    fgets(leagueName, sizeof(leagueName), stdin);
    leagueName[strcspn(leagueName, "\n")] = '\0';

    printf("Enter new Country (leave empty to keep current): ");
    fgets(country, sizeof(country), stdin);
    country[strcspn(country, "\n")] = '\0';

    printf("Enter new Tier (leave empty to keep current): ");
    fgets(tier, sizeof(tier), stdin);
    tier[strcspn(tier, "\n")] = '\0';

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE League SET ");
    int changesMade = 0;

    if (strlen(leagueName) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "LeagueName = '%s'", leagueName);
        changesMade++;
    }

    if (strlen(country) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Country = '%s'", country);
        changesMade++;
    }

    if (strlen(tier) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "Tier = '%s'", tier);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE LeagueID = %d", leagueId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating league: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("League updated successfully.\n");
    }
}


void deleteLeague(MYSQL* databaseObject) {
    int leagueId;

    printf("Enter League ID to delete: ");
    leagueId = getNum();

    if (!recordExists(databaseObject, "League", "LeagueID", leagueId)) {
        printf("Error: League ID %d does not exist.\n", leagueId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM League WHERE LeagueID = %d", leagueId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting league: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("League deleted successfully.\n");
    }
}
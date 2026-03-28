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

// Official CRUD
void createOfficial(MYSQL* databaseObject) {
    char associationName[255], associatedLeague[255], contactInfo[255];

    printf("Enter Association Name: ");
    scanf("%s", associationName);
    printf("Enter Associated League: ");
    scanf("%s", associatedLeague);
    printf("Enter Contact Info: ");
    scanf("%s", contactInfo);

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE,
        "INSERT INTO Officials (AssociationName, AssociatedLeague, ContactInfo) VALUES ('%s', '%s', '%s')",
        associationName, associatedLeague, contactInfo);

    if (mysql_query(databaseObject, query)) {
        printf("Error adding official: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Official added successfully.\n");
    }
}

void readOfficials(MYSQL* databaseObject) {
    const char* query = "SELECT OfficialID, AssociationName, AssociatedLeague, ContactInfo FROM Officials";
    if (mysql_query(databaseObject, query)) {
        printf("Error fetching officials: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_RES* res = mysql_store_result(databaseObject);
    if (!res) {
        printf("Error retrieving result: %s\n", mysql_error(databaseObject));
        return;
    }

    MYSQL_ROW row;
    printf("\n%-12s %-20s %-20s %-25s\n", "OfficialID", "AssociationName", "AssociatedLeague", "ContactInfo");
    printf("------------------------------------------------------------------\n");
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%-12s %-20s %-20s %-25s\n", row[0], row[1], row[2], row[3]);
    }
    mysql_free_result(res);
}


void updateOfficial(MYSQL* databaseObject) {
    int officialId;
    char associationName[255] = "", associatedLeague[255] = "", contactInfo[255] = "";

    printf("Enter Official ID to update: ");
    officialId = getNum();

    if (!recordExists(databaseObject, "Officials", "OfficialID", officialId)) {
        printf("Error: Official ID %d does not exist.\n", officialId);
        return;
    }

    // Gather user input for optional updates
    printf("Enter new Association Name (leave empty to keep current): ");
    fgets(associationName, sizeof(associationName), stdin);
    associationName[strcspn(associationName, "\n")] = '\0';

    printf("Enter new Associated League (leave empty to keep current): ");
    fgets(associatedLeague, sizeof(associatedLeague), stdin);
    associatedLeague[strcspn(associatedLeague, "\n")] = '\0';

    printf("Enter new Contact Info (leave empty to keep current): ");
    fgets(contactInfo, sizeof(contactInfo), stdin);
    contactInfo[strcspn(contactInfo, "\n")] = '\0';

    // Construct the SQL query dynamically
    char query[MAX_STRING_SIZE];
    strcpy(query, "UPDATE Officials SET ");
    int changesMade = 0;

    if (strlen(associationName) > 0) {
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "AssociationName = '%s'", associationName);
        changesMade++;
    }

    if (strlen(associatedLeague) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "AssociatedLeague = '%s'", associatedLeague);
        changesMade++;
    }

    if (strlen(contactInfo) > 0) {
        if (changesMade > 0) strcat(query, ", ");
        snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), "ContactInfo = '%s'", contactInfo);
        changesMade++;
    }

    if (changesMade == 0) {
        printf("No changes were made.\n");
        return;
    }

    // Append the WHERE clause
    snprintf(query + strlen(query), MAX_STRING_SIZE - strlen(query), " WHERE OfficialID = %d", officialId);

    // Execute the SQL query
    if (mysql_query(databaseObject, query)) {
        printf("Error updating official: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Official updated successfully.\n");
    }
}


void deleteOfficial(MYSQL* databaseObject) {
    int officialId;

    printf("Enter Official ID to delete: ");
    officialId = getNum();

    if (!recordExists(databaseObject, "Officials", "OfficialID", officialId)) {
        printf("Error: Official ID %d does not exist.\n", officialId);
        return;
    }

    char query[MAX_STRING_SIZE];
    snprintf(query, MAX_STRING_SIZE, "DELETE FROM Officials WHERE OfficialID = %d", officialId);

    if (mysql_query(databaseObject, query)) {
        printf("Error deleting official: %s\n", mysql_error(databaseObject));
    }
    else {
        printf("Official deleted successfully.\n");
    }
}
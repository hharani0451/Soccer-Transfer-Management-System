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

// Management Functions

void managePlayers(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Players --------\n");
    printf("1. Add New Player\n");
    printf("2. View All Players\n");
    printf("3. Update Player Information\n");
    printf("4. Delete Player Record\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createPlayer(databaseObject);
        break;
    case READ:
        readPlayers(databaseObject);
        break;
    case UPDATE:
        updatePlayer(databaseObject);
        break;
    case DELETE_RECORD:
        deletePlayer(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void managePlayerHistory(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Player History --------\n");
    printf("1. Add Player History\n");
    printf("2. View Player History\n");
    printf("3. Update Player History\n");
    printf("4. Delete Player History\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createPlayerHistory(databaseObject);
        break;
    case READ:
        readPlayerHistory(databaseObject);
        break;
    case UPDATE:
        updatePlayerHistory(databaseObject);
        break;
    case DELETE_RECORD:
        deletePlayerHistory(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageTransfers(MYSQL* databaseObject) 
{
    int choice;
    printf("\n-------- Manage Transfers --------\n");
    printf("1. Add Transfer\n");
    printf("2. View Transfers\n");
    printf("3. Update Transfer\n");
    printf("4. Delete Transfer\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) 
    {
    case CREATE:
        createTransfer(databaseObject);
        break;
    case READ:
        readTransfers(databaseObject);
        break;
    case UPDATE:
        updateTransfer(databaseObject);
        break;
    case DELETE_RECORD:
        deleteTransfer(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageFinancialTransactions(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Financial Transactions --------\n");
    printf("1. Add Financial Transaction\n");
    printf("2. View Financial Transactions\n");
    printf("3. Update Financial Transaction\n");
    printf("4. Delete Financial Transaction\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createFinancialTransaction(databaseObject);
        break;
    case READ:
        readFinancialTransactions(databaseObject);
        break;
    case UPDATE:
        updateFinancialTransaction(databaseObject);
        break;
    case DELETE_RECORD:
        deleteFinancialTransaction(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageOfficials(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Officials --------\n");
    printf("1. Add New Official\n");
    printf("2. View All Officials\n");
    printf("3. Update Official Information\n");
    printf("4. Delete Official Record\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createOfficial(databaseObject);
        break;
    case READ:
        readOfficials(databaseObject);
        break;
    case UPDATE:
        updateOfficial(databaseObject);
        break;
    case DELETE_RECORD:
        deleteOfficial(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageClubs(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Clubs --------\n");
    printf("1. Add New Club\n");
    printf("2. View All Clubs\n");
    printf("3. Update Club Information\n");
    printf("4. Delete Club Record\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createClub(databaseObject);
        break;
    case READ:
        readClubs(databaseObject);
        break;
    case UPDATE:
        updateClub(databaseObject);
        break;
    case DELETE_RECORD:
        deleteClub(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageLeagues(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Leagues --------\n");
    printf("1. Add New League\n");
    printf("2. View All Leagues\n");
    printf("3. Update League Information\n");
    printf("4. Delete League Record\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createLeague(databaseObject);
        break;
    case READ:
        readLeagues(databaseObject);
        break;
    case UPDATE:
        updateLeague(databaseObject);
        break;
    case DELETE_RECORD:
        deleteLeague(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}

void manageContracts(MYSQL* databaseObject) {
    int choice;
    printf("\n-------- Manage Contracts --------\n");
    printf("1. Add New Contract\n");
    printf("2. View All Contracts\n");
    printf("3. Update Contract Information\n");
    printf("4. Delete Contract Record\n");
    printf("5. Back to Main Menu\n");
    printf("Select an option (1-5): ");
    choice = getNum();

    switch (choice) {
    case CREATE:
        createContract(databaseObject);
        break;
    case READ:
        readContracts(databaseObject);
        break;
    case UPDATE:
        updateContract(databaseObject);
        break;
    case DELETE_RECORD:
        deleteContract(databaseObject);
        break;
    default:
        printf("Returning to main menu.\n");
    }
}
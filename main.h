#ifndef MAIN_H
#define MAIN_H

#include <mysql.h>

// Function Prototypes
int getNum(void);
void clearInputBuffer();
int recordExists(MYSQL* databaseObject, const char* table, const char* column, int id);
int isValidDate(const char* date);


// Management Functions
void managePlayers(MYSQL* databaseObject);
void manageClubs(MYSQL* databaseObject);
void manageContracts(MYSQL* databaseObject);
void managePlayerHistory(MYSQL* databaseObject);
void manageTransfers(MYSQL* databaseObject);
void manageFinancialTransactions(MYSQL* databaseObject);
void manageOfficials(MYSQL* databaseObject);
void manageLeagues(MYSQL* databaseObject);

//Contract CRUD
void createContract(MYSQL* databaseObject);
void readContracts(MYSQL* databaseObject);
void updateContract(MYSQL* databaseObject);
void deleteContract(MYSQL* databaseObject);

//Club CRUD
void createClub(MYSQL* databaseObject);
void readClubs(MYSQL* databaseObject);
void updateClub(MYSQL* databaseObject);
void deleteClub(MYSQL* databaseObject);

//Players CRUD
void createPlayer(MYSQL* databaseObject);
void updatePlayer(MYSQL* databaseObject);
void readPlayers(MYSQL* databaseObject);
void deletePlayer(MYSQL* databaseObject);

// Official CRUD
void createOfficial(MYSQL* databaseObject);
void readOfficials(MYSQL* databaseObject);
void updateOfficial(MYSQL* databaseObject);
void deleteOfficial(MYSQL* databaseObject);

// League CRUD
void createLeague(MYSQL* databaseObject);
void readLeagues(MYSQL* databaseObject);
void updateLeague(MYSQL* databaseObject);
void deleteLeague(MYSQL* databaseObject);


// CRUD Prototypes for PlayerHistory
void createPlayerHistory(MYSQL* databaseObject);
void readPlayerHistory(MYSQL* databaseObject);
void updatePlayerHistory(MYSQL* databaseObject);
void deletePlayerHistory(MYSQL* databaseObject);

// CRUD Prototypes for Transfer
void createTransfer(MYSQL* databaseObject);
void readTransfers(MYSQL* databaseObject);
void updateTransfer(MYSQL* databaseObject);
void deleteTransfer(MYSQL* databaseObject);

// CRUD Prototypes for FinancialTransaction
void createFinancialTransaction(MYSQL* databaseObject);
void readFinancialTransactions(MYSQL* databaseObject);
void updateFinancialTransaction(MYSQL* databaseObject);
void deleteFinancialTransaction(MYSQL* databaseObject);

#endif
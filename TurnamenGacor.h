#ifndef TURNAMEN_GACOR_H
#define TURNAMEN_GACOR_H

#include <iostream>
using namespace std;

typedef struct Player *adrPlayer;
typedef struct Team *adrTeam;

struct Player {
    int id;
    string nickname;
    string role;
    int points;
    adrPlayer next;
};

struct Team {
    string name;
    string kampus;
    string coach;
    int lastMatch;
    int placementPoint;
    int lastPosition;
    adrPlayer player;
    adrTeam next;
};

struct Tournament {
    adrTeam firstTeam;
    adrPlayer freeList;
};

void createTournament(Tournament &t);
void createTeam(Tournament &t);
void createPlayer(Tournament &t);
bool inputPemain(Tournament &t, adrPlayer &daftar, int jumlah);
void insertTeam(adrTeam &teams, adrTeam newTeam);
void insertPlayer(adrPlayer &head, adrPlayer newPlayer);
adrTeam findTeam(adrTeam teams, string name);
adrPlayer findPlayer(Tournament &t, int id);
void searchTeam(Tournament &t);
void searchPlayer(Tournament &t);
void showAllTeams(adrTeam teams);
void showAllPlayers(Tournament &t);
void editTeam(Tournament &t);
void editPlayer(Tournament &t);
void deleteFirstTeam(adrTeam &head, adrTeam &p);
void deleteLastTeam(adrTeam &head, adrTeam &p);
void deleteAfterTeam(adrTeam prev, adrTeam &p);
void deleteFirstPlayer(adrPlayer &head, adrPlayer &p);
void deleteLastPlayer(adrPlayer &head, adrPlayer &p);
void deleteAfterPlayer(adrPlayer prev, adrPlayer &p);
void assignPlayer(Tournament &t);
void releasePlayer(Tournament &t);
void deleteTeam(Tournament &t);
void deletePlayer(Tournament &t);
bool isRelated(Tournament &t);
int countPlayers(adrTeam team);
void showPlayerCount(Tournament &t);
int countTeams(Tournament &t);
bool validResult(adrTeam teams, adrTeam tim, int match, int posisi);
void updatePoint(Tournament &t);
void leaderboard(Tournament &t);
void teamStanding(adrTeam teams);
void disqualifyTeam(Tournament &t);

#endif

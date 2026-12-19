#ifndef DFS_H_INCLUDED
#define DFS_H_INCLUDED

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

typedef struct User *adrUser;
typedef struct Friend *adrFriend;
typedef struct Circle *adrCircle;
typedef struct CircleMember *adrCircleMember;

struct Friend {
    adrUser user;
    adrFriend next;
};

struct User {
    int ID;
    string username;
    bool visited;
    bool inStack;
    adrUser parent;
    adrFriend firstFriend;
    adrUser next;
};

struct CircleMember {
    adrUser user;
    adrCircleMember next;
};

struct Circle {
    string name;
    adrCircleMember firstMember;
    adrCircle next;
};

struct Graph {
    adrUser first;
    adrCircle firstCircle;
};

void createGraph(Graph &G);

adrUser findUser(Graph G, int ID);
void addUser(Graph &G, int ID, string username);

void addFriendship(Graph &G, int ID1, int ID2);

adrCircle findCircle(Graph G, string circleName);
void addCircle(Graph &G, string circleName);
void addCircleMember(Graph &G, string circleName, int userID);

void loadEdges(Graph &G);
void loadCircles(Graph &G);

void displayNetwork(Graph G);
void displayCircles(Graph G);

bool DFS(adrUser current, adrUser previous,
         adrUser &cycleStart, adrUser &cycleEnd);

bool detectCycle(Graph &G);
void displayCycle(adrUser start, adrUser end);

void printLine();
void printHeader(string title);
void printSuccess(string message);
void printError(string message);
#endif

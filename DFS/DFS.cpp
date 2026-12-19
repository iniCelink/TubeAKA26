#include "DFS.h"
#include "DFS.h"
#include <sstream>


void printLine() {
    cout << "+--------------------------------------------------+" << endl;
}

void printHeader(string title) {
    printLine();
    cout << "| " << title << endl;
    printLine();
}

void printSuccess(string message) {
    cout << "\n[ SUCCESS ] " << message << endl;
}

void printError(string message) {
    cout << "\n[ ERROR ] " << message << endl;
}


void createGraph(Graph &G) {
    G.first = NULL;
    G.firstCircle = NULL;
}

adrUser findUser(Graph G, int ID) {
    adrUser P = G.first;

    while (P != NULL) {
        if (P->ID == ID) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

void addUser(Graph &G, int ID, string username) {
    if (findUser(G, ID) != NULL) {
        cout << "User ID already exists!" << endl;
        return;
    }

    adrUser P = new User;

    P->ID = ID;
    P->username = username;
    P->visited = false;
    P->inStack = false;
    P->parent = NULL;
    P->firstFriend = NULL;
    P->next = G.first;

    G.first = P;

    cout << "User @" << username
         << " added successfully!" << endl;
}

void addFriendship(Graph &G, int ID1, int ID2) {
    if (ID1 == ID2) {
        cout << "Cannot befriend yourself!" << endl;
        return;
    }

    adrUser U1 = findUser(G, ID1);
    adrUser U2 = findUser(G, ID2);

    if (U1 == NULL || U2 == NULL) {
        cout << "One or both users do not exist!" << endl;
        return;
    }

    adrFriend P = U1->firstFriend;

    while (P != NULL) {
        if (P->user == U2) {
            cout << "Friendship already exists!" << endl;
            return;
        }

        P = P->next;
    }

    adrFriend F1 = new Friend;
    F1->user = U2;
    F1->next = U1->firstFriend;
    U1->firstFriend = F1;

    adrFriend F2 = new Friend;
    F2->user = U1;
    F2->next = U2->firstFriend;
    U2->firstFriend = F2;

    cout << "Friendship added successfully!" << endl;
}

void displayNetwork(Graph G) {

    adrUser U = G.first;

    printHeader("FRIENDSHIP NETWORK");

    if (U == NULL) {
        cout << "| No users found." << endl;
        printLine();
        return;
    }

    cout << "| USER ID   | USERNAME       | FRIENDS" << endl;
    printLine();

    while (U != NULL) {

        cout << "| " << U->ID;

        cout << "       | @" << U->username;

        adrFriend F = U->firstFriend;

        cout << "          | ";

        if (F == NULL) {
            cout << "No friends";
        }

        while (F != NULL) {
            cout << "@" << F->user->username;

            if (F->next != NULL) {
                cout << ", ";
            }

            F = F->next;
        }

        cout << endl;

        U = U->next;
    }

    printLine();
}

adrCircle findCircle(Graph G, string circleName) {
    adrCircle C = G.firstCircle;

    while (C != NULL) {
        if (C->name == circleName) {
            return C;
        }

        C = C->next;
    }

    return NULL;
}

void addCircle(Graph &G, string circleName) {
    if (findCircle(G, circleName) != NULL) {
        return;
    }

    adrCircle C = new Circle;

    C->name = circleName;
    C->firstMember = NULL;
    C->next = G.firstCircle;

    G.firstCircle = C;
}

void addCircleMember(Graph &G, string circleName, int userID) {
    adrUser U = findUser(G, userID);

    if (U == NULL) {
        string username = "user" + to_string(userID);
        addUser(G, userID, username);
        U = findUser(G, userID);
    }

    adrCircle C = findCircle(G, circleName);

    if (C == NULL) {
        addCircle(G, circleName);
        C = findCircle(G, circleName);
    }

    adrCircleMember P = C->firstMember;

    while (P != NULL) {
        if (P->user == U) {
            return;
        }

        P = P->next;
    }

    adrCircleMember M = new CircleMember;

    M->user = U;
    M->next = C->firstMember;
    C->firstMember = M;
}

void loadEdges(Graph &G) {
    ifstream file("0.edges");

    if (!file.is_open()) {
        cout << "Failed to open 0.edges!" << endl;
        return;
    }

    int ID1, ID2;
    int edgeCount = 0;

    while (file >> ID1 >> ID2) {
        adrUser U1 = findUser(G, ID1);
        adrUser U2 = findUser(G, ID2);

        if (U1 == NULL) {
            string username = "user" + to_string(ID1);
            addUser(G, ID1, username);
        }

        if (U2 == NULL) {
            string username = "user" + to_string(ID2);
            addUser(G, ID2, username);
        }

        U1 = findUser(G, ID1);
        U2 = findUser(G, ID2);

        if (ID1 == ID2) {
            continue;
        }

        bool exists = false;
        adrFriend F = U1->firstFriend;

        while (F != NULL) {
            if (F->user == U2) {
                exists = true;
                break;
            }

            F = F->next;
        }

        if (!exists) {
            adrFriend F1 = new Friend;
            F1->user = U2;
            F1->next = U1->firstFriend;
            U1->firstFriend = F1;

            adrFriend F2 = new Friend;
            F2->user = U1;
            F2->next = U2->firstFriend;
            U2->firstFriend = F2;

            edgeCount++;
        }
    }

    file.close();

    cout << "Successfully loaded " << edgeCount
         << " friendships from 0.edges." << endl;
}

void loadCircles(Graph &G) {
    ifstream file("0.circles");

    if (!file.is_open()) {
        cout << "Failed to open 0.circles!" << endl;
        return;
    }

    string line;
    int circleCount = 0;
    int memberCount = 0;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string circleName;
        int userID;

        if (!(ss >> circleName)) {
            continue;
        }

        if (findCircle(G, circleName) == NULL) {
            addCircle(G, circleName);
            circleCount++;
        }

        while (ss >> userID) {
            addCircleMember(G, circleName, userID);
            memberCount++;
        }
    }

    file.close();

    cout << "Successfully loaded "
         << circleCount << " circles and "
         << memberCount << " circle memberships."
         << endl;
}

void displayCircles(Graph G) {

    adrCircle C = G.firstCircle;

    printHeader("SOCIAL CIRCLES");

    if (C == NULL) {
        cout << "| No social circles found." << endl;
        printLine();
        return;
    }

    while (C != NULL) {

        cout << "| CIRCLE: " << C->name << endl;

        cout << "| MEMBERS: ";

        adrCircleMember M = C->firstMember;

        if (M == NULL) {
            cout << "No members";
        }

        while (M != NULL) {

            cout << "@" << M->user->username;

            if (M->next != NULL) {
                cout << ", ";
            }

            M = M->next;
        }

        cout << endl;
        printLine();

        C = C->next;
    }
}

bool DFS(adrUser current, adrUser previous,
         adrUser &cycleStart, adrUser &cycleEnd) {

    current->visited = true;
    current->inStack = true;

    adrFriend F = current->firstFriend;

    while (F != NULL) {
        adrUser neighbor = F->user;

        if (neighbor == previous) {
            F = F->next;
            continue;
        }

        if (!neighbor->visited) {
            neighbor->parent = current;

            if (DFS(neighbor, current, cycleStart, cycleEnd)) {
                return true;
            }
        }
        else if (neighbor->inStack) {
            cycleStart = neighbor;
            cycleEnd = current;

            return true;
        }

        F = F->next;
    }

    current->inStack = false;

    return false;
}

bool detectCycle(Graph &G) {
    adrUser U = G.first;

    adrUser cycleStart = NULL;
    adrUser cycleEnd = NULL;

    while (U != NULL) {
        U->visited = false;
        U->inStack = false;
        U->parent = NULL;

        U = U->next;
    }

    U = G.first;

    while (U != NULL) {
        if (!U->visited) {
            if (DFS(U, NULL, cycleStart, cycleEnd)) {
                displayCycle(cycleStart, cycleEnd);
                return true;
            }
        }

        U = U->next;
    }

    cout << "\nNo friendship cycle detected!" << endl;

    return false;
}

void displayCycle(adrUser start, adrUser end) {
    cout << "\nFriendship cycle detected!" << endl;
    cout << "Cycle: ";

    adrUser P = end;

    cout << "@" << start->username;

    while (P != start && P != NULL) {
        cout << " <- @" << P->username;
        P = P->parent;
    }

    cout << " <- @" << start->username << endl;
}


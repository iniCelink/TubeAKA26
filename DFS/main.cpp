#include "DFS.h"

int main() {

    Graph socialNetwork;

    createGraph(socialNetwork);

    cout << "Loading social network dataset..." << endl;

    loadEdges(socialNetwork);
    loadCircles(socialNetwork);

    int choice;
    int user1, user2;

    do {
        cout << "\n";
        printHeader("SOCIAL MEDIA NETWORK");
        cout << "| [1] Add User" << endl;
        cout << "| [2] Add Friendship" << endl;
        cout << "| [3] Display Network" << endl;
        cout << "| [4] Display Social Circles" << endl;
        cout << "| [5] Detect Friendship Cycle" << endl;
        cout << "| [0] Exit" << endl;
        printLine();

        cout << "  Select option >> ";
        cin >> choice;

        switch (choice) {

            case 1: {
                string username;

                cout << "Enter User ID: ";
                cin >> user1;

                cout << "Enter Username: ";
                cin >> username;

                addUser(socialNetwork, user1, username);
                break;
            }

            case 2:
                cout << "Enter first User ID: ";
                cin >> user1;

                cout << "Enter second User ID: ";
                cin >> user2;

                addFriendship(socialNetwork, user1, user2);
                break;

            case 3:
                displayNetwork(socialNetwork);
                break;

            case 4:
                displayCircles(socialNetwork);
                break;

            case 5:
                detectCycle(socialNetwork);
                break;

            case 0:
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}

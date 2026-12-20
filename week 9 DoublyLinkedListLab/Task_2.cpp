#include "BoardGame.h"

int main() {
    BoardGame game;
    int choice;

    do {
        cout << "\n1. Add Player\n";
        cout << "2. Remove Player\n";
        cout << "3. Move to Next Player\n";
        cout << "4. Skip Current Player\n";
        cout << "5. Display Players\n";
        cout << "6. Check Winner\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, score;

            cout << "Enter Player ID: ";
            cin >> id;

            cout << "Enter Player Score: ";
            cin >> score;

            game.addPlayer(id, score);
        } else if (choice == 2) {
            int id;

            cout << "Enter Player ID to remove: ";
            cin >> id;

            if (game.removePlayer(id)) {
                cout << "Player removed successfully." << endl;
            } else {
                cout << "Player not found." << endl;
            }

            game.checkWinner();
        } else if (choice == 3) {
            game.nextTurn();
        } else if (choice == 4) {
            game.skipPlayer();
        } else if (choice == 5) {
            game.displayPlayers();
        } else if (choice == 6) {
            if (!game.checkWinner()) {
                cout << "Game is still in progress." << endl;
            }
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 0);

    return 0;
}

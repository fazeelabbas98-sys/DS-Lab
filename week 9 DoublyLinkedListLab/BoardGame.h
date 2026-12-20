#ifndef BOARDGAME_H
#define BOARDGAME_H

#include <iostream>
using namespace std;

class BoardGame {
private:
    struct Player {
        int playerID;
        int score;
        Player* next;

        Player(int id, int points) : playerID(id), score(points), next(nullptr) {}
    };

    Player* tail;
    Player* current;
    int playerCount;

public:
    BoardGame() : tail(nullptr), current(nullptr), playerCount(0) {}

    ~BoardGame() {
        while (playerCount > 0) {
            removePlayer(current->playerID);
        }
    }

    void addPlayer(int id, int score) {
        Player* newPlayer = new Player(id, score);

        if (tail == nullptr) {
            tail = newPlayer;
            tail->next = tail;
            current = tail;
        } else {
            newPlayer->next = tail->next;
            tail->next = newPlayer;
            tail = newPlayer;
        }

        playerCount++;
        cout << "Player added successfully." << endl;
    }

    bool removePlayer(int id) {
        if (tail == nullptr) {
            return false;
        }

        Player* previous = tail;
        Player* temp = tail->next;

        do {
            if (temp->playerID == id) {
                if (playerCount == 1) {
                    delete temp;
                    tail = nullptr;
                    current = nullptr;
                } else {
                    previous->next = temp->next;

                    if (temp == tail) {
                        tail = previous;
                    }

                    if (current == temp) {
                        current = temp->next;
                    }

                    delete temp;
                }

                playerCount--;
                return true;
            }

            previous = temp;
            temp = temp->next;
        } while (temp != tail->next);

        return false;
    }

    void nextTurn() {
        if (current == nullptr) {
            cout << "No players in the game." << endl;
            return;
        }

        current = current->next;
        cout << "Current Player: " << current->playerID
             << " | Score: " << current->score << endl;
    }

    void skipPlayer() {
        if (current == nullptr) {
            cout << "No players in the game." << endl;
            return;
        }

        if (playerCount == 1) {
            cout << "Only one player remains." << endl;
            return;
        }

        cout << "Player " << current->playerID << " skipped." << endl;
        current = current->next;
        cout << "Next Player: " << current->playerID << endl;
    }

    void displayPlayers() const {
        if (tail == nullptr) {
            cout << "No players in the game." << endl;
            return;
        }

        Player* temp = tail->next;

        do {
            cout << "Player ID: " << temp->playerID
                 << " | Score: " << temp->score << endl;
            temp = temp->next;
        } while (temp != tail->next);
    }

    bool checkWinner() const {
        if (playerCount == 1) {
            cout << "Winner is Player " << current->playerID
                 << " with score " << current->score << endl;
            return true;
        }

        if (playerCount == 0) {
            cout << "No players remain. Game over." << endl;
            return true;
        }

        return false;
    }

    int getPlayerCount() const {
        return playerCount;
    }
};

#endif

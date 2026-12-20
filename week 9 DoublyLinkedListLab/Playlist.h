#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <iostream>
#include <string>
using namespace std;

class Playlist {
private:
    struct Song {
        int songID;
        string songName;
        float duration;
        Song* next;
        Song* prev;

        Song(int id, const string& name, float time)
            : songID(id), songName(name), duration(time), next(nullptr), prev(nullptr) {}
    };

    Song* head;
    Song* tail;
    Song* current;

public:
    Playlist() : head(nullptr), tail(nullptr), current(nullptr) {}

    ~Playlist() {
        Song* temp = head;
        while (temp != nullptr) {
            Song* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    void addSong(int id, const string& name, float duration) {
        Song* newSong = new Song(id, name, duration);

        if (head == nullptr) {
            head = tail = current = newSong;
            return;
        }

        tail->next = newSong;
        newSong->prev = tail;
        tail = newSong;
    }

    bool deleteSong(const string& name) {
        Song* temp = head;

        while (temp != nullptr && temp->songName != name) {
            temp = temp->next;
        }

        if (temp == nullptr) {
            return false;
        }

        if (temp == head) {
            head = temp->next;
        }

        if (temp == tail) {
            tail = temp->prev;
        }

        if (temp->prev != nullptr) {
            temp->prev->next = temp->next;
        }

        if (temp->next != nullptr) {
            temp->next->prev = temp->prev;
        }

        if (current == temp) {
            current = temp->next != nullptr ? temp->next : temp->prev;
        }

        delete temp;

        if (head == nullptr) {
            tail = nullptr;
            current = nullptr;
        }

        return true;
    }

    void playNext() {
        if (current == nullptr) {
            cout << "Playlist is empty." << endl;
        } else if (current->next == nullptr) {
            cout << "Already at the last song." << endl;
        } else {
            current = current->next;
            cout << "Now Playing: " << current->songName << endl;
        }
    }

    void playPrevious() {
        if (current == nullptr) {
            cout << "Playlist is empty." << endl;
        } else if (current->prev == nullptr) {
            cout << "Already at the first song." << endl;
        } else {
            current = current->prev;
            cout << "Now Playing: " << current->songName << endl;
        }
    }

    void reversePlaylist() {
        Song* temp = nullptr;
        Song* node = head;

        while (node != nullptr) {
            temp = node->prev;
            node->prev = node->next;
            node->next = temp;
            node = node->prev;
        }

        temp = head;
        head = tail;
        tail = temp;
    }

    void displayPlaylist() const {
        if (head == nullptr) {
            cout << "Playlist is empty." << endl;
            return;
        }

        Song* temp = head;
        while (temp != nullptr) {
            cout << "Song ID: " << temp->songID
                 << " | Name: " << temp->songName
                 << " | Duration: " << temp->duration << " minutes" << endl;
            temp = temp->next;
        }
    }
};

#endif

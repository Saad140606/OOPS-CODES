#include <iostream>
#include <string>
using namespace std;

// ─── Abstract Base Class ──────────────────────────────────────

class Media {
protected:
    string title;
    int duration;
public:
    static int totalMedia;

    Media() : title(""), duration(0) {}
    Media(string t, int d) : title(t), duration(d) { totalMedia++; }

    virtual void play() = 0;   // pure virtual

    virtual void display() {
        cout << title << ", Duration: " << duration << " mins\n";
    }

    string getTitle()   { return title; }
    int    getDuration(){ return duration; }

    // Operator Overloading
    bool operator>(const Media& other) { return duration >  other.duration; }
    bool operator<(const Media& other) { return duration <  other.duration; }

    virtual ~Media() {}
};
int Media::totalMedia = 0;

// ─── Derived Classes ──────────────────────────────────────────

class Video : public Media {
public:
    Video() : Media() {}
    Video(string t, int d) : Media(t, d) {}

    void play() override {
        cout << "Playing Video: " << title << "\n";
    }
    void display() override {
        cout << "Video: " << title
             << ", Duration: " << duration << " mins\n";
    }
};

class Audio : public Media {
public:
    Audio() : Media() {}
    Audio(string t, int d) : Media(t, d) {}

    void play() override {
        cout << "Playing Audio: " << title << "\n";
    }
    void display() override {
        cout << "Audio: " << title
             << ", Duration: " << duration << " mins\n";
    }
};

class Podcast : public Media {
public:
    Podcast() : Media() {}
    Podcast(string t, int d) : Media(t, d) {}

    void play() override {
        cout << "Playing Podcast: " << title << "\n";
    }
    void display() override {
        cout << "Podcast: " << title
             << ", Duration: " << duration << " mins\n";
    }
};

// ─── MediaPlayer with Function Overloading ────────────────────

class MediaPlayer {
public:
    // Play normally
    void playMedia(Media* m) {
        m->play();
    }
    // Play at custom speed
    void playMedia(Media* m, float speed) {
        cout << m->getTitle() << " at " << speed << "x speed\n";
    }
    // Play for custom duration
    void playMedia(Media* m, int customDuration) {
        cout << m->getTitle() << " for " << customDuration << " mins\n";
    }
    // Play with settings string
    void playMedia(Media* m, string settings) {
        cout << m->getTitle() << " with " << settings << "\n";
    }
};

// ─── Main ─────────────────────────────────────────────────────

int main() {
    const int SIZE = 3;

    // Base class pointers array (runtime polymorphism)
    Media* items[SIZE];
    items[0] = new Video("Travel Vlog", 15);
    items[1] = new Audio("Relaxing Music", 5);
    items[2] = new Podcast("Tech Talk", 30);

    // Display all media
    cout << "Media Items:\n\n";
    for (int i = 0; i < SIZE; i++)
        items[i]->display();

    // Runtime polymorphism - play()
    cout << "\nPlaying Media:\n";
    for (int i = 0; i < SIZE; i++)
        items[i]->play();

    // Function overloading
    MediaPlayer mp;
    cout << "\nPlaying with Overloaded Functions:\n";
    mp.playMedia(items[0], 1.5f);               // float  -> speed
    mp.playMedia(items[1], 3);                  // int    -> duration
    mp.playMedia(items[2], string("custom settings")); // string -> settings

    // Operator overloading comparisons
    cout << "\nComparisons:\n";
    if (*items[2] > *items[0])
        cout << items[2]->getTitle() << " > " << items[0]->getTitle() << "\n";
    if (*items[1] < *items[0])
        cout << items[1]->getTitle() << " < " << items[0]->getTitle() << "\n";

    cout << "\nTotal Media Items: " << Media::totalMedia << "\n";

    // Clean up
    for (int i = 0; i < SIZE; i++)
        delete items[i];

    return 0;
}
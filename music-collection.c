#include <stdio.h>
#include <string.h>
#define MAXLEN 32


// Global Variables
struct song {
    char title[MAXLEN];
    char artist[MAXLEN];
    int plays;
};

struct song collection[] = {
    {"City of Night", "Miracle of Sound", 9},
    {"Open the Sky", "The Stupendium", 3},
    {"Heartache", "Toby Fox", 7},
    {"Paralyzed", "Aviators", 12},
    {"Fallen Leaves", "Miracle of Sound", 9},
    {"Monumental", "Aviators", 5},
    {"Fear of Flight", "Aviators", 4},
    {"Live and Learn", "Crush 40", 15},
    {"Mayday", "TheFatRat", 4},
    {"The World Revolving", "Toby Fox", 7}
};
int collectionSize = sizeof(collection) / sizeof(collection[0]);



// Input Functions

int GetIntInput() {
    int intIn;
    scanf("%d", &intIn);
    while (getchar() != '\n');     //throw away rest of line that is not integer
    return intIn;
}


void GetStringInput(char *str) {
    char c = getchar();
    int i = 0;
    while (c != '\n') {     //both throws away overflow and stops early if possible
        if (i < (MAXLEN - 1)) {       //don't overflow
            str[i] = c;
            i++;
        }
        c = getchar();
    }

    if (i == MAXLEN-1) {
        printf("Warning: String is too long, truncating to %d characters... \n", (MAXLEN - 1));
    }
    str[i] = '\0';    //end string with \0
    printf("\n");

    return;
}



// Functions

void ViewAllSongs() {
    //format: 1. Bohemian Rhapsody by Queen (15 plays)
    for (int i = 0; i < collectionSize; i++) {
        printf("%d. %s by %s (%d plays) \n",
            i+1, collection[i].title, collection[i].artist, collection[i].plays);
    }
    printf("\n");
    return;
}


void PlaySong() {
    char song[MAXLEN];

    printf("Enter song title to play: ");
    GetStringInput(song);

    for (int i = 0; i < collectionSize; i++) {
        if (strcmp(collection[i].title, song) == 0) {
            printf("Now playing: %s by %s \n", collection[i].title, collection[i].artist);
            printf("Play count updated to: %d \n\n", ++collection[i].plays);
            return;
        }
    }

    printf("%s not found \n\n", song);
    return;
}


void FindMostPlayed() {
    int highest = 0;    //this tracks the index of the most played song
    int highVal = collection[0].plays;  //this makes comparisons faster

    for (int i = 1; i < collectionSize; i++) {
        if (collection[i].plays > highVal) {
            highest = i;
            highVal = collection[i].plays;
        }
    }

    printf("Most played song: %s by %s (%d plays) \n\n",
        collection[highest].title, collection[highest].artist, highVal);
    return;
}


void SearchArtist() {
    char artist[MAXLEN];

    printf("Enter artist name: ");
    GetStringInput(artist);

    printf("Songs by %s: \n", artist);
    for (int i = 0; i < collectionSize; i++) {
        if (strcmp(collection[i].artist, artist) == 0) {
            printf("- %s (%d plays) \n", collection[i].title, collection[i].plays);
        }
    }

    printf("\n");
    return;
}


void ShowStats() {
    int playCount = 0;
    for (int i = 0; i < collectionSize; i++) {
        playCount += collection[i].plays;
    }

    printf("Collection Statistics: \n");
    printf("Total songs: %d \n", collectionSize);
    printf("Total plays: %d \n", playCount);
    printf("Average plays per song: %.1f \n\n", (playCount / (float)collectionSize));
    
    return;
}



// Main Function

int main() {

    printf("=== PERSONAL MUSIC COLLECTION ===\n\n");

    int n = 0;
    int quitN = 6;

    do {
        n = 0;

        //print main menu
        printf("Menu: \n");
        printf("1. View all songs \n");
        printf("2. Play a song \n");
        printf("3. Find most played song \n");
        printf("4. Search by artist \n");
        printf("5. Show statistics \n");
        printf("6. Quit \n\n");

        //get answer
        do {
            printf("Enter choice: ");
            n = GetIntInput();
        } while (n < 1 || n > quitN);       //only accept valid numbers
        printf("\n");


        //process main menu input
        if (n == 1) {
            ViewAllSongs();
        } else if (n == 2) {
            PlaySong();
        } else if (n == 3) {
            FindMostPlayed();
        } else if (n == 4) {
            SearchArtist();
        } else if (n == 5) {
            ShowStats();
        } else {
            printf("Quiting...");
        }
    } while (n != quitN);

    return 0;
}


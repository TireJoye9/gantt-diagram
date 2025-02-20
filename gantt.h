# header file
// Make sure that we don't have duplicate header files
#ifndef SORT_AND_SHUFFLE_H
#define SORT_AND_SHUFFLE_H

#define MAX_ARTISTS 4 // Change how many artists we can have
#define MAX_SONGS 3 // Change how many songs each artist has
#define MAX_LENGTH 100 // Change how long each character can be
#define MAX_TOTAL_SONGS (MAX_ARTISTS * MAX_SONGS) // Double the count so it can hold the artist/song pair

// Struct to store song-artist pairs
typedef struct {
    // If you change above constants then it will have an effect here
    char song[MAX_LENGTH];
    char artist[MAX_LENGTH];
    // task (char (char/int), dependecy (int)
} SongArtist;

// Function prototypes
void sortSongs(SongArtist *songList, int numOfSongs);
void shuffleSongs(SongArtist *songList, int numOfSongs);
int insertSongsForArtist(char songs[MAX_SONGS][MAX_LENGTH], char artists[MAX_ARTISTS][MAX_LENGTH]);
void ASCIIArt(const char *artist);
int isDuplicateArtist(char *artistName, char artists[MAX_ARTISTS][MAX_LENGTH], int artistCount);
void fiveSongCheck(SongArtist *flatSongs, SongArtist *shuffledSongs, int numOfSongs);

#endif // SORT_AND_SHUFFLE_H

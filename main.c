/*
 ============================================================================
 Name        : assignment1_RuhaRenu.c
 Author      : Ruha Renu
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include<stdbool.h>
#include <time.h>
#include "sortAndShuffle.h"

void getartistsong(char artists[][80],char unsorted_artists[][80], char songsArtist1[][80],char songsArtist2[][80], char songsArtist3[][80],char songsArtist4[][80],int *numOfArtists,int numSongsPerArtist[]);
void sortArtists(char sortedArtists[][80] , int *numOfArtists , int artistIndex[]);
void sortSongs(char songsToBeShuffled[][80], int numSongsPerArtist[], int z);
void shuffleSongs(char songsToBeShuffled[][180], int numOfSongs);
bool constraints(char songsToBeShuffled[][180], int numOfSongs);
bool rearrange(char songsToBeShuffled[][180], int numOfSongs);

int main(void)
{
	 setbuf(stdout, NULL);// stops output buffering
  char artists[4][80];//The array containing artists names
  char unsorted_artists[4][80];// artist before being sorted
  char shuffleunion[24][180];//union of all songs
  char songsArtist1[3][80];//Songs for Artist 1  
  char songsArtist2[3][80];//Songs for Artist 2
  char songsArtist3[3][80];//Songs for Artist 3
  char songsArtist4[3][80];//Songs for Artist 4
  int numOfArtists =0;//The total number of artists (Note it can be less than 4)
  int numSongsPerArtist[4]= {0};//The total number of songs for each artist (Note that less than 3 songs can be provided for each artist)

  FILE *file;
  char line[500]; // for ascii art
  file= fopen("ascii-text-art.txt", "r");

		if (file == NULL) {
			printf("Error: Could not open file.\n");
			return 1;
		}//opening file

		while (fgets(line, sizeof(line), file)) {
			printf("%s", line);
		}// reading file to print the art

		fclose(file);

/*
 * Use here functions that you should implement to insert artists and songs from the standard input.
 * Note that you also need to track the number of artists and the number of songs for each artist.
 */

 printf("\nWelcome!!\n\n");
 

 getartistsong(artists, unsorted_artists, songsArtist1, songsArtist2, songsArtist3, songsArtist4, &numOfArtists, numSongsPerArtist);
printf("\n");
// printf(" | The artists and songs you have entered | \n");
 // just for testing if the artists and songs are properly in the array
//  int b;
//  for(b=0;b<numOfArtists;b++)
//  {
	//  printf("%d: %s \n",(b+1),artists[b]);

	//  for(int c=0; c < numSongsPerArtist[b]; c++ )
	//  {
		//  switch(b)
		//  {
		//  case 0: printf("\tSong %d : %s \n",c+1,songsArtist1[c]);
		 	 	//  break;
		//  case 1:printf("\tSong %d : %s \n",c+1,songsArtist2[c]);
		 	 	//  break;
		//  case 2:printf("\tSong %d : %s \n",c+1,songsArtist3[c]);
		 	 	//  break;
		//  case 3:printf("\tSong %d : %s \n",c+1,songsArtist4[c]);
		 	 	//  break;

		//  }
	//  }
//  }

/*
 * Use here the function sortArtists to sort the array of the artists and sortSongs to sort the songs of each artist
 * Print each artist (alphabetically) and for each of them print the list of songs sorted alphabetically
 */

 int artistIndex[numOfArtists];//tracking the index of artists before sorting and after sorting
 sortArtists( artists , &numOfArtists , artistIndex);// calling the function to sort the artists alphabetically

 // Using this for loop to call the function to sort each list of songs per artist using switch statements

 int q=0;

for(q=0;q<numOfArtists;q++)
{
	switch(q)
	{
	 	 case 0: sortSongs(songsArtist1,numSongsPerArtist,q);
	 	 	 	 break;
	 	 case 1: sortSongs(songsArtist2,numSongsPerArtist,q);
	 	 	 	 break;
	 	 case 2: sortSongs(songsArtist3,numSongsPerArtist,q);
	 		 	 	 	 break;
	 	 case 3: sortSongs(songsArtist4,numSongsPerArtist,q);
	 		 	 	 	 break;
	}
}

// printing the alphabetically sorted artists and their alphabetically sorted songs

printf("Your sorted List !\n\n");

 for(int i = 0; i < numOfArtists ; i++)
 {
	 printf("%d : %s  \n",i+1, artists[i]);

	 for(int j=0; j< numSongsPerArtist[artistIndex[i]]; j++)
	 {
		switch(artistIndex[i])
		{
			case 0: printf("\t - %d : %s \n ",j + 1, songsArtist1[j]);
		 	 	 break;
			case 1: printf("\t - %d : %s \n ",j + 1, songsArtist2[j]);
				 	 break;
			case 2: printf("\t - %d : %s \n ",j + 1, songsArtist3[j]);
				 	 break;
			case 3: printf("\t - %d : %s \n ",j + 1, songsArtist4[j]);
				 	 break;

		}
	 }
 }

 // Associating the songs and artists together and putting all the input into a single array, also duplicating the songs to ensure that a song
 //appears twice in the play list

 int songIndex = 0;


    for (int i = 0; i < numOfArtists; i++)
    {
        if(i==0){
    	for (int j = 0; j < numSongsPerArtist[i]; j++)
        {

            strcpy(shuffleunion[songIndex], songsArtist1[j]);  // Copy song name
            strcat(shuffleunion[songIndex], " - ");
            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name

            songIndex++;

            strcpy(shuffleunion[songIndex], songsArtist1[j]);  // Copy song name
            strcat(shuffleunion[songIndex], " - ");
            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name

            songIndex++;

        }}
        else if (i==1)
        {
        	for (int j = 0; j < numSongsPerArtist[i]; j++)
        	        {
        	            // Format: "Song Name - Artist Name"
        	            strcpy(shuffleunion[songIndex], songsArtist2[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name


        	            songIndex++;

        	            strcpy(shuffleunion[songIndex], songsArtist2[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name

        	            songIndex++;
        	        }
        }
        else if (i==2)
        {
        	for (int j = 0; j < numSongsPerArtist[i]; j++)
        	        {
        	            // Format: "Song Name - Artist Name"
        	            strcpy(shuffleunion[songIndex], songsArtist3[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name

        	            songIndex++;

        	            strcpy(shuffleunion[songIndex], songsArtist3[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex], unsorted_artists[i]); // Append artist name

        	            songIndex++;
        	        }
        }
        else if(i==3)
        {
        	for (int j = 0; j < numSongsPerArtist[i]; j++)
        	        {
        	            // Format: "Song Name - Artist Name"
        	            strcpy(shuffleunion[songIndex], songsArtist4[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex],unsorted_artists[i]); // Append artist name

        	            songIndex++;

        	            strcpy(shuffleunion[songIndex], songsArtist4[j]);  // Copy song name
        	            strcat(shuffleunion[songIndex], " - ");
        	            strcat(shuffleunion[songIndex],unsorted_artists[i]); // Append artist name

        	            songIndex++;
        	        }
        }
    }


    // printing the shuffle union

    // printf("| The complete union list | \n");

    // for (int i = 0; i < songIndex; i++)
    //   {
        //   printf("%d: %s\n", i + 1,shuffleunion[i]);
    //   }


// Use here the function shuffleSongs to shuffle all the songs
// Print the list of shuffled songs

if(songIndex>=12)
{
	//shufflr songs
	shuffleSongs( shuffleunion, songIndex);
	//rearrage repeats the shuffle until the constraints have been meet
	if (rearrange(shuffleunion, songIndex)) 
	{
            // outputing the Playlist
	printf("\nYour Ultimate playlist\n\n");

	for (int i = 0; i < songIndex; i++)
		{
			printf("%d: %s\n", i + 1,shuffleunion[i]);
		}

    } 
	else 
	{
        printf("Failed to rearrange the playlist to satisfy constraints.\n");

		printf("\nYour Ultimate playlist\n\n");

	for (int i = 0; i < songIndex; i++)
		{
			printf("%d: %s\n", i + 1,shuffleunion[i]);
		}
    }

	 
}
else
{
	printf("Message: Since you have not entered atleast 6 songs , \n you may have to listen to the same song too soon...");
	//informing the user that the shuffle constraints wont work for if only 5 songs and bellow is entered
	shuffleSongs( shuffleunion, songIndex);

	    // outputing the Playlist
	printf("\nYour Ultimate playlist\n\n");

	for (int i = 0; i < songIndex; i++)
		{
			printf("%d: %s\n", i + 1,shuffleunion[i]);
		}

}
  return 0;
}





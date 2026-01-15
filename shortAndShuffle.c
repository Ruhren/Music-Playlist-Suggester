#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include<time.h>
#include "sortAndShuffle.h"
#define MAX_LENGTH 80



/*
* This method sorts the artists alphabetically. It takes as input:
* - sortedArtists: the array of artists that that should be sorted
* - numOfArtists: the total number of artists
*
*/

// a selection sort is used to sort
void sortArtists(char sortedArtists[][80] , int *numOfArtists , int artistIndex[])

	{
		int i,j,minIndex,minIndexChanged;// variables initialised
		char swap [MAX_LENGTH]; //

		//Initialisng artistIndex

		  for (i = 0; i < *numOfArtists; i++) {
		        artistIndex[i] = i;
		    }

		for (i = 0 ; i < ( *numOfArtists - 1 ); i++)
		{
			minIndex = i;
			minIndexChanged=0;
			for (j = i+1; j < *numOfArtists; j++)
			{
				if(_stricmp(sortedArtists[j], sortedArtists[minIndex]) < 0){
				                minIndex = j;
				                minIndexChanged =1;
				            }
			}
			 /* swap functions */
			 if(minIndexChanged == 1){
			                memset(swap, '$', MAX_LENGTH-2);
			                swap[MAX_LENGTH -1] = '\0';

			                //printf("%s\n", swap);

			                strcpy(swap,sortedArtists[i]);
			                strcpy(sortedArtists[i], sortedArtists[minIndex]);
			                strcpy(sortedArtists[minIndex], swap);
			                //minIndexChanged =0;

			                int temp= artistIndex[i];
			                artistIndex[i] = artistIndex[minIndex];
			                artistIndex[minIndex] = temp;


			            }


			}
		}

/*
* This method sorts the songs of a specific artist alphabetically. It takes as input:
* - songsOfAnArtist: the array of the songs of an artist that was provided from the standard input
* - numOfArtists: the number of artists provided from the standard input
*/
void sortSongs(char songsToBeSorted[][80], int numSongsPerArtist[], int z)
{
	int i,j,minIndex,minIndexChanged;
		char swap [MAX_LENGTH];

		for (i = 0 ; i < ( numSongsPerArtist[z] - 1 ); i++)
		{
			minIndex = i;
			for (j = i+1; j < numSongsPerArtist[z]; j++)
			{
				if(_stricmp(songsToBeSorted[j], songsToBeSorted[minIndex]) < 0){
				                minIndex = j;
				                minIndexChanged =1;
				            }
			}
			  //swap functions 
			 if(minIndexChanged == 1){
			                memset(swap, '$', MAX_LENGTH-2);
			                swap[MAX_LENGTH -1] = '\0';

			                //printf("%s\n", swap);

			                strcpy(swap,songsToBeSorted[i]);
			                strcpy(songsToBeSorted[i], songsToBeSorted[minIndex]);
			                strcpy(songsToBeSorted[minIndex], swap);
			                minIndexChanged =0;
			            }



			}

		
}

/*
* This method shuffles a set of songs. It takes as input:
* - songsToBeShuffled: the array of the songs that should be shuffled
* - numOfSongs: the number of songs to be shuffled
*/
void shuffleSongs(char songsToBeShuffled[][180], int numOfSongs)
{
	int i,j;
	char swap[100];
	srand(time(NULL));

	for(i = 0; i < numOfSongs; i++ )
		{
			j= rand()%numOfSongs;

			if(j!=i)
				{
					strcpy(swap,songsToBeShuffled[j]);
					strcpy(songsToBeShuffled[j],songsToBeShuffled[i]);
					strcpy(songsToBeShuffled[i],swap);

				}
		}
	

}

// Function to check if the playlist is valid
bool constraints(char songsToBeShuffled[][180], int numOfSongs) {
    for (int i = 0; i < numOfSongs; i++) {
        for (int j = i + 1; j < numOfSongs; j++) {
            if (strcmp(songsToBeShuffled[i], songsToBeShuffled[j]) == 0 && (j - i) < 6) {
                return false; // Constraint violated
            }
        }
    }
    return true; // All constraints satisfied
}

//funcrion to repeat the shuffle until the constraints is met

bool rearrange(char songsToBeShuffled[][180], int numOfSongs) {
    const int max_attempts = 10000000; // Maximum number of shuffling attempts
    int attempts = 0;

    while (!constraints(songsToBeShuffled, numOfSongs)) {
        shuffleSongs(songsToBeShuffled, numOfSongs);
        attempts++;
        if (attempts >= max_attempts) {
            return false; // return false as the the function has been running for too long
        }
    }
    return true; // Successfully rearranged
}



// this method gets the artists name and songs per artists from the console ,it also records the number of artists and the songs per artists

void getartistsong(char artists[][80],char unsorted_artists[][80], char songsArtist1[][80],char songsArtist2[][80], char songsArtist3[][80],char songsArtist4[][80],int *numOfArtists,int numSongsPerArtist[])
 {
 int a=0,i=0,j=0,m=1;// variable declaration and initsialisation

  for(i=0;i<4;i++)
  {
  	puts("Insert an artist/group name or press enter to stop inputting: ");// prompts the user to enter artist name
  	fgets(artists[i], 80, stdin);
  	strcpy(unsorted_artists[i],artists[i]);

  	if(artists[i][0]=='\n')
  	{ break; } // the newline character terminates the input to the artists array

  	artists[i][strlen(artists[i])-1]='\0';
  	if(m==1)
  	{
  		for(j=0;j<3;j++)
  		{
  			printf("Insert song %d for %s or press enter to stop inputting\n",(j+1),artists[i]);//takes song inputs for each artists
  			fgets(songsArtist1[j], 80, stdin);
  			if(songsArtist1[j][0]== '\n')
  			  			  	{ break; }

  			songsArtist1[j][strlen(songsArtist1[j])-1]='\0';
  			numSongsPerArtist[a]++ ; // records the no of songs per artists in an array


  		}

  		a++;// a keeps tract of the index of that contains the songs per artists
  	}
  	else if(m==2)
  	{
  		for(j=0;j<3;j++)
  		{
  			printf("Insert song %d for %s or press enter to stop inputting\n",(j+1),artists[i]);
  			fgets(songsArtist2[j], 80, stdin);
  			if(songsArtist2[j][0]=='\n')
  			  			  			  	{ break; }
  			songsArtist2[j][strlen(songsArtist2[j])-1]='\0';
  			numSongsPerArtist[a]++ ;
  		}
  		a++;
  	}
  	else if(m==3)
  	{
  		for(j=0;j<3;j++)
  		{
  		    printf("Insert song %d for %s or press enter to stop inputting\n",(j+1),artists[i]);
  			fgets(songsArtist3[j], 80, stdin);
  			if(songsArtist3[j][0]=='\n')
  			{ break; }
  			songsArtist3[j][strlen(songsArtist3[j])-1]='\0';

  			numSongsPerArtist[a]++ ;
  		}
  		a++;
  	}
  	else if(m==4)
  	{
  		for(j=0;j<3;j++)
  		{
  			printf("Insert song %d for %s or press enter to stop inputting\n",(j+1),artists[i]);
  			fgets(songsArtist4[j], 80, stdin);
  			if(songsArtist4[j][0]=='\n')
  				{ break; }
  			songsArtist4[j][strlen(songsArtist4[j])-1]='\0';
  			numSongsPerArtist[a]++ ;
  		}

  	}
  	m++;
  	(*numOfArtists)++; // the variable numOfArtists keeps track of which artists the loop is performing the function for

  	}
}

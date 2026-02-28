#include<stdio.h>
#include"translate.h"
#include<string.h>
#include<strings.h>

/*********************************************************************************************************
This is to certify that this project is my own work, 
based on my personal efforts in studying and applying the concepts learned. 
I have constructed the functions and their respective algorithms and corresponding code by myself. 
The program was run, tested, and debugged by my own efforts. 
I further certify that I have not copied in part or whole or otherwise plagiarized the work of other students 
and/or persons.
<Lim, Israel, S.>, DLSU ID# 12414085
*********************************************************************************************************/

/*
	This program allows users to add up to 150 entries of translation pairs with each entry containing
	a maximum of 10 translation pairs. the program also enables users to translate a given sentence using words
	that were imported and added by the user and also allows the results of the translations to be stored in a 
	text file.
*/


int
main()
{
	int entryCount = 0;
	int exit = 0;
	int stop = 0;
	int feature;
	int tempCount = 0;
	struct entry list[150] = {0	};
	char menu;

	char language[21];
	char translation[21];
//	int english = 0;
	int i = 0;
	struct entry empty = {0};
	struct entry tempList[150] = {0	};


		
		while(exit == 0)
		{
			menuOption(&menu);
			clearBuffer();
				if(menu == '1')
				{
				
					while(stop == 0)
					{
					
						displayDataMenu(&feature);
						clearBuffer();
						if(feature == 1)
						{	
							if(entryCount < 150)
							inputEntry(list, &entryCount);
							else
							printf("Entry Limit Reached\n");
							feature = 0;
							
						}
						
						
						else if(feature == 2)
						{
							mainAddTranslation(list,&entryCount,language,translation);
							feature = 0;
						}
						
						else if(feature == 3)
						{
							displayAll(list,entryCount);
							mainDeleteEntry(list, &entryCount);
							feature = 0;
						}
						else if(feature == 4)
						{
							displayAll(list,entryCount);
							mainDeleteTranslation(list, &entryCount);
							feature = 0;
						}
						
						else if(feature == 5)
						{
							displayAll(list,entryCount);
							feature = 0;
						}
						else if(feature == 6)
						{
							searchWord(list, entryCount);
							feature = 0;
						}
						else if(feature == 7)
						{
							searchTranslation(list, entryCount);
							feature = 0;
						}
						else if(feature == 8)
						{
							xPort(list,entryCount);
							feature = 0;
						}
						else if(feature == 9)
						{
							if(list[0].pairCount > 0)
							{
								import(tempList,&tempCount);
								importAdd(list,tempList,&entryCount,tempCount);
							}
							else
							{
								import(list,&entryCount);
							}
						
							feature = 0;
						} 
						else if(feature == 10)
						{
							stop = 1;
							for(i = 0; i < 149; i++)
							{
								list[i] = empty;
								entryCount = 0;
								list[i].pairCount = 0;
							}
						}
					}
			
			}
			
			if(menu == '2')
			{
					import(list,&entryCount);
				while(stop == 0)
				{
				
				
					do
					{
						printf("1.Translate Text Input\n");
						printf("2.Translate Text File\n");
						printf("3.Exit\n");
						feature = getInt();
						clearBuffer();
						if( feature < 1 || feature > 3 )
						{
							printf("Type a valid number\n");
						}
					}while(feature < 1 || feature > 3);
				
					if(feature == 1)
					{
				
						translateMain(list,entryCount, feature);
						feature = 0;
				
					}
					else if(feature == 2)
					{
						
						translateMain(list,entryCount,feature);
						feature = 0;
					}
					else if(feature == 3)
					{
						stop = 1;
						for(i = 0; i < 149; i++)
						{
							list[i] = empty;
							entryCount = 0;
							list[i].pairCount = 0;
						}
					}
				}
				
			
			}
			
			if(menu == '3')
			{
				exit = 1;
			}
			stop = 0;
		}
		

	

	//displayAll(list, entryCount);

	return 0;

}
/*
	gets sentence to be translated
	@param sentence - sentence to be translated
*/
void
getSentence(text sentence)
{
	printf("Enter Text: ");
	scanf("%[^\n]", sentence);
	
}
/*
	gets sentences from the text file
	@param sentece - array where sentences are to be stored
	@param fileName - name of the file which contains the sentences
	@param senCount - number of sentences
*/
void
getSentenceTextFile(text sentence[], file fileName, int* senCount)
{
//	int i = 0;


	int letter = 0;
	char cpy = 'a';
	FILE* ptr1 = fopen(fileName, "r");
	
	if(ptr1 != NULL)
	{
		while(cpy != EOF && *senCount < MaxSentences)
		{
			if((cpy = fgetc(ptr1)) != '!' && cpy != '.' && cpy != '?' && cpy != EOF) 
			{
					if(! (letter == 0 && cpy == ' ')) // for next sentence skips the space after temninating characters
					{
						sentence[*senCount][letter] = cpy; // continues copying until temninating characters
						letter++;
				
					}
				
	
			}
			else
			{		
				sentence[*senCount][letter] = '\0';	
				(*senCount)++;
				letter = 0; //resets letter for next sentence
			}
		}
	
	
	fclose(ptr1);
	}
	else
	printf("Fail to Open\n");
	
/*
	for(i = 0; i < *senCount; i++)
	{
		printf("sentence %d\n %s\n", i,sentence[i]);
	}
	printf("\n\n\n\n"); */
}

/*
	gets sentence to translate then translates the sentence
	@param list - list of all entries
	@param entryCOunt - number of available entries
	@param feature - value used to decide to translate text file or text input
*/
void
translateMain(struct entry list[], int entryCount, int feature)
{
	text sentence;
	text sentenceArr[MaxSentences];
	int i = 0;
	int senCount = 0;
	char language[21];
	char translated[21];
	char stop = 'Y';
	file fileSource;
	file fileStore;

	
		printf("Language of The Source Text : ");
		scanf("%s", language);
		printf("Language To Be Translated To : ");
		scanf("%s", translated);
		clearBuffer();
	while((stop == 'Y' || stop == 'y') && feature == 1)
	{
	
		getSentence(sentence);
		translateSentence(list,entryCount,sentence,language,translated);
		clearBuffer();
		printf("\n");
		printf("Translate Another Text? \nType Here: ");
		scanf("%c", &stop);
		clearBuffer();
	}
	
	if( feature == 2)
	{
	
		printf("File Name To Be Translated : ");
		scanf("%s", fileSource);
		clearBuffer();

	
		printf("File Name To Store Transalted Text : ");
		scanf("%s", fileStore);
		clearBuffer();
	
		getSentenceTextFile(sentenceArr,fileSource,&senCount);
	
		for(i = 0 ; i < senCount; i++)
		{
			translateSentence(list,entryCount,sentenceArr[i],language,translated);
			printf("\n");
		}
		
			exportTranslation(sentenceArr,fileStore,senCount);
	}


}

/*
	tokenizes sentence then translates word for word 
	@param list - list of all entries
	@param entryCount - count of all entries
	@param sentence - sentence to be translated
	@param sourceLanguage - language of sentence to be translated
	@param translated - langauge which sentence is to be translated to
*/
void
translateSentence(struct entry list[], int entryCount, text sentence, string20 sourceLanguage, string20 translated)
{

	string20 words[70];
	int wordCount = 0;
	int i = 0;
	int entryNo = 0;
	int nPair = 0;
	int found = 0;
	int letter = 0;
	int check = 0;
	
	

	while(sentence[i] != '\0' )
	{
		if(sentence[i] != ' ') // skips spaces 
		{
		words[wordCount][letter] = sentence[i];
		letter++;
		}
		else
		{
			words[wordCount][letter] = '\0';
			letter = 0;
			wordCount++;
		}
		i++;
	}
	

	
		if (sentence[i] == '\0') 
		{
		    words[wordCount][letter] = '\0';  // Properly terminate last word
		    wordCount++; 
		} 
		
		for(i = 0; i < wordCount; i++)
		{
			tokenize(words[i]);

		}
		

	for(i = 0 ; i < wordCount; i++)
	{
		found = 0;
		for(entryNo = 0; entryNo < entryCount; entryNo++) //checks each entry No
		{
			for(nPair = 0; nPair < list[entryNo].pairCount && found == 0; nPair++)// checks each translation pair per entry
			{
				if(checkTranslation(list,entryNo,nPair,words[i]))   // checks if word to translate is in entry
				{
					if(checkLanguage(list,entryNo,nPair,sourceLanguage))// checks if the word found is in the source language
					{
						for(check = 0; check < list[entryNo].pairCount && found == 0; check++) 
						{
							if(checkLanguage(list,entryNo,check,translated))// checks if language to be translated to also exist in the entry
							{
								found = 1;
								strcpy(words[i], list[entryNo].translation[check]);
							}
						}
					}
				}
			}
				
		}
	}
	
	for(i = 0 ; i < wordCount; i++)
	{
		printf("%s ", words[i]);
	}
	
	
}

/*
	tokenizes a single word looking for the first .,!,? and comma it finds
	@param word - word to be tokenized
*/
void 
tokenize(string20 word)
{
	int i = 0;
	int len = 0;
	int stop = 0;
	len = strlen(word);
	
	for(i = 0; i < len ;i++)
	if((word[i] == ',' || word[i] == '.' || word[i] == '!' || word[i] == '?') && stop == 0)
	{
		word[i] = '\0';
		stop = 1;
	}
}
/*
	sorts entries that contain english alphabetically
	list - array containg all entries
	noEnglish - no of arrays that contain the language english
*/
void 
sortEnglish(struct entry list[], int noEnglish)
{
	int start = 0;
	int i = 0;
	int smallest = 0;
	int index1 = 0;
	int index2 = 0;
	
	for(start = 0; start < noEnglish; start++)
	{
		smallest = start;
		for(i = start + 1; i < noEnglish; i++)
		{
			index1 = checkEnglish(list,smallest); // takes index which english appears
			index2 = checkEnglish(list,i);
		
			
			if(strcasecmp(list[smallest].translation[index1], list[i].translation[index2]) > 0)  // checks if smallest index is still the smallest 
			smallest = i;
		}
		swapEntry(list,start, smallest);
	}
}

/* 
 	counts how many entries that contain english words are in the list
*/

int
countEnglish(struct entry list[], int entryCount)
{
	int i = 0;
	int count = 0;
	for(i = 0 ; i < entryCount; i ++)
	{
		if(checkEnglish(list, i) >= 0)
		count++;
	}
	
	return count;
}
/* makes user choose which menu to choose
	@param menu- users menu choice  
*/
void
menuOption(char* menu)
{

	printf("Select Mode\n");
	printf("1.Manage Data\n2.Translate Menu\n3.Exit\n");
	
	scanf("%c", menu );
	
	while(*menu != '1' && *menu != '2' && *menu != '3')
	{
		printf("Type 1 , 2, or 3 only\n");
		scanf("%c", menu);
	
	}
	


}

void
clearBuffer()
{
	  int c;
    while ((c = getchar()) != '\n' );
}
/*
	makes user choose which feature to execute
	@param feature- users feature choice
*/
void
displayDataMenu(int* feature)
{

	printf("Select Feature\n");
	printf("1.Add Entry\n");
	printf("2.Add Translations\n");
	printf("3.Delete Entry\n");
	printf("4.Delete Translation\n");
	printf("5.Display All Entries\n");
	printf("6.Search Word\n");
	printf("7.Search Translation\n");
	printf("8.Export\n");
	printf("9.Import\n");
	printf("10.Exit\n");
	
	scanf("%d", feature);
	
	while(*feature > 10 || *feature < 1)
	{
		printf("Not A Valid Number");
		while(getchar() != '\n');
		scanf("%d", feature);
	}
}

/*
	takes a translation pair as input from the user and checks 
	if follwing pair already exists or not
	@param list - list of all entries and translation pair count pr entry
	@param - entryCount - count of all entries 
*/
void 
inputEntry(struct entry list[], int *entryCount)
{
//	int j = 0;
//	int i = 0;
	int foundList[10];
	char language[21];
	char translation[21]; 
	
	printf("Type Language:\n");
	scanf("%s", language);
	printf("Type Translation\n");
	scanf("%s", translation);
	
	
	checkEntry(list, entryCount, language, translation, foundList); // checks if entry exists or not

	
		
		addEntry(list, entryCount,language, translation ); // asks wether to add input as a new entry or not 

	
}

/*
	asks user if inputted translation pair is a new entry or not
	@param list - list of all entries and translation pair count pr entry
	@param - entryCount - count of all entries 
	@param language - language user has typed 
	@param translation - translation user has typed
*/
void 
addEntry(struct entry list[], int *entryCount, char language[], char translation[] )
{
	char newEnt = 'Y';
	char newPair = 'a';
	printf("Is This a New Entry? Y for Yes N for No\n");
	
	do
	{
			scanf(" %c", &newEnt);
			if(newEnt != 'Y' && newEnt != 'N')
			{
				printf("Type Y or N Only\n");
			}
	}while(newEnt != 'Y' && newEnt != 'N');


	if(newEnt == 'Y')
	{
	
		strcpy(list[*entryCount].language[0],language); // puts translation pair into an entry
		strcpy(list[*entryCount].translation[0], translation);
		list[*entryCount].pairCount++;



		
		while( ! (newPair == 'S' || newPair == 's') && list[*entryCount].pairCount < 10)
		{
			printf("Add another Language Translation Pair? Press S to Stop\n");
			scanf(" %c", &newPair);
			if(! (newPair == 'S' || newPair == 's') && list[*entryCount].pairCount < 10)
			{
				getLanguageTranslation( language, translation);
				addLanguageTranslation(language , translation, list, *entryCount);
			
			}
		
		}
		if(list[*entryCount].pairCount >= 10)
		{
			printf("\nMax Translation Pairs\n\n");
		}
			(*entryCount)++; // accesses the value then increment 
	}



}

/*
	gets language translation pair
	@param language - array to store user input for language
	@param translation - array used to store user input for translation
*/
void
getLanguageTranslation(char language[], char translation[])
{
		
		printf("Type Language\n");
		scanf("%20s", language);
		printf("Type Translation\n");
		scanf("%20s", translation);
}

/*
	gets language translation pair
	@param language - array to store user input for language
	@param translation - array used to store user input for translation
	@param list - list of all entries and translation pair count per entry
	@param entry - entry no to add language translation pair
*/
void
addLanguageTranslation(char language[], char translation[], struct entry list[], int entry)
{
	
		strcpy(list[entry].language[list[entry].pairCount ],language);  // inserts language on next available index 
		strcpy(list[entry].translation[list[entry].pairCount ], translation);
		
		list[entry].pairCount++; // update count 
		

		
	
		
}

// prints '-' 60 times
void
border()
{
	int i =0;
	for(i = 0; i < 60; i++)
	{
		printf("-");
	}
	printf("\n");
}

/*
	checks if user has inputted an exisitng entry or not 
	and displays entry if an entry already exists
	@param list- list of all translation pairs
	@param entryCount - number of existing entries
	@param language - language that user has typed
	@param translation - translation uyser has typed
	@param foundList - list of indexes that match user input 
	@return 0 if an entry is not found and 1 if an entry is found
	*/
	
int
checkEntry(struct entry list[], int *entryCount, char language[], char translation[], int foundList[])
{
	int nPair = 0;
	int entryNo = 0;
	int found = 0;
		
	while(entryNo < *entryCount  )
	{
	

		while(nPair < list[entryNo].pairCount)
		{
		//	if(strcasecmp(list[entryNo].translation[nPair],translation) == 0) // check if user input matches an exisitng entry language
			if(checkLanguage(list,entryNo,nPair,language))
			{
				if(checkTranslation(list,entryNo,nPair,translation))
				{
					border();
					foundList[found] = entryNo;
					found++;
					printf("Entry %d\n", found);
					showEntry(list, entryNo);
				
				
					
				}
				
			}
			nPair++;
		}
		entryNo++;
		nPair = 0;
	}
	return  found;
}

/*
	checks if translation searched by usser already exists
	@param list - list of all entries
	@param entryNo - entry number to be checked
	@param nPair - ltPair to be checked in entry
	@param language- translation searched by user
	@return 1 if word is found 0 if not
*/

int
checkLanguage(struct entry list[], int entryNo, int nPair ,char language[])
{
	
	if(strcasecmp(list[entryNo].language[nPair],language) == 0)
	{
		
			return 1;
		
	}

	else 
	return 0;
}

/*
	checks if translation searched by usser already exists
	@param list - list of all entries
	@param entryNo - entry number to be checked
	@param nPair - ltPair to be checked in entry
	@param translation - translation searched by user
	@return 1 if word is found 0 if not
*/

int
checkTranslation(struct entry list[], int entryNo, int nPair ,char translation[])
{

	if(strcasecmp(list[entryNo].translation[nPair],translation) == 0)
	{
		
			return 1;
		
	}

	else
	return 0;
}
/*
	adds Translation to entry no translation pair specified
	@param list - list of all entries
	@param entryCount- count of all entires
	@param language - language to be added
	@param translation - translation to be added	
*/
void
mainAddTranslation(struct entry list[], int *entryCount, char language[], char translation[])
{
	char stop = 'a';
	int nEntry = 0;
	int found = 0;
	int foundList[10] = {0};
	getLanguageTranslation(language, translation);
	found = checkEntry(list,entryCount,language,translation, foundList);
	
	if(found == 0)
	{
		printf("Entry Not Found\nUse Add Entry First\n");
	}
	if(found == 1 )
	{
		if(list[foundList[nEntry]].pairCount < 10)
		{
		getLanguageTranslation(language, translation);
		addLanguageTranslation(language, translation, list, foundList[nEntry ] );
		}
		else
		printf("\nMax Number of Translation Pairs\n\n");
	
	}
	if(found > 1)
	{
		while(nEntry <= 0 || nEntry > found)
		{
			printf("Which Entry To Add To?\n");
			nEntry = getInt();
		}
		
		while(stop != 'N' && stop != 'n' && list[foundList[nEntry - 1]].pairCount < 10)
		{
		
			getLanguageTranslation(language, translation);
			
			addLanguageTranslation(language, translation, list, foundList[nEntry - 1]);
			
			printf("Add More Translations? Y For Yes N for No");
			scanf(" %c", &stop);
		}
		
		if(list[foundList[nEntry - 1]].pairCount >= 10)
			printf("\nMax Number of Translation Pairs\n\n");
			
			

	
	}
}
/*
	this function deletes a language translation pair 
	@param list- list of all entries
	@param delPair - language translation pair to be deleted 
*/
void
mainDeleteTranslation(struct entry list[], int *entryCount)
{
	int entryNo = 0; 
	int delPair = 0;
	printf("Enter Entry Number to be deleted\n");
	entryNo = getInt();
	
	if(! (entryNo > *entryCount  || entryNo <= 0)) // check if user inputs a valid entry no
	{
		entryNo -= 1;
		
		printf("Enter Translation Pair number to be deleted\n");
		delPair = getInt(); // gets translation pair to be deleted
		if( ! (delPair > list[entryNo].pairCount || delPair <= 0 ))
		{
			delPair -= 1;
			strcpy(list[entryNo].language[delPair], "");
			strcpy(list[entryNo].translation[delPair], "");
			list[entryNo].pairCount -= 1; // decrements total lt Pairs
			swapLTPair(list,entryNo, delPair , list[entryNo].pairCount);
			
		}
		else
		printf("\nNot A valid Translation Number\n\n");
	if(list[entryNo].pairCount == 0)
	{
		deleteEntry(list,entryCount,entryNo);
	}
		sortLanguage(list,entryNo);	
	
	}
	else
	{
		printf("Invalid Entry\n");
	}
	
	
	
}

/*
	gets input form user on which entry is to be deleted
	@param list - list of all entries
	@param entryCount - total number of entires
*/
void
mainDeleteEntry(struct entry list[], int* entryCount)
{
	int entryNo = 0 ;
	printf("Type Entry To Be Deleted\n");
	entryNo = getInt();
	
	entryNo--;
	deleteEntry(list, entryCount, entryNo);
}
/*
	deletes entry specified by user
	@param list- list of all entire
	@param entryCount - total no of entries
	@param entryNo - entry number to be deleted
*/
void
deleteEntry(struct entry list[],  int* entryCount, int entryNo)
{
	int i = 0;

	if(entryNo < *entryCount && entryNo >= 0)
	{
		for(i =0; i < list[entryNo].pairCount; i++)
		{
			strcpy(list[entryNo].language[i], "");
			strcpy(list[entryNo].translation[i], "");
			
		}
		list[entryNo].pairCount = 0;
		(*entryCount)--;
		swapEntry(list, entryNo, *entryCount);
	}
	
	else
	{
		printf("Not A Valid Entry Number\n");
	}
	

}

// gets number from user
int
getInt()
{
	int nInt;
	printf("Type Here: ");
	while (scanf("%d", &nInt) != 1)
	{
		while(getchar() != '\n');
	}
	
	return nInt;
}



/*
	searches and displays all entries that contain the word typed by user
	@param list - list of all entries
	@param *entryCount- total no of existing entries
	@param translation- tranlsaiton to be checked 

*/
void
searchWord(struct entry list[], int entryCount )
{
	int found = 0;
	int entryNo = 0;
	int nPair = 0;
	int foundList[10] = {0};   // not proper amount of element
	char translation[21];
		printf("Search Here : ");
	scanf("%s", translation);
	

	

	for(entryNo = 0; entryNo < entryCount; entryNo++)
	{
		for(nPair = 0; nPair < list[entryNo].pairCount; nPair++)
		if(checkTranslation(list,entryNo,nPair,translation))
		{
		
			foundList[found] = entryNo;
			found++;
			
		}
	}
	display(list , &entryCount, found, foundList);
	
	if(found == 0)
	{
		printf("\nWord Not Found\n\n");
	}
}

void
searchTranslation(struct entry list[], int entryCount)
{
	int found = 0;
	int entryNo = 0;
	int nPair = 0;
	int foundList[10] = {0};   // not proper amount of element
	char translation[21] = "a";
	char language[21] = "a";
	

	printf("Search Language Here : ");
	scanf("%s", language);
	printf("Search Translation Here : ");
	scanf("%s", translation);
	
	for(entryNo = 0; entryNo < entryCount; entryNo++)
	{
		for(nPair = 0; nPair < list[entryNo].pairCount; nPair++)
		if(checkTranslation(list,entryNo,nPair,translation))
		{
	
			if(checkLanguage(list,entryNo,nPair,language))
			{
				foundList[found] = entryNo;
				found++;
			}
		
			
		}
	}
	display(list , &entryCount, found, foundList);
	
	if(found == 0)
	{
			printf("\nWord Not Found\n\n");
	}
}
/*
	displays all entries matching users search 1 by 1 
	@param list - list of all entries
	@param entryCount - no of entries
	@param found- number of entries found
	@param foundList - list of indexes of entries that were valid 
*/
void
display(struct entry list[], int *entryCount, int found, int foundList[])
{
	int j = 0;
	char option = 'a';

//	char translation[21] = "a";

	


	while(j < found && option != 'X' && j >= 0)
	{
		sortLanguage(list,foundList[j]);
		printf("Entry %d\n", foundList[j]);
		showEntry(list, foundList[j]);
		j++;
		
		if(j != found)
		option = displayOption();
		else
		{
			border();
			printf("\t\tAll Available Entries Displayed\n");
			border();
		}
		
		if(option == 'P')
		{
			j -= 2;  // goes back to previous entry 
		}
	}
}

/*
 	displays 1 entry
 	@param list - list of all entries
 	@param entryNo - entry number to be displayed
*/
void
showEntry(struct entry list[], int entryNo)
{
	int nPair = 0;
	int len = 0;
		border();
		printSpace(10);
		printf("Language");
		printSpace(8);
		printf("|%-8s","");
		printf("Translation\n");

	while( nPair < list[entryNo].pairCount )
	{
		border();
		len = strlen(list[entryNo].language[nPair]);
	
		printSpace(10);
		printf("%s", list[entryNo].language[nPair]); 
		printSpace(len);  //prints space for design
		printf("|%-10s","");
		
		printf("%s\n", list[entryNo].translation[nPair]);
		border();	
		nPair++;
		
	
	}
}


// sorts Language alphabetically using selection sort

/*
	sorts each entry alphabetically based on language
	@param list - list of all entries
	@param entryNo- entry number to sort
*/
void
sortLanguage(struct entry list[],  int entryNo)
{
	int start = 0;
	int i = 0;
//	char temp[21];// temp is the smallest language alphabetically 
	int smallest;	 
		
	for(start = 0; start < list[entryNo].pairCount   ; start++)
	{
		smallest = start; 
		for(i = start ; i < list[entryNo].pairCount  ; i++)
		{
	
			if(strcasecmp( list[entryNo].language[i]   , list[entryNo].language[smallest]) < 0 )
			{

	
				smallest = i;
				
			}	
			
		}		
		
		swapLTPair(list, entryNo,start, smallest);	
	
	}

}
/*
	sorts all the entries in list based on the language english
*/
void
sortEntry(struct entry list[], int entryCount)
{
	int sorted = 0;
	int entryNo = 0;
	int start = 0;
	int found = 0;
	int noEnglish = 0;
	while(start < entryCount  && sorted == 0)
	{
		sorted = 1; 
		for(entryNo = start; entryNo < entryCount  && found == 0; entryNo++)
		{
			if(checkEnglish(list,entryNo) >= 0)
			{
				swapEntry(list,start, entryNo);
				sorted = 0; // if called then function is not yet sorted
				found = 1; // stops checking 
	
			}

		}
					found = 0;
		start++;
	}
	
	noEnglish = countEnglish(list,entryCount);

	sortEnglish(list,noEnglish);

	
	
	
}
/*
	@param entryNo - index of entry to swap
	@param start - index of entry to swap
*/
void
swapEntry(struct entry list[], int start, int entryNo)
{
	struct entry temp;
	temp = list[start];

	list[start] = list[entryNo];
	list[entryNo] = temp;	 
	

}

/*
	checks if an entry has a language of english
	@param list - list of all entries
	@param entryNo - entry number to be checked
*/
int
checkEnglish(struct entry list[], int entryNo)
{
	int i = 0;
	int found = -1;
	for(i = 0; i < list[entryNo].pairCount; i++)
	if( !(strcasecmp(list[entryNo].language[i] ,"english")))
	{
		found = i;
	}
	
	return found;
}


/*
	swaps the order of given language translation pair 
	@param list - list of all entries
	@param low - index to be replaced with the smallest word alphabetically 
	@param high - last index  
*/
void 
swapLTPair(struct entry list[], int entryNo,  int low, int high  )
{
	char temp[21];
	
	
	strcpy(temp, list[entryNo].language[low]);
	
	strcpy(list[entryNo].language[low], list[entryNo].language[high] );
	
	strcpy(list[entryNo].language[high], temp); // swaps index low with index high
	
	
	strcpy(temp, list[entryNo].translation[low]);
	
	strcpy(list[entryNo].translation[low], list[entryNo].translation[high] );
	
	strcpy(list[entryNo].translation[high], temp);

}

/*
	prints 20 spaces minus len given
	int len - length of word 
*/
void
printSpace(int len)
{

	
	int i = 0;
	for(i = 0; i < 20 - len  ; i++ )
	{
		printf(" ");
	}
}

/*
	displayas all existing entries
	@param list - list of all language translation pairs
	@param entryCount - no of existing entries 
*/
void displayAll(struct entry list[], int entryCount)
{

	sortEntry(list,entryCount); // sorts entries before displaying   not sorted 
	int j = 0;
	char option = 'a';


	while(j < entryCount && option != 'X' && j >= 0 )
	{
		sortLanguage(list,j);
		printf("\nentry %d \n", j + 1);
		showEntry(list, j);
		j++;
		
		if(j != (entryCount))
		option = displayOption();
		else
		{
			border();
			printf("\t\tAll Available Entries Displayed\n");
			border();
		}
		
		if(option == 'P')
		{
			j -= 2;  // goes back to previous entry 
		}
	}
	

	
}

/*
	displays the option menu and asks user to input X, N, or P
	@return option - letter chosen by user
*/
char
displayOption()
{
	char option = 'a';
	printf("\nPress X To Stop\nPress N for Next\nPress P For Previous\nType Here : ");
	
	while(option != 'X' && option !='N' && option != 'P')
	{
		scanf(" %c", &option);
		clearBuffer();
		if(option != 'X' && option !='N' && option != 'P')
		{
			printf("Type X, N, or P Only\n");
		}
	}

	return option;
}

/*
	function to be called if user calls import feature after adding entries
	@param list - list of all entires
	@param tempList - temporary list to store all entries from the text file
	@param tempCount - count of all the entries in tempList
*/
void
importAdd(struct entry list[],struct entry tempList[], int *entryCount, int tempCount)
{
	int i = 0;
	char confirm = 'N';
	
	for(i = 0; i < tempCount && *entryCount < MaxEntry; i++)
	{
		showEntry(tempList,i);
		printf("\nAdd Entry?\nType Y for Yes and N for No \n");
		scanf("%c", &confirm);
		clearBuffer();
		if(confirm == 'Y' || confirm == 'y')
		{
			list[*entryCount] = tempList[i];
			(*entryCount)++;
		}
	}
	
	if(*entryCount > 149)
	{
		printf("\n\nMax Entries\n\n");
	}
}
/*
	transfers data form txt file and adds to existing entries
	@param list - list of all existing entries 
	@param entryCount - no of exisitng entries 
*/
void 
import(struct entry list[], int *entryCount)
{
	char cpy = 'a';
	int col = 0;
	int row = 0;
	file fileName;
	printf("Type file name to import : ");
	scanf("%30s", fileName);
	FILE* ptr1 = fopen(fileName, "r");
	


	// prints each translation pair by character 
	
	if(ptr1 != NULL)
	{
		while(cpy != EOF )//
		{
	
		col = 0; 
		while((cpy = fgetc(ptr1)) != ':' && cpy != EOF && list[*entryCount].pairCount < 10 && *entryCount < MaxEntry)
		{
			if(cpy != '\n')
			{
				list[*entryCount].language[row][col] = cpy;
			//	printf("%c",list[*entryCount].language[row][col]); debug
				col++;
				
				
			}
			else 
			{
				list[*entryCount].language[row][col] = '\0';
			}
		
			
		}
	//	printf("\n");
		
		col = 0; // reset for next word
		
	
		while((cpy = fgetc(ptr1)) != '\n' && cpy != EOF && list[*entryCount].pairCount < 10 && *entryCount < MaxEntry)
		{
/* check */		if(cpy != ' ' &&  cpy != '\n') //skips spaces in text file    
			{
				list[*entryCount].translation[row][col] = cpy;
			//	printf("%c", list[*entryCount].translation[row][col]); debug
				col++;
				
			}
			
			if(cpy == '\n')
			{
				list[*entryCount].language[row][col] = '\0'; // adds the null byte 
			}
			
		}
		
			//	printf("\n");
	
		if (list[*entryCount].language[row][0] != '\0' && list[*entryCount].translation[row][0] != '\0' && *entryCount < MaxEntry) 
		{
		    row++;
		    list[*entryCount].pairCount++;  // Increment only if valid
		}
//		/	if((cpy = fgetc(ptr1))!= EOF) 
		if((cpy = fgetc(ptr1)) && cpy != EOF && *entryCount < MaxEntry) 
		{
			if(cpy == '\n')
			{
				
				row = 0; // resets row to 0 for the next entry
				(*entryCount)++;
			}
			else
			{
				ungetc(cpy,ptr1); // if fgetc gets a non \n character returns it to the input stream
			}
		}
		
		/*
		else
		{
			(*entryCount)++;
		}
		not needed?
		*/
		
	
		}
	fclose(ptr1);

	}
	else
	printf("Failed to Open file\n");
	
	clearBuffer();
}
/*
	Exports entries in list to a text file user has chosen
	@param list - list of all entires
	@param entryCount- count of all entries
*/
void
xPort(struct entry list[], int entryCount)
{
	int sLen = 0;
//	char cpy = 'a';
	int entryNo = 0;
	int row = 0;
	file fileName;
	
	printf("Type File To Export To : ");
	scanf("%30s", fileName);
	clearBuffer();
	
	FILE* ptr1 = fopen(fileName, "w");
	
	if(ptr1 != NULL)
	{
		for(entryNo = 0; entryNo < entryCount; entryNo++)
		{
	
			for(row = 0; row < list[entryNo].pairCount; row++ )
			{
				sLen = strlen(list[entryNo].language[row]);			// gets length of language
				fwrite(list[entryNo].language[row], sLen, 1, ptr1 ); // ipnuts language in txt
				fputc(':', ptr1); // adds the semicolon and space
				fputc(' ', ptr1);
				sLen = strlen(list[entryNo].translation[row]); // length of the translation
				fwrite(list[entryNo].translation[row], sLen, 1, ptr1 ); // ipnuts translation in txt
				fputc('\n', ptr1);
			}
		
			fputc('\n', ptr1);
		
		}
			fclose(ptr1);
	}
	else
	printf("Failed To Open File");

	
}

void
exportTranslation(text sentence[], file fileStore, int senCount)
{
	int i = 0;
	FILE* ptr1 = fopen(fileStore, "w");

	if(ptr1 != NULL)
	{
		for(i = 0; i < senCount; i++)
		{
			fwrite(sentence[i], strlen(sentence[i]), 1, ptr1);
			fputc('\n', ptr1);
		}
		fclose(ptr1);
	}

	else
	{
		printf("File to Store Text unsuccessful ");
	}
}




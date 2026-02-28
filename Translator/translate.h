#include<string.h>
#define MaxEntry 150
#define MaxSentences 50
typedef char text[151];
typedef char file[31];
typedef char string20[21];
struct entry
{
	int pairCount;
	char language[10][21];
	char translation[10][21];
};

void
addLanguageTranslation(char language[], char translation[], struct entry list[], int entry);
void 
inputEntry(struct entry list[], int *entryNo);

void 
addEntry(struct entry list[], int *entryNo,char language[], char translation[]);

int
checkEntry(struct entry list[], int *entryCount, char language[], char translation[], int foundList[]);

int
checkEnglish(struct entry list[], int entryNo);

int
checkTranslation(struct entry list[], int entryNo, int nPair ,char translation[]);

int
checkLanguage(struct entry list[], int entryNo, int nPair ,char language[]);

void
clearBuffer();

void
display(struct entry list[], int *entryCount, int found, int foundList[]);

void 
displayAll(struct entry list[], int entryCount);

void
displayDataMenu(int* feature);

char
displayOption();

void
deleteEntry(struct entry list[],  int* entryCount, int entryNo);

void
exportTranslation(text sentence[], file fileStore, int senCount);

int
getInt();

void
getLanguageTranslation(char language[], char translation[]);

void
getSentenceTextFile(text sentence[],  file fileName, int* senCount);

void 
import(struct entry list[], int *entryCount);

void
importAdd(struct entry list[],struct entry tempList[], int *entryCount, int tempCount);

void
mainAddTranslation(struct entry list[], int *entryCount, char language[], char translation[]);

void
mainDeleteEntry(struct entry list[], int* entryCount);

void
mainDeleteTranslation(struct entry list[], int *entryCount);

void
menuOption(char* menu);

void
printSpace(int len);

void
searchWord(struct entry list[], int entryCount );

void
searchTranslation(struct entry list[], int entryCount);

void
showEntry(struct entry list[], int entryNo);

void
sortEntry(struct entry list[], int entryCount);

void
sortLanguage(struct entry list[],  int entryNo);

void 
swapLTPair(struct entry list[], int entryNo,  int low, int high  );

void
swapEntry(struct entry list[], int start, int entryNo);

void 
tokenize(string20 word);

void
translateMain(struct entry list[], int entryCount, int feature);

void
translateSentence(struct entry list[], int entryCount, text sentence,string20 language, string20 translation);

void 
xPort(struct entry list[], int entryCount);

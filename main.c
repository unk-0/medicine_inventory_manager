#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_FILE_NAME_LEN 30
#define MAX_MEDICINE_NAME_LENGTH 20
#define MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES 10
#define MAX_MEDICINE_LIST 1000
#define MAX_PACKAGE_SIZE 9999
#define MULTIPLE_MATCHES_FOUND -1
#define FILE_CONTAINS_TOO_MANY_MEDS -1

enum MENU
{
    REGISTER = 1,
    PRINT_ALL,
    SEARCH,
    ADD_SIZES,
    EDIT_MEDICINE_INVENTORY,
    UNREGISTER,
    WARNINGS,
    SORT,
    UNREGISTER_PACKAGE,
    EXIT
};

struct package
{
    int size;
    int amount;
};

struct medicine
{
    char name[MAX_MEDICINE_NAME_LENGTH + 1];
    struct package packages[MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES];
    int amountOfPackageTypes;
};

// FILE MANAGEMENT
bool fileExists(char fileName[]);
void saveMedicineList(FILE *fp, struct medicine medicineList[], int *medicineAmountP);
void medicineListFileToArray(FILE *fp, struct medicine medicineList[], int *medicineAmountP);
void fetchMedicineList(struct medicine medicineList[], int *medicineAmountP, char fileName[]);
void saveMedicineListToFile(struct medicine medicineList[], int medicineAmount, char fileName[]);

// IVENTORY MANAGEMENT
void manageMedicineList(struct medicine medicineList[], int *medicineAmountP); // Master functions
void menu(struct medicine medicineList[], int *medicineAmountP, int *selectP);

void menuAddPackageSizes(struct medicine medicineList[], int medicineAmount);
int menuSearch(struct medicine medicineList[], int medicineAmount);
// If a single medecine was matched it returns the index of that medicine. Otherwise -1 (define MULTIPLE_MATCHES_FOUND)
void registerNewMedicine(struct medicine medicineList[], int *medicineAmountP);
void unregisterMedicine(struct medicine medicineList[], int *medicineAmountP);
void printMedicineList(struct medicine medicineList[], int medicineAmount);
void warnings(struct medicine medicineList[], int medicineAmount);

int search(struct medicine medicineList[], int medicineAmount, int matchesIndexes[], char searchString[], char mode[]);
void editMedicineInventory(struct medicine medicineList[], int medicineAmount);
void addPackageSizes(struct medicine *medicine, char queryString[]);

// EXTRA ASSIGNMENT
void sortMedicineList(struct medicine medicineList[], int medicineAmount);
void swapMed(struct medicine medicineList[], int i, int j);
char toLowerLetter(char letter);
void unregisterPackage(struct medicine medicineList[], int medicineAmount);

// OTHER
int amountOfDigits(int nr);
void justify(int spaces);
bool matchString(char str[], char subStr[], char mode[]);

int main()
{
    struct medicine medicineList[MAX_MEDICINE_LIST] = {0};
    int medicineAmount = 0;
    char fileName[MAX_FILE_NAME_LEN + 1];

    printf("Valkommen till lakemedelslagret\n\n");
    printf("Ange fil: ");
    scanf("%s", fileName);

    fetchMedicineList(medicineList, &medicineAmount, fileName);
    if (medicineAmount == FILE_CONTAINS_TOO_MANY_MEDS)
    {
        return 0;
    }
    manageMedicineList(medicineList, &medicineAmount);
    printf("Programmet avslutar och skriver till filen: %s\n", fileName);
    saveMedicineListToFile(medicineList, medicineAmount, fileName);

    return 0;
}

bool fileExists(char fileName[])
{
    FILE *fp = fopen(fileName, "r");

    bool fileExists;
    if (fp == NULL)
    {
        fileExists = false;
    }
    else
    {
        fileExists = true;
        fclose(fp);
    }
    return fileExists;
}

void fetchMedicineList(struct medicine medicineList[], int *medicineAmountP, char fileName[])
{
    if (!fileExists(fileName))
    {
        printf("Fil saknas skapar en ny.\n");
        FILE *fp = fopen(fileName, "w");
        fclose(fp);
        return;
    }
    FILE *fp = fopen(fileName, "r");
    medicineListFileToArray(fp, medicineList, medicineAmountP);
    if ((*medicineAmountP) == FILE_CONTAINS_TOO_MANY_MEDS)
    {
        return;
    }
    fclose(fp);
    printf("%d lakemedel lasta fran fil.\n\n", *medicineAmountP);
}

void medicineListFileToArray(FILE *fp, struct medicine medicineList[], int *medicineAmountP)
{

    /*
    We assume the medicine list file is formatted like:

    NAME;      SIZE1; AMOUNT1; SIZE2; AMOUNT2;... SIZE10; AMOUNT10;
    Ibuprofin; 1000;  5;       200;   40;         0;      0;
    #

    The spaces aren't in the text file and each medicine is followed by a line break. If we only for example only have three different package sizes for one medicine we save the first three package sizes and the rest as package size 0 amount 0. To mark the end of the file we use #.

    A line from an actual file might look like this:

    Ibuprofin;1000;5;200;40;0;0;0;0;0;0;0;0;0;0;0;0;0;0;0;0;
    #
    */

    char readChar = '_';
    int readint = -1;
    for (int i = 0;; i++)
    {
        fscanf(fp, "%c", &readChar);
        if (readChar == '#')
        {
            break;
        }
        if ((*medicineAmountP) == MAX_MEDICINE_LIST)
        {
            printf("Filen har for manga mediciner i sig.\n");
            (*medicineAmountP) = FILE_CONTAINS_TOO_MANY_MEDS;
            break;
        }
        for (int j = 0; readChar != ';'; j++)
        {
            medicineList[i].name[j] = readChar;
            fscanf(fp, "%c", &readChar);
            if (readChar == ';')
            {
                medicineList[i].name[j + 1] = '\0';
            }
        }
        for (int j = 0; j < MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES; j++)
        {
            fscanf(fp, "%d", &readint);
            if (readint)
            {
                medicineList[i].amountOfPackageTypes++;
            }
            medicineList[i].packages[j].size = readint;
            fscanf(fp, "%*c"); // ;
            fscanf(fp, "%d", &readint);
            medicineList[i].packages[j].amount = readint;
            fscanf(fp, "%*c"); // ;
        }
        fscanf(fp, "%*c"); // \n
        (*medicineAmountP)++;

    }
}

void printMedicineList(struct medicine medicineList[], int medicineAmount)
{
    int spaces = 0;
    printf("\nLakemedel              Storlekar                                                    Saldo\n");
    printf("_____________________________________________________________________________________________________\n");
    for (int i = 0; i < medicineAmount; i++)
    {
        printf("%s", medicineList[i].name);
        spaces = MAX_MEDICINE_NAME_LENGTH + 3;
        spaces -= strlen(medicineList[i].name);
        justify(spaces);
        spaces = MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES * (amountOfDigits(MAX_PACKAGE_SIZE) + 2) - 2 + 3; // We assume no package size exceeds 9999, each package written is followed by a comma and a space except for the last one and we add 3 spaces at the end for padding.
        spaces -= (medicineList[i].amountOfPackageTypes - 1) * 2;                                          // Subtract trailing comma space
        for (int j = 0; j < medicineList[i].amountOfPackageTypes; j++)
        {
            spaces -= amountOfDigits(medicineList[i].packages[j].size);
            if (j + 1 == medicineList[i].amountOfPackageTypes)
            {
                printf("%d", medicineList[i].packages[j].size);
                continue;
            }
            printf("%d, ", medicineList[i].packages[j].size);
        }
        justify(spaces);
        // No more need for justify as we don't need to add spaces at the end of the line

        for (int j = 0; j < medicineList[i].amountOfPackageTypes; j++)
        {
            if (j + 1 == medicineList[i].amountOfPackageTypes)
            {
                printf("%d", medicineList[i].packages[j].amount);
                continue;
            }
            printf("%d, ", medicineList[i].packages[j].amount);
        }
        printf("\n");
    }
    printf("\n");
}

int amountOfDigits(int nr)
{
    if (nr == 0)
    {
        return 1;
    }
    int digits = 0;
    while (nr)
    {
        digits++;
        nr /= 10;
    }
    return digits;
}

void justify(int spaces)
{
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }
}

void manageMedicineList(struct medicine medicineList[], int *medicineAmountP)
{
    int select = 0;
    while (select != EXIT)
    {
        menu(medicineList, medicineAmountP, &select);
    }
}

void menu(struct medicine medicineList[], int *medicineAmountP, int *select)
{
    printf("(1) Registrera nytt lakemedel\n"
           "(2) Skriva ut alla lakemedel\n"
           "(3) Soka efter lakemedel\n"
           "(4) Lagg till storlekar\n"
           "(5) Andra lagersaldot för ett lakemedel\n"
           "(6) Avregistrera lakemedel\n"
           "(7) Varningar\n"
           "(8) Sortera\n"
           "(9) Ta bort storlek\n"
           "(10) Avsluta\n\n");
    printf("Ange val: ");
    scanf("%d", select);
    switch (*select)
    {
    case REGISTER:
        registerNewMedicine(medicineList, medicineAmountP);
        break;
    case PRINT_ALL:
        printf("Antal lakemedel i systemet: %d\n", *medicineAmountP);
        printMedicineList(medicineList, *medicineAmountP);
        break;
    case SEARCH:
        printf("Sok lakemedel\n");
        menuSearch(medicineList, *medicineAmountP);
        break;
    case EXIT:
        break;
    case ADD_SIZES:
        printf("Lagg till storlekar\n");
        menuAddPackageSizes(medicineList, *medicineAmountP);
        break;
    case EDIT_MEDICINE_INVENTORY:
        printf("Andra lagersaldo\n");
        editMedicineInventory(medicineList, *medicineAmountP);
        break;
    case UNREGISTER:
        printf("Avregistrera\n");
        unregisterMedicine(medicineList, medicineAmountP);
        break;
    case WARNINGS:
        printf("Varningar\n");
        warnings(medicineList, *medicineAmountP);
        break;
    case SORT:
        printf("Registret sorterat\n");
        sortMedicineList(medicineList, *medicineAmountP);
        break;
    case UNREGISTER_PACKAGE:
        printf("Ta bort storlek\n");
        unregisterPackage(medicineList, *medicineAmountP);
        break;
    default:
        break;
    }
}

void registerNewMedicine(struct medicine medicineList[], int *medicineAmountP)
{
    if (*medicineAmountP >= MAX_MEDICINE_LIST)
    {
        printf("Du har natt maximala mangden registrerade lakemedel.\n");
        return;
    }
    char medicineName[MAX_MEDICINE_NAME_LENGTH + 1];
    struct medicine *newMedP = &medicineList[*medicineAmountP]; // ptr to the new med being added

    printf("Registrera lakemedel\n");
    printf("Ange namn: ");
    scanf("%s", medicineName);
    int garbage[MAX_MEDICINE_LIST] = {0}; // Don't need to save the matches here

    while (search(medicineList, *medicineAmountP, garbage, medicineName, "strict"))
    {
        printf("Lakemedlet finns redan\n");
        printf("Ange namn: ");
        scanf("%s", medicineName);
    }
    strcpy((*newMedP).name, medicineName);

    addPackageSizes(newMedP, "Ange storlek (0 för att avsluta): ");
    (*medicineAmountP)++;
}

int search(struct medicine medicineList[], int medicineAmount, int matchesIndexes[], char searchString[], char mode[])
{
    int amountOfMatches = 0;

    for (int i = 0; i < medicineAmount; i++)
    {
        if (matchString(medicineList[i].name, searchString, mode))
        {
            matchesIndexes[amountOfMatches] = i;
            amountOfMatches++;
        }
    }
    return amountOfMatches;
}

bool matchString(char str[], char subStr[], char mode[])
{
    if ((!(strcmp(mode, "strict"))))
    {
        return (!(strcmp(str, subStr)));
    }

    return (strstr(str, subStr) != NULL ? true : false);
}

int menuSearch(struct medicine medicineList[], int medicineAmount)
{
    int matchesIndexes[MAX_MEDICINE_LIST] = {0};
    int matches = 0;
    char searchString[MAX_MEDICINE_NAME_LENGTH + 1];

    printf("Ange sokstrang: ");
    scanf("%s", searchString);
    matches = search(medicineList, medicineAmount, matchesIndexes, searchString, "loose");

    struct medicine matchingMedicine[MAX_MEDICINE_LIST];

    for (int i = 0; i < matches; i++)
    {
        matchingMedicine[i] = medicineList[matchesIndexes[i]];
    }

    printMedicineList(matchingMedicine, matches);

    // If exactly one match return the index value of the match inside of the medicine list
    if (matches == 1)
    {
        return matchesIndexes[0];
    }
    return MULTIPLE_MATCHES_FOUND;
}

void menuAddPackageSizes(struct medicine medicineList[], int medicineAmount)
{

    int matchIndex = menuSearch(medicineList, medicineAmount);
    while (matchIndex == MULTIPLE_MATCHES_FOUND)
    {
        printf("Du fick inte endast ett alternativ. Vanligen gor en ny sokning.\n");
        matchIndex = menuSearch(medicineList, medicineAmount);
    }
    addPackageSizes(&medicineList[matchIndex], "Ange ny storlek:");
}

void addPackageSizes(struct medicine *medicineP, char queryString[])
{
    if ((*medicineP).amountOfPackageTypes == MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES)
    {
        printf("Saknas plats for ytterligare storlek\n");
    }
    int readInt = 0;
    while ((*medicineP).amountOfPackageTypes < MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES)
    {
        printf("%s", queryString);
        scanf("%d", &readInt);
        if (readInt == 0)
        {
            return;
        }
        struct package *newPkgP = &(*medicineP).packages[(*medicineP).amountOfPackageTypes]; // ptr to new pkg
        (*newPkgP).size = readInt;
        (*newPkgP).amount = 0;
        ((*medicineP).amountOfPackageTypes)++;
        if ((*medicineP).amountOfPackageTypes == MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES)
        {
            printf("Max antal storlekar uppnatt.\n");
        }
    }
}

void editMedicineInventory(struct medicine medicineList[], int medicineAmount)
{
    int readInt = 0;
    int matchIndex = MULTIPLE_MATCHES_FOUND;
    matchIndex = menuSearch(medicineList, medicineAmount);
    while (matchIndex == MULTIPLE_MATCHES_FOUND)
    {
        printf("Du fick inte endast ett alternativ. Vanligen gor en ny sokning.\n");
        matchIndex = menuSearch(medicineList, medicineAmount);
    }

    for (int i = 0; i < medicineList[matchIndex].amountOfPackageTypes; i++)
    {
        printf("Ange andring (+/-) for storlek %d:", medicineList[matchIndex].packages[i].size);
        scanf("%d", &readInt);
        if (medicineList[matchIndex].packages[i].amount + readInt < 0)
        {
            printf("VARNING finns endast %d satter saldo till 0.\n", medicineList[matchIndex].packages[i].amount);
            medicineList[matchIndex].packages[i].amount = 0;
            continue;
        }
        medicineList[matchIndex].packages[i].amount += readInt;
    }
}

void unregisterMedicine(struct medicine medicineList[], int *medicineAmountP)
{
    char readChar = '_';
    int matchIndex = MULTIPLE_MATCHES_FOUND;
    matchIndex = menuSearch(medicineList, *medicineAmountP);
    while (matchIndex == MULTIPLE_MATCHES_FOUND)
    {
        printf("Du fick inte endast ett alternativ. Vanligen gor en ny sokning.\n");
        matchIndex = menuSearch(medicineList, *medicineAmountP);
    }

    printf("Vill du avregistrera %s (j/n)?", medicineList[matchIndex].name);
    scanf(" %c", &readChar);

    if (readChar != 'j')
    {
        return;
    }

    printf("%s avregistreras.\n\n", medicineList[matchIndex].name);
    for (int i = matchIndex; i < (*medicineAmountP - 1); i++)
    {
        medicineList[i] = medicineList[i + 1];
    }
    medicineList[(*medicineAmountP) - 1] = (struct medicine){0};
    (*medicineAmountP)--;
}

void unregisterPackage(struct medicine medicineList[], int medicineAmount)
{
    int matchIndex = MULTIPLE_MATCHES_FOUND;
    matchIndex = menuSearch(medicineList, medicineAmount);
    while (matchIndex == MULTIPLE_MATCHES_FOUND)
    {
        printf("Du fick inte endast ett alternativ. Vanligen gor en ny sokning.\n");
        matchIndex = menuSearch(medicineList, medicineAmount);
    }

    bool matchPackage = false;
    int readInt = 0;
    int removePackageIndex = 0;
    while (!matchPackage)
    {
        printf("Ange storlek som du vill ta bort: ");
        scanf("%d", &readInt);

        for (int i = 0; i < medicineList[matchIndex].amountOfPackageTypes; i++)
        {
            if (medicineList[matchIndex].packages[i].size == readInt)
            {
                matchPackage = true;
                removePackageIndex = i;
            }
        }
        if (!matchPackage)
        {
            printf("Den storleken finns ej.\n");
        }
    }

    printf("Storleken %d tas bort for %s.\n", readInt, medicineList[matchIndex].name);
    for (int i = removePackageIndex; i < medicineList[matchIndex].amountOfPackageTypes - 1; i++)
    {
        medicineList[matchIndex].packages[i] = medicineList[matchIndex].packages[i + 1];
    }
    medicineList[matchIndex].packages[medicineList[matchIndex].amountOfPackageTypes - 1].size = 0;
    medicineList[matchIndex].packages[medicineList[matchIndex].amountOfPackageTypes - 1].amount = 0;
    (medicineList[matchIndex].amountOfPackageTypes)--;
}

void warnings(struct medicine medicineList[], int medicineAmount)
{
    printf("Under vilket saldo vill du ha varningar: ");
    int readInt = 0;
    scanf("%d", &readInt);
    printf("Foljande forpackningar har ett saldo under %d:\n", readInt);
    struct medicine warnings[MAX_MEDICINE_LIST];
    int amountOfUnderStockedMedicine = 0;
    for (int i = 0; i < medicineAmount; i++)
    {
        struct medicine *newMedP = &warnings[amountOfUnderStockedMedicine];
        bool underStockedMed = false;
        strcpy((*newMedP).name, medicineList[i].name);
        (*newMedP).amountOfPackageTypes = 0;

        for (int j = 0; j < medicineList[i].amountOfPackageTypes; j++)
        {
            if (medicineList[i].packages[j].amount < readInt)
            {
                if (!underStockedMed)
                {
                    underStockedMed = true;
                }
                struct package *newPkgP = &(*newMedP).packages[(*newMedP).amountOfPackageTypes];
                (*newPkgP).size = medicineList[i].packages[j].size;
                (*newPkgP).amount = medicineList[i].packages[j].amount;
                (*newMedP).amountOfPackageTypes++;
            }
        }

        if (underStockedMed)
        {
            amountOfUnderStockedMedicine++;
        }
    }
    printMedicineList(warnings, amountOfUnderStockedMedicine);
}

void saveMedicineListToFile(struct medicine medicineList[], int medicineAmount, char fileName[])
{
    FILE *fp = fopen(fileName, "w");
    for (int i = 0; i < medicineAmount; i++)
    {
        fprintf(fp, "%s;", medicineList[i].name);
        for (int j = 0; j < MAX_AMOUNT_OF_DIFFERENT_PACKAGING_SIZES; j++)
        {
            fprintf(fp, "%d;%d;", medicineList[i].packages[j].size, medicineList[i].packages[j].amount);
        }
        fprintf(fp, "\n");
    }
    fprintf(fp, "#");
    fclose(fp);
}

void sortMedicineList(struct medicine medicineList[], int medicineAmount)
{
    for (int i = 0; i < medicineAmount - 1; i++)
    {
        for (int j = 0; j < medicineAmount - i - 1; j++)
        {
            int shift = 0;
            while (toLowerLetter(medicineList[j].name[shift]) == toLowerLetter(medicineList[j + 1].name[shift]))
            {
                shift++;
                if (medicineList[j].name[shift+1] == '\0')
                {
                    break;
                } 
            }
            if (toLowerLetter(medicineList[j].name[shift]) > toLowerLetter(medicineList[j + 1].name[shift]))
            {
                swapMed(medicineList, j, j + 1);
            }
        }
    }
}

char toLowerLetter(char letter)
{
    int capitalLetterOffset = 'a' - 'A';
    if (letter < 'a')
    {
        return (letter + capitalLetterOffset);
    }
    return letter;
}

void swapMed(struct medicine medicineList[], int i, int j)
{
    struct medicine temp = medicineList[i];
    medicineList[i] = medicineList[j];
    medicineList[j] = temp;
}

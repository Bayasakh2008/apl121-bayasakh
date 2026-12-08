#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 100
#define DATA_FILE "data/weather.txt"


typedef struct {
    char date[16];      
    float temp;         
    float wind;         
    char note[100];    
} WeatherDay;

void clearInputBuffer(void);
void loadFromFile(WeatherDay days[], int *n);
void saveToFile(const WeatherDay days[], int n);
void addDay(WeatherDay days[], int *n);
void findColdestDay(const WeatherDay days[], int n);
void searchByDate(const WeatherDay days[], int n, const char targetDate[]);
void sortByColdest(WeatherDay days[], int n);
float sumTempsRecursive(const WeatherDay days[], int n, int index);
void printAllDays(const WeatherDay days[], int n);

int main(void) {
    WeatherDay days[MAX_DAYS];
    int n = 0;
    int choice = -1;

  
    loadFromFile(days, &n);

    
    while (choice != 0) {
        printf("1. Nemeh (shine udur)\n");
        printf("2. Hamgiin huiten udur oloh\n");
        printf("3. Dundaj temperature oloh\n");
        printf("4. Ognoogoor haih\n");
        printf("5. Hamgiin huiten udruudeer erembeleh\n");
        printf("6. Buh bichlegiig harah\n");
        printf("0. Hadgalaad garah\n");
        printf("Songolt: ");

       
        if (scanf("%d", &choice) != 1) {
            printf("Buruu songolt!\n");
            clearInputBuffer();
            choice = -1;
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addDay(days, &n);
                break;
            case 2:
                findColdestDay(days, n);
                break;
            case 3:
                if (n == 0) {
                    printf("Ugugdul alga\n");
                } else {
                    float total = sumTempsRecursive(days, n, 0);
                    printf("Dundaj temperature: %.2f C\n", total / (float)n);
                }
                break;
            case 4: {
                char qDate[16];
                printf("Haih ognoo (YYYY-MM-DD): ");
                if (fgets(qDate, sizeof(qDate), stdin) != NULL) {
                    qDate[strcspn(qDate, "\n")] = '\0';
                    searchByDate(days, n, qDate);
                }
                break;
            }
            case 5:
                sortByColdest(days, n);
                printAllDays(days, n);
                break;
            case 6:
                printAllDays(days, n);
                break;
            case 0:
                saveToFile(days, n);
                printf("Ugugdul '%s' file-d hadgalagdlaa. Garah...\n", DATA_FILE);
                break;
            default:
                printf("Buruu songolt!\n");
                break;
        }
    }

    return 0;
}


void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}


void loadFromFile(WeatherDay days[], int *n) {
    FILE *fp = fopen(DATA_FILE, "r");
    *n = 0;

    if (fp == NULL) {
        return;
    }

    while (*n < MAX_DAYS &&
           fscanf(fp, "%15s %f %f %99[^\n]",
                  days[*n].date,
                  &days[*n].temp,
                  &days[*n].wind,
                  days[*n].note) == 4) {
        (*n)++;
    }

    fclose(fp);
}


void saveToFile(const WeatherDay days[], int n) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("File-iig hadgalahad neej chadsangui (%s).\n", DATA_FILE);
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s %.2f %.2f %s\n",
                days[i].date,
                days[i].temp,
                days[i].wind,
                days[i].note);
    }

    fclose(fp);
}


void addDay(WeatherDay days[], int *n) {
    if (*n >= MAX_DAYS) {
        printf("Ugugdliin san duursen\n");
        return;
    }

    WeatherDay item;
    char bufDate[16];
    char bufNote[100];

    printf("Ognoo (YYYY-MM-DD): ");
    if (fgets(bufDate, sizeof(bufDate), stdin) == NULL) return;
    bufDate[strcspn(bufDate, "\n")] = '\0'; 

    if (strlen(bufDate) == 0) {            
        printf("Ognoo hooson baij bolohgui.\n");
        return;
    }
    strcpy(item.date, bufDate);             

    printf("Temperature (C): ");
    if (scanf("%f", &item.temp) != 1) {
        printf("Buruu orolt! Too baih ystoi.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Salhinii hurd (m/s): ");
    if (scanf("%f", &item.wind) != 1 || item.wind < 0) {
        printf("Buruu orolt! Eyreg too baih ystoi.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    printf("Temdeglel: ");
    if (fgets(bufNote, sizeof(bufNote), stdin) == NULL) return;
    bufNote[strcspn(bufNote, "\n")] = '\0';
    if (strlen(bufNote) == 0) {
        strcpy(item.note, "Temdeglelgui");
    } else {
        strcpy(item.note, bufNote);
    }

    days[*n] = item;
    (*n)++;
    printf("Nemegdlee (%d-r udur).\n", *n);
}


void findColdestDay(const WeatherDay days[], int n) {
    if (n == 0) {
        printf("Ugugdul alga\n");
        return;
    }

    int minIdx = 0;
    for (int i = 1; i < n; i++) {
        if (days[i].temp < days[minIdx].temp) {
            minIdx = i;
        }
    }

    printf("Hamgiin huiten: %d-r udur (%s), %.2f C | Salhi: %.2f m/s | %s\n",
           minIdx + 1, days[minIdx].date, days[minIdx].temp,
           days[minIdx].wind, days[minIdx].note);
}


void searchByDate(const WeatherDay days[], int n, const char targetDate[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(days[i].date, targetDate) == 0) { /* string.h: strcmp */
            printf("Oldloo -> %d-r udur | Ognoo: %s | Temperature: %.2f C | Salhi: %.2f m/s | %s\n",
                   i + 1, days[i].date, days[i].temp, days[i].wind, days[i].note);
            found = 1;
        }
    }
    if (!found) {
        printf("'%s' ognootoi bichleg oldsongui.\n", targetDate);
    }
}


void sortByColdest(WeatherDay days[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (days[j].temp > days[j + 1].temp) {
                WeatherDay temp = days[j];
                days[j] = days[j + 1];
                days[j + 1] = temp;
            }
        }
    }
}


float sumTempsRecursive(const WeatherDay days[], int n, int index) {
    if (index >= n) {
        return 0.0f;
    }
    return days[index].temp + sumTempsRecursive(days, n, index + 1);
}


void printAllDays(const WeatherDay days[], int n) {
    if (n == 0) {
        printf("Ugugdul alga\n");
        return;
    }
    printf("\n%-4s %-12s %-10s %-10s %-25s\n", "#", "Ognoo", "Temperature (C)", "Salhi", "Temdeglel");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-12s %-10.2f %-10.2f %-25s\n",
               i + 1, days[i].date, days[i].temp, days[i].wind, days[i].note);
    }
}

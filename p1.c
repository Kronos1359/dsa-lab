#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESCRIPTION_LENGTH 100
#define MAX_DAY_NAME_LENGTH 20

struct Day {
    char *dayName;                 // dynamically allocated
    int date;
    char *activityDescription;     // dynamically allocated
};

struct Day *weekCalendar;          // dynamically created array

/* Function to create the calendar */
void create() {
    weekCalendar = (struct Day *)malloc(7 * sizeof(struct Day));

    for (int i = 0; i < 7; i++) {
        weekCalendar[i].dayName = (char *)malloc(MAX_DAY_NAME_LENGTH * sizeof(char));
        weekCalendar[i].activityDescription = (char *)malloc(MAX_DESCRIPTION_LENGTH * sizeof(char));
    }
}

/* Function to read data */
void read() {
    for (int i = 0; i < 7; i++) {
        printf("\nEnter details for day %d\n", i + 1);

        printf("Enter day name: ");
        scanf("%s", weekCalendar[i].dayName);

        printf("Enter date: ");
        scanf("%d", &weekCalendar[i].date);

        printf("Enter activity description: ");
        scanf(" %[^\n]", weekCalendar[i].activityDescription);
    }
}

/* Function to display calendar */
void display() {
    printf("\n--- Weekly Calendar ---\n");
    for (int i = 0; i < 7; i++) {
        printf("Day %d: %s | Date: %d | Activity: %s\n",
               i + 1,
               weekCalendar[i].dayName,
               weekCalendar[i].date,
               weekCalendar[i].activityDescription);
    }
}

int main() {
    printf("Enter weekly calendar details:\n");

    create();
    read();
    display();

    /* Free allocated memory */
    for (int i = 0; i < 7; i++) {
        free(weekCalendar[i].dayName);
        free(weekCalendar[i].activityDescription);
    }
    free(weekCalendar);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

struct Session {
    int start;
    int end;
};

void addSession() {
    FILE *fp = fopen("data.txt", "a");

    struct Session s;
    printf("Enter start time (in minutes): ");
    scanf("%d", &s.start);

    printf("Enter end time (in minutes): ");
    scanf("%d", &s.end);

    if (s.end <= s.start) {
        printf("Invalid session!\n");
        return;
    }

    fprintf(fp, "%d %d\n", s.start, s.end);
    fclose(fp);

    printf("Session saved successfully!\n");
}

void analyzeData() {
    FILE *fp = fopen("data.txt", "r");

    if (fp == NULL) {
        printf("No data found!\n");
        return;
    }

    int start, end;
    int totalTime = 0, count = 0;
    int prevEnd = -1, breaks = 0;

    while (fscanf(fp, "%d %d", &start, &end) != EOF) {
        int duration = end - start;
        totalTime += duration;
        count++;

        if (prevEnd != -1 && start > prevEnd) {
            breaks += (start - prevEnd);
        }
        prevEnd = end;
    }

    fclose(fp);

    if (count == 0) {
        printf("No sessions recorded!\n");
        return;
    }

    float avg = (float)totalTime / count;

    printf("\n--- Analysis Report ---\n");
    printf("Total Sessions: %d\n", count);
    printf("Total Focus Time: %d minutes\n", totalTime);
    printf("Average Session: %.2f minutes\n", avg);
    printf("Total Break Time: %d minutes\n", breaks);

    if (avg < 20)
        printf("Insight: Low attention span. Try reducing distractions.\n");
    else if (avg < 40)
        printf("Insight: Moderate focus. Can improve with practice.\n");
    else
        printf("Insight: Excellent attention span!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Attention Span Analyzer ---\n");
        printf("1. Add Session\n");
        printf("2. Analyze Data\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addSession();
                break;
            case 2:
                analyzeData();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

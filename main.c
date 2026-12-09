#include <stdio.h>
#include <locale.h>

#define MAX_EVENTS 100
#define TIME_LIMIT 30
#define COUNT_LIMIT 50
#define FILL_PERCENT 70
#define ARCHIVE_FILE "archive.txt"

typedef struct {
    int h;
    int m;
    int node;
    int files;
    int errors;
} Event;

int scanEvent(Event *event, int *obtainedEvents);

int toMin(const Event *e);

int main(void) {
    setlocale(LC_CTYPE, "RUS");

    int obtainedEvents = 0;
    int removedEvents = 0;
    int recordedEvents = 0;

    Event buffer[MAX_EVENTS];
    int count = 0;

    FILE *f = fopen(ARCHIVE_FILE, "w");
    if (f == NULL) {
        printf("Не удалось открыть файл %s\n", ARCHIVE_FILE);
        return 1;
    }
    return 0;
}

int scanEvent(Event *event, int *obtainedEvents) {
    char line[256];

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (sscanf(line, "%d:%d %d %d %d", &event->h, &event->m, &event->node, &event->files, &event->errors) != 5) {
        return 1;
    }
    (*obtainedEvents)++;
    return 0;
}

int toMin(const Event *e) {
    return e->h * 60 + e->m;
}
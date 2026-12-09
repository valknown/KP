#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

typedef struct {
    int h;
    int m;
    int node;
    int files;
    int errors;
} Event;

int scanEvent(Event *event, int *obtainedEvents, Event *buffer);

int main(void) {
    setlocale(LC_CTYPE, "RUS");
    int obtainedEvents = 0;
    int removedEvents = 0;
    int recordedEvents = 0;
    Event buffer[50];
    return 0;
}

int scanEvent(Event *event, int *obtainedEvents, Event *buffer) {
    if (scanf("%d:%d %d %d %d", &event->h, &event->m, &event->node, &event->files, &event->errors) != 5) {
        return -1;
    }
    (*obtainedEvents)++;
    sprintf(buffer[*obtainedEvents - 1].h, "%02d", event->h);
    sprintf(buffer[*obtainedEvents - 1].m, "%02d", event->m);
    sprintf(buffer[*obtainedEvents - 1].node, "%02d", event->node);
    sprintf(buffer[*obtainedEvents - 1].files, "%02d", event->files);
    sprintf(buffer[*obtainedEvents - 1].errors, "%02d", event->errors);
    return 0;
}
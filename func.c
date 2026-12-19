#include "func.h"

int scanEvent(Event *event, int *obtainedEvents) {
    char line[256];

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (sscanf(line, "%d:%d %d %d %d", &event->h, &event->m, &event->node, &event->files, &event->errors) != 5 || event->h < 0 || event->h > 23 || event->m < 0 || event->m > 59) {
        return 1;
    }
    (*obtainedEvents)++;
    return 0;
}

int toMin(const Event *event) {
    return event->h * 60 + event->m;
}

int needArchive(const Event *buffer, int count) {
    // с первой записи буфера прошло >= 30 минут
    int dt = toMin(&buffer[count - 1]) - toMin(&buffer[0]);
    if (dt < 0) {
        dt += 24 * 60;
    }
    int usl1 = (dt >= TIME_LIMIT);

    // накоплено >= 50 записей
    int usl2 = (count >= COUNT_LIMIT);

    // заполнение >= 70%
    int usl3 = (count * 100 >= FILL_PERCENT * MAX_EVENTS);

    return (usl1 + usl2 + usl3) >= 2;
}

int filterDuplicates(const Event *buffer, int count, Event *result) {
    int resultCount = 0;

    for (int i = 0; i < count; i++) {
        int duplicate = 0;
        for (int j = 0; j < resultCount; j++) {
            // совпадают node и files
            if (result[j].node == buffer[i].node && result[j].files == buffer[i].files) {
                duplicate = 1;
                break;
            }
        }
        if (!duplicate) {
            result[resultCount++] = buffer[i];
        }
    }
    return resultCount;
}

int writeArchive(const Event *events, int count, FILE *f) {
    for (int i = 0; i < count; i++) {
        fprintf(f, "%02d:%02d %02d %02d %02d\n", events[i].h, events[i].m, events[i].node, events[i].files, events[i].errors);
    }
    return count;
}

int processBuffer(const Event *buffer, int count, FILE *f, int *removedEvents) {
    Event result[MAX_EVENTS];
    int resultCount = filterDuplicates(buffer, count, result);

    *removedEvents += count - resultCount;
    return writeArchive(result, resultCount, f);
}
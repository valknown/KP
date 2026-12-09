#include <stdio.h>
#include <locale.h>

#define MAX_INPUT 10000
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

int toMin(const Event *event);

int needArchive(const Event *buffer, int count);

void archiveBuffer(const Event *buffer, int count, FILE *f, int *removedEvents, int *recordedEvents);

int main(void) {
    setlocale(LC_CTYPE, "RUS");

    int obtainedEvents = 0;
    int removedEvents = 0;
    int recordedEvents = 0;

    Event events[MAX_INPUT];

    FILE *f = fopen(ARCHIVE_FILE, "w");
    if (f == NULL) {
        printf("Не удалось открыть файл %s\n", ARCHIVE_FILE);
        return 1;
    }

    printf("Введите сообщения в формате час:минута node files errors\n");
    printf("конец ввода: Ctrl+Z или Ctrl+D\n\n");

    int status;
    while (obtainedEvents < MAX_INPUT && (status = scanEvent(&events[obtainedEvents], &obtainedEvents)) != -1) {
        if (status == 1) {
            printf("Ошибка ввода; строка пропущена.\n");
        }
    }

    if (obtainedEvents == MAX_INPUT) {
        printf("Достигнут лимит %d событий, остальной ввод не обработан.\n", MAX_INPUT);
    }

    int start = 0;
    for (int i = 0; i < obtainedEvents; i++) {
        int count = i - start + 1;
        if (needArchive(&events[start], count)) {
            archiveBuffer(&events[start], count, f, &removedEvents, &recordedEvents);
            start = i + 1;
        }
    }

    // остаток
    if (start < obtainedEvents) {
        archiveBuffer(&events[start], obtainedEvents - start, f, &removedEvents, &recordedEvents);
    }

    fclose(f);

    printf("\nПолучено сообщений: %d\n", obtainedEvents);
    printf("Отброшено как дубликаты: %d\n", removedEvents);
    printf("Записано в архив: %d\n", recordedEvents);

    return 0;
}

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

void archiveBuffer(const Event *buffer, int count, FILE *f, int *removedEvents, int *recordedEvents) {
    Event result[MAX_EVENTS];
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
        if (duplicate) {
            (*removedEvents)++;
        } else {
            result[resultCount++] = buffer[i];
        }
    }

    for (int i = 0; i < resultCount; i++) {
        fprintf(f, "%02d:%02d %02d %02d %02d\n", result[i].h, result[i].m, result[i].node, result[i].files, result[i].errors);
    }
    *recordedEvents += resultCount;
}
#include "func.h"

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
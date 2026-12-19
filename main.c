#include "func.h"

int main(void) {
    setlocale(LC_CTYPE, "RUS");
    
    int status;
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

    printf("Введите сообщения в формате час:минута node files errors\n");
    printf("конец ввода: Ctrl+Z или Ctrl+D\n\n");

    while ((status = scanEvent(&buffer[count], &obtainedEvents)) != -1) {
        if (status == 1) {
            printf("Ошибка ввода; строка пропущена.\n");
            continue;
        }
        count++;
        if (needArchive(buffer, count) || count == MAX_EVENTS) {
            recordedEvents += processBuffer(buffer, count, f, &removedEvents);
            count = 0;
        }
    }

    recordedEvents += processBuffer(buffer, count, f, &removedEvents);

    fclose(f);

    printf("\nПолучено сообщений: %d\n", obtainedEvents);
    printf("Отброшено как дубликаты: %d\n", removedEvents);
    printf("Записано в архив: %d\n", recordedEvents);

    return 0;
}
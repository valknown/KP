#ifndef FUNC_H
#define FUNC_H

#define _CRT_SECURE_NO_WARNINGS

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

int toMin(const Event *event);

int needArchive(const Event *buffer, int count);

int filterDuplicates(const Event *buffer, int count, Event *result);

int writeArchive(const Event *events, int count, FILE *f);

int processBuffer(const Event *buffer, int count, FILE *f, int *removedEvents);

#endif
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 100
#define MAX_LINE_LEN 256
#define TEMP_FILE_NAME "temp.bin"
#define INPUT_TEXT_FILE "input.txt"

typedef struct {
    char fio[MAX_NAME_LEN];        
    int physics;                    
    int math;                       
    int russian;                   
} Applicant;


void printbinf(const char* fname);
void createbintext(const char* textfname, const char* binfname);
void procfile(const char* fname, int minSum);
int shoulddel(Applicant* app, int minSum);
void delrec(const char* fname, int minSum);
void printtextf(const char* fname);
void results(const char* binfname, int minSum);

int main() {
    const char* binfname = "applicants.bin";
    int minSum;

    printTextFile(INPUT_TEXT_FILE); //содержимое исходного файла

    createbintext(INPUT_TEXT_FILE, binfname);

    printf("\nвведите минимальную сумму баллов по физике и математике: ");
    scanf("%d", &minSum);
    
    results(binfname, minSum);
    
    return 0;
}
// фция вывода текста из файла

void printTextFile(const char* fname) {
    FILE* file = fopen(fname, "r");
    if (file == NULL) {
        printf("файл %s не найден! Создайте его с данными в формате:\n", fname);
        printf("Фамилия И.О.;физика;математика;зачет/незачет\n");
        return;
    }
    
    char line[MAX_LINE_LEN];
    int count = 0;
    
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = 0;
        if (strlen(line) > 0) {
            printf("%s\n", line);
            count++;
        }
    }
    if (count == 0) {
        printf("файл пуст \n");
    }
    fclose(file);
    }

//    конвертация в бинарный файл

void createbintext(const char* textfname, const char* binfname) {
    FILE* textf = fopen(textfname, "r");
    if (textf == NULL) {
        printf("oшибка открытия текстового файла %s!\n", textfname);
        return;
    }

    FILE* binaryf = fopen(binfname, "wb");
    if (binaryf == NULL) {
        printf("oшибка создания бинарного файла!\n");
        fclose(textf);
        return;
    }
    
    char line[MAX_LINE_LEN];
    Applicant app;
    int recordsread = 0;
    int recordswrite = 0;
    int linenumb = 0;

    while (fgets(line, sizeof(line),
    textf) != NULL) {
        linenumb++;
        line[strcspn(line, "\n ")] = 0;

        if (strlen(line) > 1) {
            char russianStr[10];
            int validrec = 1;
            int parsed = sscanf(line, "%[^;];%d;%d;%s", 
                               app.fio, &app.physics, &app.math, russianStr);
            
            if (parsed == 4) {
                recordsread++;
                if (strcmp(russianStr, "зачет") == 0) {
                    app.russian = 1;
                } else (strcmp(russianStr, "незачет") == 0) {
                    app.russian = 0;
                } 
                if (validrecord) {
                    if (app.physics < 0 || app.physics > 10) {
                        printf("cтрока %d: оценка по физике (%d) должна быть от 0 до 10\n", 
                               linenumb, app.physics);
                        validrecord = 0;
                    }
                    
                    if (app.math < 0 || app.math > 10) {
                        printf("cтрока %d: оценка по математике (%d) должна быть от 0 до 10\n", 
                               linenumb, app.math);
                        validrecord = 0;
                    }
                }

                if (validrecord) {
                    fwrite(&app, sizeof(Applicant), 1, binaryf);
                    recordswrite++;
                    printf("Строка %d: %s | физика=%d | математика=%d | русский=%s - записано\n", 
                           linenumb, app.fio, app.physics, app.math, 
                           app.russian ? "зачет" : "незачет");
                } else {
                    printf("Строка %d: запись пропущена из-за ошибок\n", linenumb);
            if (strlen(line) == 0) {
                printf("Строка %d: пустая строка - пропущена\n", linenumb);
            }
        }
    }
    
    fclose(textf);
    fclose(binaryf);

    printf(" всего строк в файле: %d\n", linenumb);
    printf(" прочитано корректных записей: %d\n", recordsread);
    printf(" записано записей в бинарный файл: %d\n", recordswrite);
}

//фнция удалять или нет
int shoulddel(Applicant* app, int minSum) {
    int deleteflag = 0;
    if (app->physics < 4 || app->math < 4 || app->russian == 0) {
        deleteflag = 1;
    }
    if (app->physics + app->math < minSum) {
        deleteflag = 1;
    }
    
    return deleteflag;
}

void deleterec(const char* fname, int minSum) {
    FILE* source = fopen(fname, "rb");
    if (source == NULL) {
        printf("ошибка открытия файла\n");
        return;
    }
    
    FILE* temp = fopen(TEMP_FILE_NAME, "wb");
    if (temp == NULL) {
        }
        
    }
}

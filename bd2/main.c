/* GPA бүртгэлийн программ - Бие даалт №2 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50
#define FILE_NAME "data/courses.txt"

typedef struct {
    char name[31];
    double score;
    int credit;
} Course;

int readLine(char *s, int size);
double readNumber(const char *msg, double min, double max);
int readInt(const char *msg, int min, int max);
void readName(char *name);
double toPoint(double score);
const char *toLetter(double score);
int findCourse(const Course *a, int n, const char *name);
void addCourse(Course *a, int *n);
void listCourses(const Course *a, int n);
void searchCourse(const Course *a, int n);
void sortByScore(Course *a, int n);
void editScore(Course *a, int n);
void deleteCourse(Course *a, int *n);
int sumCredit(const Course *a, int n);
double sumPoint(const Course *a, int n);
void showGpa(const Course *a, int n);
void loadData(Course *a, int *n);
void saveData(const Course *a, int n);

int main(void) {
    Course a[MAX];
    int n = 0, choice;
    loadData(a, &n);
    do {
        printf("\n1.Нэмэх 2.Жагсаалт 3.Хайх 4.Эрэмбэлэх\n");
        printf("5.Оноо засах 6.Устгах 7.GPA 0.Гарах\n");
        choice = readInt("Сонголт: ", 0, 7);
        switch (choice) {
            case 1: addCourse(a, &n); break;
            case 2: listCourses(a, n); break;
            case 3: searchCourse(a, n); break;
            case 4: sortByScore(a, n); listCourses(a, n); break;
            case 5: editScore(a, n); break;
            case 6: deleteCourse(a, &n); break;
            case 7: showGpa(a, n); break;
        }
    } while (choice != 0);
    saveData(a, n);
    return 0;
}

/* Нэг мөр уншина. Оролт дууссан бол программыг зогсооно. */
int readLine(char *s, int size) {
    int c;
    if (fgets(s, size, stdin) == NULL) exit(0);
    if (strchr(s, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF);
        return 0; /* хэт урт мөр */
    }
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

double readNumber(const char *msg, double min, double max) {
    char s[64], extra;
    double x;
    while (1) {
        printf("%s", msg);
        if (readLine(s, sizeof(s)) && sscanf(s, "%lf %c", &x, &extra) == 1
            && x >= min && x <= max)
            return x;
        printf("Буруу! %.0f-%.0f хооронд оруулна уу.\n", min, max);
    }
}

int readInt(const char *msg, int min, int max) {
    double x = readNumber(msg, min, max);
    while (x != (int)x) x = readNumber(msg, min, max);
    return (int)x;
}

void readName(char *name) {
    char s[64];
    while (1) {
        printf("Хичээлийн нэр (зайгүй): ");
        if (readLine(s, sizeof(s)) && strlen(s) > 0 && strlen(s) <= 30
            && strchr(s, ' ') == NULL && strchr(s, '\t') == NULL) {
            strcpy(name, s);
            return;
        }
        printf("Буруу нэр!\n");
    }
}

double toPoint(double score) {
    if (score >= 90) return 4.0;
    if (score >= 85) return 3.5;
    if (score >= 80) return 3.0;
    if (score >= 75) return 2.5;
    if (score >= 70) return 2.0;
    if (score >= 60) return 1.0;
    return 0.0;
}

const char *toLetter(double score) {
    if (score >= 90) return "A";
    if (score >= 85) return "B+";
    if (score >= 80) return "B";
    if (score >= 75) return "C+";
    if (score >= 70) return "C";
    if (score >= 60) return "D";
    return "F";
}

int findCourse(const Course *a, int n, const char *name) {
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].name, name) == 0) return i;
    return -1;
}

void addCourse(Course *a, int *n) {
    Course c;
    if (*n >= MAX) { printf("Жагсаалт дүүрсэн.\n"); return; }
    readName(c.name);
    if (findCourse(a, *n, c.name) >= 0) { printf("Бүртгэлтэй байна.\n"); return; }
    c.score = readNumber("Оноо (0-100): ", 0, 100);
    c.credit = readInt("Кредит (1-6): ", 1, 6);
    a[(*n)++] = c;
    printf("Нэмэгдлээ.\n");
}

void listCourses(const Course *a, int n) {
    if (n == 0) { printf("Бүртгэл хоосон.\n"); return; }
    printf("Нэр | Оноо | Кредит | Үсэг | Point\n");
    for (int i = 0; i < n; i++)
        printf("%s | %.2f | %d | %s | %.1f\n", a[i].name, a[i].score,
               a[i].credit, toLetter(a[i].score), toPoint(a[i].score));
}

void searchCourse(const Course *a, int n) {
    char name[31];
    readName(name);
    int i = findCourse(a, n, name);
    if (i < 0) printf("Олдсонгүй.\n");
    else printf("%s: %.2f (%s), %d кредит\n", a[i].name, a[i].score,
                toLetter(a[i].score), a[i].credit);
}

/* Оноогоор буурахаар (bubble sort) */
void sortByScore(Course *a, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j].score < a[j + 1].score) {
                Course t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

void editScore(Course *a, int n) {
    char name[31];
    readName(name);
    int i = findCourse(a, n, name);
    if (i < 0) { printf("Олдсонгүй.\n"); return; }
    a[i].score = readNumber("Шинэ оноо (0-100): ", 0, 100);
    printf("Шинэчлэгдлээ.\n");
}

void deleteCourse(Course *a, int *n) {
    char name[31];
    readName(name);
    int i = findCourse(a, *n, name);
    if (i < 0) { printf("Олдсонгүй.\n"); return; }
    for (; i < *n - 1; i++) a[i] = a[i + 1];
    (*n)--;
    printf("Устгагдлаа.\n");
}

/* Рекурс: n хичээлийн нийт кредит */
int sumCredit(const Course *a, int n) {
    if (n == 0) return 0;
    return a[n - 1].credit + sumCredit(a, n - 1);
}

/* Рекурс: point * кредитийн нийлбэр */
double sumPoint(const Course *a, int n) {
    if (n == 0) return 0;
    return toPoint(a[n - 1].score) * a[n - 1].credit + sumPoint(a, n - 1);
}

void showGpa(const Course *a, int n) {
    if (n == 0) { printf("Бүртгэл хоосон.\n"); return; }
    int failed = 0;
    for (int i = 0; i < n; i++)
        if (a[i].score < 60) failed++;
    double gpa = sumPoint(a, n) / sumCredit(a, n);
    printf("Нийт кредит: %d\nGPA: %.2f\n", sumCredit(a, n), gpa);
    if (gpa >= 3.5 && failed == 0) printf("Онц суралцагч\n");
    else if (gpa >= 2.0 && failed == 0) printf("Хэвийн суралцагч\n");
    else printf("Анхаарах шаардлагатай (унасан: %d)\n", failed);
}

void loadData(Course *a, int *n) {
    FILE *f = fopen(FILE_NAME, "r");
    Course c;
    if (f == NULL) return;
    while (*n < MAX && fscanf(f, "%30s %lf %d", c.name, &c.score, &c.credit) == 3)
        if (c.score >= 0 && c.score <= 100 && c.credit >= 1 && c.credit <= 6)
            a[(*n)++] = c;
    fclose(f);
}

void saveData(const Course *a, int n) {
    FILE *f = fopen(FILE_NAME, "w");
    if (f == NULL) { printf("Файл хадгалж чадсангүй.\n"); return; }
    for (int i = 0; i < n; i++)
        fprintf(f, "%s %.2f %d\n", a[i].name, a[i].score, a[i].credit);
    fclose(f);
    printf("Хадгаллаа.\n");
}

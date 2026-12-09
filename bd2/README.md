# GPA бүртгэлийн программ

Оюутан хичээлийн дүнгээ бүртгэж, хайж, эрэмбэлж, GPA-гаа тооцно. Өгөгдөл файлд хадгалагдана.

## Ажиллуулах (bd2 хавтсаас)

```
gcc -std=c11 -Wall main.c -o gpa
./gpa
```

## №1-ээс нэмэгдсэн

struct, функцүүд, цэс, нэмэх/хайх/засах/устгах/эрэмбэлэх, файл, рекурс, оролтын шалгалт.

## Шаардлага

| № | Шаардлага | Хаана |
|---|---|---|
| 1 | struct массив | Course, main |
| 2 | 5+ функц, прототип | addCourse, listCourses г.м. |
| 3 | switch + давталт | main |
| 4 | string.h | strcmp, strcpy, strlen |
| 5 | хайлт, эрэмбэ | findCourse, sortByScore |
| 6 | рекурс | sumCredit, sumPoint |
| 7 | заагчаар өөрчлөх | addCourse, deleteCourse, sortByScore |
| 8 | файл | loadData, saveData |
| 9 | буруу оролт | readNumber, readInt, readName |

## Жишээ гаралт

```
Нэр | Оноо | Кредит | Үсэг | Point
Math | 92.00 | 3 | A | 4.0
English | 78.00 | 3 | C+ | 2.5
Programming | 86.00 | 4 | B+ | 3.5

Нийт кредит: 10
GPA: 3.35
Хэвийн суралцагч
```

## Бичлэгийн холбоос

16-р долоо хоногт нэмнэ.

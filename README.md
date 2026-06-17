# UBUDEHE Records Management

A C console application for managing records of people involved in UBUDEHE programs
(road works) in Mayange Sector, Bugesera District. Records are stored in a text
file named `UBUDEHE.txt`.

## Features

- Add a new record
- View all records
- Edit an existing record (by NationalID)
- Delete a record (by NationalID)

## Record Fields

| Field | Example |
|-------|---------|
| NationalID | 1198280046277168 |
| Names | Habimana |
| Gender | M |
| Phone | 0788542342 |
| Cell | Kagenga |
| Village | Kiruhura |
| StartDate | 2022-10-10 |

## Build

```
gcc -Wall -o ubudehe ubudehe.c
```

## Run

```
./ubudehe
```

## Menu

```
=== UBUDEHE Records Management (Mayange Sector, Bugesera) ===

1. Add New Record
2. View All Records
3. Edit Existing Record
4. Delete Record
0. Exit

Enter choice:
```

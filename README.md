# Student Record Management System (SRMS)

A console-based student record management system in C with role-based access control.

## Compilation & Execution

```bash
gcc -std=c99 -o student_system student_system.c
./student_system
```

## Default Credentials

| Role | Username | Password |
|------|----------|----------|
| Admin | admin | admin123 |
| Staff | staff | staff123 |
| Student | Student ID | Set during registration |

## User Permissions

| Feature | Admin | Staff | Student |
|---------|-------|-------|---------|
| Add Student | ✅ | ✅ | ❌ |
| Delete Student | ✅ | ❌ | ❌ |
| Search Student | ✅ | ✅ | ✅ |
| View All | ✅ | ✅ | ❌ |
| View Own Details | N/A | N/A | ✅ |
| Edit Marks | ✅ | ✅ | ❌ |
| Update Attendance | ✅ | ✅ | ❌ |
| Export Data | ✅ | ❌ | ❌ |

## Features

**Admin:** Full control - add, delete, search, view all, export to text file

**Staff:** Read-write access - add, search, view all, edit marks, update attendance

**Student:** Read-only access - view own details, search other students

## Data Structure

```c
typedef struct {
    int id;              // Unique student ID
    char name[100];      // Student name
    char email[100];     // Email
    char phone[20];      // Phone number
    char section[10];    // Section
    int marks[3];        // Marks for 3 subjects
    float attendance;    // Attendance % (0-100)
    float fee;           // Fee amount
    char password[50];   // Login password
} Student;
```

## Files Generated

- `students.dat` - Binary file storing all student records
- `students_export_YYYYMMDD_HHMMSS.txt` - Exported data (Admin only)

## Troubleshooting

**Corrupted data display:**
```bash
rm students.dat
gcc -std=c99 -o student_system student_system.c
./student_system
```

**Compilation error:**
Ensure you're using C99 standard: `gcc -std=c99`

## Quick Start

1. Compile the program
2. Run executable
3. Login as Admin (admin/admin123)
4. Add students with ID, name, email, phone, section, marks, attendance, fee, password
5. Export data using option 5 in Admin menu
6. Students can login with their ID and password

## Requirements

- GCC compiler with C99 support
- Linux/macOS/Windows (MinGW)

---

**Version:** 1.0 | **Language:** C99

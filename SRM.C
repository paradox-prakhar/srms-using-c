/*
 * Student Record Management System with Role-Based Access Control
 * Compile: gcc -std=c99 -o student_system student_system.c
 * Run: ./student_system
 *
 * ACCESS LEVELS:
 * 1. Student: Read-Only (Search, View own details)
 * 2. Staff: Read-Write (Add, Search, View, Edit marks, Update attendance)
 * 3. Admin: Full Control (Add, Delete, Search, View all, Export)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATAFILE "students.dat"
#define MAX_NAME 100
#define MAX_EMAIL 100
#define MAX_PHONE 20
#define MAX_SEC 10
#define SUBJECTS 3

typedef enum {
    STUDENT = 1,
    STAFF = 2,
    ADMIN = 3
} UserRole;

typedef struct {
    int id;
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
    char section[MAX_SEC];
    int marks[SUBJECTS];
    float attendance;
    float fee;
    char password[50];
} Student;

/* Utility Functions */
void clear_stdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void strip_newline(char *s) {
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') 
        s[l-1] = '\0';
}

void print_separator() {
    printf("========================================================\n");
}

void print_line() {
    printf("--------------------------------------------------------\n");
}

/* File Helper Functions */
int file_exists(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}

void add_student_to_file(Student *s) {
    FILE *f = fopen(DATAFILE, "ab");
    if (!f) {
        perror("Unable to open data file for appending");
        return;
    }
    
    // Write data properly to avoid corruption
    size_t written = fwrite(s, sizeof(Student), 1, f);
    fflush(f); // Force write to disk
    fclose(f);
    
    if (written == 1) {
        printf("\n[SUCCESS] Student added successfully.\n");
    } else {
        printf("\n[ERROR] Failed to write student data.\n");
    }
}

int find_student_by_id(int id, Student *out) {
    FILE *f = fopen(DATAFILE, "rb");
    if (!f) return 0;
    
    Student s;
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (s.id == id) {
            if (out) *out = s;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int find_student_by_name(const char *name, Student *out) {
    FILE *f = fopen(DATAFILE, "rb");
    if (!f) return 0;
    
    Student s;
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (strstr(s.name, name) != NULL) {
            if (out) *out = s;
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void display_student(Student *s) {
    printf("\n");
    print_line();
    printf("             STUDENT RECORD DETAILS\n");
    print_line();
    printf("ID         : %d\n", s->id);
    printf("Name       : %s\n", s->name);
    printf("Email      : %s\n", s->email);
    printf("Phone      : %s\n", s->phone);
    printf("Section    : %s\n", s->section);
    printf("Marks      : ");
    for (int i = 0; i < SUBJECTS; i++) {
        printf("%d ", s->marks[i]);
    }
    printf("\nAttendance : %.2f%%\n", s->attendance);
    printf("Fee Status : %.2f\n", s->fee);
    print_line();
}

float calculate_average(int marks[]) {
    int sum = 0;
    for (int i = 0; i < SUBJECTS; i++) {
        sum += marks[i];
    }
    return (float)sum / SUBJECTS;
}

/* Export Function */
void export_all_students() {
    FILE *f = fopen(DATAFILE, "rb");
    if (!f) {
        printf("\n[ERROR] No student records found to export.\n");
        return;
    }
    
    char filename[100];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    snprintf(filename, sizeof(filename), "students_export_%04d%02d%02d_%02d%02d%02d.txt",
             t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
             t->tm_hour, t->tm_min, t->tm_sec);
    
    FILE *exportFile = fopen(filename, "w");
    if (!exportFile) {
        perror("Unable to create export file");
        fclose(f);
        return;
    }
    
    fprintf(exportFile, "========================================================\n");
    fprintf(exportFile, "        STUDENT RECORD MANAGEMENT SYSTEM\n");
    fprintf(exportFile, "              EXPORTED STUDENT DATA\n");
    fprintf(exportFile, "========================================================\n");
    fprintf(exportFile, "Export Date: %04d-%02d-%02d %02d:%02d:%02d\n",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec);
    fprintf(exportFile, "========================================================\n\n");
    
    Student s;
    int count = 0;
    
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        count++;
        fprintf(exportFile, "\n[RECORD #%d]\n", count);
        fprintf(exportFile, "--------------------------------------------------------\n");
        fprintf(exportFile, "ID           : %d\n", s.id);
        fprintf(exportFile, "Name         : %s\n", s.name);
        fprintf(exportFile, "Email        : %s\n", s.email);
        fprintf(exportFile, "Phone        : %s\n", s.phone);
        fprintf(exportFile, "Section      : %s\n", s.section);
        fprintf(exportFile, "Subject Marks: ");
        for (int i = 0; i < SUBJECTS; i++) {
            fprintf(exportFile, "%d ", s.marks[i]);
        }
        fprintf(exportFile, "\nAverage      : %.2f\n", calculate_average(s.marks));
        fprintf(exportFile, "Attendance   : %.2f%%\n", s.attendance);
        fprintf(exportFile, "Fee Status   : %.2f\n", s.fee);
        fprintf(exportFile, "--------------------------------------------------------\n");
    }
    
    fprintf(exportFile, "\n========================================================\n");
    fprintf(exportFile, "Total Records Exported: %d\n", count);
    fprintf(exportFile, "========================================================\n");
    
    fclose(f);
    fclose(exportFile);
    
    printf("\n[SUCCESS] Data exported successfully!\n");
    printf("Filename: %s\n", filename);
    printf("Total records exported: %d\n", count);
}

/* Admin Operations */
void admin_add_student() {
    Student s;
    printf("\n");
    print_separator();
    printf("              ADD NEW STUDENT (ADMIN)\n");
    print_separator();
    
    printf("Enter student ID: ");
    if (scanf("%d", &s.id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    if (find_student_by_id(s.id, NULL)) {
        printf("[ERROR] Student with ID %d already exists.\n", s.id);
        return;
    }
    
    printf("Enter student name: ");
    fgets(s.name, sizeof(s.name), stdin);
    strip_newline(s.name);
    
    printf("Enter email: ");
    fgets(s.email, sizeof(s.email), stdin);
    strip_newline(s.email);
    
    printf("Enter phone: ");
    fgets(s.phone, sizeof(s.phone), stdin);
    strip_newline(s.phone);
    
    printf("Enter section: ");
    fgets(s.section, sizeof(s.section), stdin);
    strip_newline(s.section);
    
    printf("Enter marks for %d subjects (space separated): ", SUBJECTS);
    for (int i = 0; i < SUBJECTS; i++) {
        if (scanf("%d", &s.marks[i]) != 1) 
            s.marks[i] = 0;
    }
    clear_stdin();
    
    printf("Enter attendance percentage (0-100): ");
    if (scanf("%f", &s.attendance) != 1) {
        s.attendance = 0.0f;
    }
    clear_stdin();
    
    printf("Enter fee amount: ");
    if (scanf("%f", &s.fee) != 1) {
        s.fee = 0.0f;
    }
    clear_stdin();
    
    printf("Set password for student: ");
    fgets(s.password, sizeof(s.password), stdin);
    strip_newline(s.password);
    
    add_student_to_file(&s);
}

void admin_view_all_students() {
    FILE *f = fopen(DATAFILE, "rb");
    if (!f) {
        printf("\n[ERROR] No student records found.\n");
        return;
    }
    
    Student s;
    int count = 0;
    
    printf("\n");
    print_separator();
    printf("           ALL STUDENTS (ADMIN VIEW)\n");
    print_separator();
    
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        count++;
        printf("\n[Record #%d]\n", count);
        printf("ID: %d | Name: %s | Email: %s\n", s.id, s.name, s.email);
        printf("Phone: %s | Section: %s\n", s.phone, s.section);
        printf("Marks: ");
        for (int i = 0; i < SUBJECTS; i++) 
            printf("%d ", s.marks[i]);
        printf("| Avg: %.2f\n", calculate_average(s.marks));
        printf("Attendance: %.2f%% | Fee: %.2f\n", s.attendance, s.fee);
        print_line();
    }
    
    printf("Total Records: %d\n", count);
    print_separator();
    fclose(f);
}

void admin_delete_student() {
    int id;
    printf("\n");
    print_separator();
    printf("           DELETE STUDENT (ADMIN)\n");
    print_separator();
    
    printf("Enter student ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    if (!file_exists(DATAFILE)) {
        printf("[ERROR] No records exist.\n");
        return;
    }
    
    FILE *f = fopen(DATAFILE, "rb");
    FILE *tf = fopen("temp.dat", "wb");
    if (!f || !tf) {
        perror("[ERROR] File error");
        if (f) fclose(f);
        if (tf) fclose(tf);
        return;
    }
    
    Student s;
    int found = 0;
    
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (s.id == id) {
            found = 1;
            continue;
        }
        fwrite(&s, sizeof(Student), 1, tf);
    }
    
    fclose(f);
    fclose(tf);
    
    if (!found) {
        printf("[ERROR] Student with ID %d not found.\n", id);
        remove("temp.dat");
    } else {
        remove(DATAFILE);
        rename("temp.dat", DATAFILE);
        printf("[SUCCESS] Student with ID %d deleted successfully.\n", id);
    }
}

void admin_search_student() {
    int choice;
    printf("\n");
    print_separator();
    printf("           SEARCH STUDENT (ADMIN)\n");
    print_separator();
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Choose option: ");
    
    if (scanf("%d", &choice) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    Student s;
    
    if (choice == 1) {
        int id;
        printf("Enter student ID: ");
        if (scanf("%d", &id) != 1) {
            clear_stdin();
            printf("[ERROR] Invalid input.\n");
            return;
        }
        clear_stdin();
        
        if (find_student_by_id(id, &s)) {
            display_student(&s);
        } else {
            printf("[ERROR] Student with ID %d not found.\n", id);
        }
    } else if (choice == 2) {
        char name[MAX_NAME];
        printf("Enter student name (partial match allowed): ");
        fgets(name, sizeof(name), stdin);
        strip_newline(name);
        
        if (find_student_by_name(name, &s)) {
            display_student(&s);
        } else {
            printf("[ERROR] No student found with name containing '%s'.\n", name);
        }
    } else {
        printf("[ERROR] Invalid option.\n");
    }
}

/* Staff Operations */
void staff_add_student() {
    admin_add_student();
}

void staff_search_student() {
    admin_search_student();
}

void staff_view_all_students() {
    admin_view_all_students();
}

void staff_edit_marks() {
    int id;
    printf("\n");
    print_separator();
    printf("           EDIT STUDENT MARKS (STAFF)\n");
    print_separator();
    
    printf("Enter student ID to edit marks: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    if (!file_exists(DATAFILE)) {
        printf("[ERROR] No records.\n");
        return;
    }
    
    FILE *f = fopen(DATAFILE, "rb+");
    if (!f) {
        perror("[ERROR] Unable to open data file");
        return;
    }
    
    Student s;
    int found = 0;
    
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (s.id == id) {
            found = 1;
            printf("Current marks: ");
            for (int i = 0; i < SUBJECTS; i++) 
                printf("%d ", s.marks[i]);
            
            printf("\nEnter new marks for %d subjects: ", SUBJECTS);
            for (int i = 0; i < SUBJECTS; i++) {
                if (scanf("%d", &s.marks[i]) != 1) 
                    s.marks[i] = 0;
            }
            clear_stdin();
            
            fseek(f, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, f);
            printf("[SUCCESS] Marks updated successfully.\n");
            break;
        }
    }
    
    if (!found) 
        printf("[ERROR] Student with ID %d not found.\n", id);
    
    fclose(f);
}

void staff_update_attendance() {
    int id;
    printf("\n");
    print_separator();
    printf("           UPDATE ATTENDANCE (STAFF)\n");
    print_separator();
    
    printf("Enter student ID to update attendance: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    if (!file_exists(DATAFILE)) {
        printf("[ERROR] No records.\n");
        return;
    }
    
    FILE *f = fopen(DATAFILE, "rb+");
    if (!f) {
        perror("[ERROR] Unable to open data file");
        return;
    }
    
    Student s;
    int found = 0;
    
    while (fread(&s, sizeof(Student), 1, f) == 1) {
        if (s.id == id) {
            found = 1;
            printf("Current attendance: %.2f%%\n", s.attendance);
            printf("Enter new attendance percentage (0-100): ");
            if (scanf("%f", &s.attendance) != 1) 
                s.attendance = 0.0f;
            clear_stdin();
            
            fseek(f, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, f);
            printf("[SUCCESS] Attendance updated successfully.\n");
            break;
        }
    }
    
    if (!found) 
        printf("[ERROR] Student with ID %d not found.\n", id);
    
    fclose(f);
}

/* Student Operations */
void student_search_by_id(int student_id) {
    Student s;
    printf("\n");
    print_separator();
    printf("           SEARCH STUDENT (READ-ONLY)\n");
    print_separator();
    
    printf("Enter student ID to search: ");
    int search_id;
    if (scanf("%d", &search_id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return;
    }
    clear_stdin();
    
    if (find_student_by_id(search_id, &s)) {
        display_student(&s);
    } else {
        printf("[ERROR] Student with ID %d not found.\n", search_id);
    }
}

void student_view_own(int student_id) {
    Student s;
    if (!find_student_by_id(student_id, &s)) {
        printf("\n[ERROR] No record for ID %d\n", student_id);
        return;
    }
    display_student(&s);
}

/* Authentication Functions */
int admin_login() {
    char user[50], pass[50];
    printf("\n");
    print_separator();
    printf("                ADMIN LOGIN\n");
    print_separator();
    
    printf("Username: ");
    if (!fgets(user, sizeof(user), stdin)) return 0;
    strip_newline(user);
    
    printf("Password: ");
    if (!fgets(pass, sizeof(pass), stdin)) return 0;
    strip_newline(pass);
    
    if (strcmp(user, "admin") == 0 && strcmp(pass, "admin123") == 0) {
        printf("[SUCCESS] Admin login successful!\n");
        return 1;
    }
    
    printf("[ERROR] Invalid credentials.\n");
    return 0;
}

int staff_login() {
    char user[50], pass[50];
    printf("\n");
    print_separator();
    printf("                STAFF LOGIN\n");
    print_separator();
    
    printf("Username: ");
    if (!fgets(user, sizeof(user), stdin)) return 0;
    strip_newline(user);
    
    printf("Password: ");
    if (!fgets(pass, sizeof(pass), stdin)) return 0;
    strip_newline(pass);
    
    if (strcmp(user, "staff") == 0 && strcmp(pass, "staff123") == 0) {
        printf("[SUCCESS] Staff login successful!\n");
        return 1;
    }
    
    printf("[ERROR] Invalid credentials.\n");
    return 0;
}

int student_login(int *out_id) {
    int id;
    char pass[50];
    printf("\n");
    print_separator();
    printf("               STUDENT LOGIN\n");
    print_separator();
    
    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        clear_stdin();
        printf("[ERROR] Invalid input.\n");
        return 0;
    }
    clear_stdin();
    
    printf("Enter password: ");
    if (!fgets(pass, sizeof(pass), stdin)) return 0;
    strip_newline(pass);
    
    Student s;
    if (!find_student_by_id(id, &s)) {
        printf("[ERROR] No such student ID.\n");
        return 0;
    }
    
    if (strcmp(s.password, pass) == 0) {
        printf("[SUCCESS] Student login successful!\n");
        *out_id = id;
        return 1;
    } else {
        printf("[ERROR] Incorrect password.\n");
        return 0;
    }
}

/* Menu Functions */
void admin_menu() {
    while (1) {
        printf("\n");
        print_separator();
        printf("          ADMIN MENU (FULL CONTROL)\n");
        print_separator();
        printf("1. Add student\n");
        printf("2. Delete student\n");
        printf("3. Search student\n");
        printf("4. View all students\n");
        printf("5. Export data to file\n");
        printf("6. Logout\n");
        print_line();
        printf("Choose option: ");
        
        int opt;
        if (scanf("%d", &opt) != 1) {
            clear_stdin();
            printf("[ERROR] Invalid input.\n");
            continue;
        }
        clear_stdin();
        
        switch(opt) {
            case 1: admin_add_student(); break;
            case 2: admin_delete_student(); break;
            case 3: admin_search_student(); break;
            case 4: admin_view_all_students(); break;
            case 5: export_all_students(); break;
            case 6: 
                printf("[SUCCESS] Logged out.\n"); 
                return;
            default: 
                printf("[ERROR] Invalid option.\n");
        }
    }
}

void staff_menu() {
    while (1) {
        printf("\n");
        print_separator();
        printf("        STAFF MENU (READ-WRITE ACCESS)\n");
        print_separator();
        printf("1. Add student\n");
        printf("2. Search student\n");
        printf("3. View all students\n");
        printf("4. Edit student marks\n");
        printf("5. Update attendance\n");
        printf("6. Logout\n");
        print_line();
        printf("Choose option: ");
        
        int opt;
        if (scanf("%d", &opt) != 1) {
            clear_stdin();
            printf("[ERROR] Invalid input.\n");
            continue;
        }
        clear_stdin();
        
        switch(opt) {
            case 1: staff_add_student(); break;
            case 2: staff_search_student(); break;
            case 3: staff_view_all_students(); break;
            case 4: staff_edit_marks(); break;
            case 5: staff_update_attendance(); break;
            case 6: 
                printf("[SUCCESS] Logged out.\n"); 
                return;
            default: 
                printf("[ERROR] Invalid option.\n");
        }
    }
}

void student_menu(int student_id) {
    while (1) {
        printf("\n");
        print_separator();
        printf("        STUDENT MENU (READ-ONLY ACCESS)\n");
        print_separator();
        printf("1. View my details\n");
        printf("2. Search other student\n");
        printf("3. Logout\n");
        print_line();
        printf("Choose option: ");
        
        int opt;
        if (scanf("%d", &opt) != 1) {
            clear_stdin();
            printf("[ERROR] Invalid input.\n");
            continue;
        }
        clear_stdin();
        
        switch(opt) {
            case 1: student_view_own(student_id); break;
            case 2: student_search_by_id(student_id); break;
            case 3: 
                printf("[SUCCESS] Logged out.\n"); 
                return;
            default: 
                printf("[ERROR] Invalid option.\n");
        }
    }
}

int main() {
    printf("\n");
    print_separator();
    printf("   STUDENT RECORD MANAGEMENT SYSTEM (SRMS)\n");
    printf("        Role-Based Access Control\n");
    print_separator();
    printf("\nDEFAULT CREDENTIALS:\n");
    printf("  Admin  -> Username: admin  | Password: admin123\n");
    printf("  Staff  -> Username: staff  | Password: staff123\n");
    printf("  Student-> Use your ID and password\n");
    print_separator();
    
    while (1) {
        printf("\n");
        print_separator();
        printf("              LOGIN SELECTION MENU\n");
        print_separator();
        printf("1. Admin Login (Full Control)\n");
        printf("2. Staff Login (Read-Write Access)\n");
        printf("3. Student Login (Read-Only Access)\n");
        printf("4. Exit\n");
        print_line();
        printf("Choose option: ");
        
        int choice;
        if (scanf("%d", &choice) != 1) {
            clear_stdin();
            printf("[ERROR] Invalid input.\n");
            continue;
        }
        clear_stdin();
        
        switch(choice) {
            case 1:
                if (admin_login()) {
                    admin_menu();
                }
                break;
            case 2:
                if (staff_login()) {
                    staff_menu();
                }
                break;
            case 3: {
                int sid = -1;
                if (student_login(&sid)) {
                    student_menu(sid);
                }
                break;
            }
            case 4:
                printf("\n");
                print_separator();
                printf("     Thank you for using SRMS!\n");
                printf("              Goodbye!\n");
                print_separator();
                printf("\n");
                return 0;
            default:
                printf("[ERROR] Invalid option.\n");
        }
    }
    
    return 0;
}
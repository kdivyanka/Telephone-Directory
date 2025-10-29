/*
  telephone_directory.c
  Basic Telephone Directory Maintenance System
  - dept.txt  format: deptCode,deptName
  - emp.txt   format: empId,empName,deptCode,location
  - tel.txt   format: deptCode,empId,phoneNumber
  NOTE: Simple, single-file teaching implementation.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DEPT_FILE "dept.txt"
#define EMP_FILE  "emp.txt"
#define TEL_FILE  "tel.txt"

#define MAX_LINE 256
#define MAX_NAME 64

/* Utility: trim newline */
void trim_newline(char *s){
    size_t n = strlen(s);
    if(n>0 && s[n-1]=='\n') s[n-1] = '\0';
}

/* Lowercase copy */
void strtolower(const char *src, char *dst){
    for(; *src; src++, dst++) *dst = tolower((unsigned char)*src);
    *dst = '\0';
}

/* Wait for Enter */
void wait_enter(){
    printf("Press Enter to continue...");
    while (getchar() != '\n'); /* consume leftover */
    /* wait for actual Enter */
    getchar();
}

/* Check if file empty (or missing) */
int file_is_empty(const char *fname){
    FILE *f = fopen(fname, "r");
    if(!f) return 1;
    int c = fgetc(f);
    fclose(f);
    return (c == EOF);
}

/* Get next numeric id from a file where first field is numeric id.
   base = starting id if file empty */
int get_next_numeric_id(const char *filename, int base){
    FILE *f = fopen(filename, "r");
    if(!f) return base;
    int max = base - 1;
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *tok = strtok(line, ",");
        if(tok){
            int id = atoi(tok);
            if(id > max) max = id;
        }
    }
    fclose(f);
    return max + 1;
}

/* Check duplicate department name (case-insensitive). Return 1 if exists */
int dept_name_exists(const char *name){
    FILE *f = fopen(DEPT_FILE, "r");
    if(!f) return 0;
    char line[MAX_LINE];
    char lower_name[MAX_NAME];
    strtolower(name, lower_name);
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *code = strtok(line, ",");
        char *dname = strtok(NULL, ",");
        if(dname){
            char lower_dname[MAX_NAME];
            strtolower(dname, lower_dname);
            if(strcmp(lower_name, lower_dname)==0){
                fclose(f); return 1;
            }
        }
    }
    fclose(f); return 0;
}

/* Verify dept code exists and optionally fetch name */
int dept_code_exists(int code, char *out_name){
    FILE *f = fopen(DEPT_FILE, "r");
    if(!f) return 0;
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *sc = strtok(line, ",");
        char *dname = strtok(NULL, ",");
        if(sc && dname){
            if(atoi(sc) == code){
                if(out_name) strncpy(out_name, dname, MAX_NAME);
                fclose(f); return 1;
            }
        }
    }
    fclose(f); return 0;
}

/* Print departments */
void view_departments(){
    FILE *f = fopen(DEPT_FILE, "r");
    printf("\n--- Departments ---\n");
    if(!f){
        printf("No departments found.\n");
        return;
    }
    printf("%-6s  %s\n", "Code", "Name");
    printf("------  ----------------\n");
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *sc = strtok(line, ",");
        char *dname = strtok(NULL, ",");
        if(sc && dname){
            printf("%-6s  %s\n", sc, dname);
        }
    }
    fclose(f);
}

/* Add department */
void add_department(){
    char name[64];
    printf("\nAdd Department\n--------------\n");
    printf("Enter department name (max 15 chars): ");
    if(!fgets(name, sizeof(name), stdin)) return;
    trim_newline(name);
    if(strlen(name)==0 || strlen(name) > 15){
        printf("Invalid name length.\n");
        wait_enter();
        return;
    }
    if(dept_name_exists(name)){
        printf("Department name already exists (case-insensitive).\n");
        wait_enter();
        return;
    }
    int newcode = get_next_numeric_id(DEPT_FILE, 1000);
    FILE *f = fopen(DEPT_FILE, "a");
    if(!f){
        perror("Could not open dept file");
        return;
    }
    fprintf(f, "%04d,%s\n", newcode, name);
    fclose(f);
    printf("Added department: %04d - %s\n", newcode, name);
    wait_enter();
}

/* View employees */
void view_employees(){
    FILE *f = fopen(EMP_FILE, "r");
    printf("\n--- Employees ---\n");
    if(!f){
        printf("No employees found.\n");
        return;
    }
    printf("%-6s  %-25s  %-6s  %-5s\n", "EmpID", "Name", "Dept", "Loc");
    printf("------  -------------------------  ------  -----\n");
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *eid = strtok(line, ",");
        char *ename = strtok(NULL, ",");
        char *dcode = strtok(NULL, ",");
        char *loc = strtok(NULL, ",");
        if(eid && ename && dcode && loc){
            printf("%-6s  %-25s  %-6s  %-5s\n", eid, ename, dcode, loc);
        }
    }
    fclose(f);
}

/* Check employee exists and optionally return details */
int emp_exists(const char *empid, char *out_name, char *out_dept, char *out_loc){
    FILE *f = fopen(EMP_FILE, "r");
    if(!f) return 0;
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char copy[MAX_LINE];
        strncpy(copy, line, MAX_LINE);
        char *eid = strtok(copy, ",");
        char *ename = strtok(NULL, ",");
        char *dcode = strtok(NULL, ",");
        char *loc = strtok(NULL, ",");
        if(eid && strcmp(eid, empid)==0){
            if(out_name) strncpy(out_name, ename, MAX_NAME);
            if(out_dept) strncpy(out_dept, dcode, 8);
            if(out_loc) strncpy(out_loc, loc, 8);
            fclose(f); return 1;
        }
    }
    fclose(f); return 0;
}

/* Add employee */
void add_employee(){
    char name[64], loc[16], dept_input[16];
    printf("\nAdd Employee\n------------\n");
    printf("Enter employee name (max 25 chars): ");
    if(!fgets(name, sizeof(name), stdin)) return;
    trim_newline(name);
    if(strlen(name)==0 || strlen(name) > 25){ printf("Invalid name length.\n"); wait_enter(); return; }
    view_departments();
    printf("\nEnter department code (e.g. 1000): ");
    if(!fgets(dept_input, sizeof(dept_input), stdin)) return;
    trim_newline(dept_input);
    int dcode = atoi(dept_input);
    char deptname[MAX_NAME];
    if(!dept_code_exists(dcode, deptname)){
        printf("Invalid department code.\n"); wait_enter(); return;
    }
    printf("Department: %s\n", deptname);
    printf("Enter location (max 5 chars): ");
    if(!fgets(loc, sizeof(loc), stdin)) return;
    trim_newline(loc);
    if(strlen(loc)==0 || strlen(loc) > 5){ printf("Invalid location.\n"); wait_enter(); return; }
    int new_emp_id = get_next_numeric_id(EMP_FILE, 1000);
    FILE *f = fopen(EMP_FILE, "a");
    if(!f){ perror("Could not open emp file"); return; }
    fprintf(f, "%04d,%s,%04d,%s\n", new_emp_id, name, dcode, loc);
    fclose(f);
    printf("Added employee: %04d - %s\n", new_emp_id, name);
    wait_enter();
}

/* Get next telephone serial (1..999) for a dept */
int next_tel_serial_for_dept(int deptcode){
    FILE *f = fopen(TEL_FILE, "r");
    if(!f) return 1;
    int max = 0;
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char *sc = strtok(line, ",");
        char *eid = strtok(NULL, ",");
        char *pnum = strtok(NULL, ",");
        if(sc && pnum){
            if(atoi(sc) == deptcode){
                int p = atoi(pnum);
                int serial = p % 1000; /* last 3 digits */
                if(serial > max) max = serial;
            }
        }
    }
    fclose(f);
    return max + 1;
}

/* Add telephone number */
void add_telephone(){
    char empid[16];
    printf("\nAdd Telephone Number\n--------------------\n");
    printf("Enter Employee ID (e.g. 1000): ");
    if(!fgets(empid, sizeof(empid), stdin)) return;
    trim_newline(empid);
    char ename[MAX_NAME], dcode_str[16], loc[16];
    if(!emp_exists(empid, ename, dcode_str, loc)){
        printf("Employee ID not found.\n"); wait_enter(); return;
    }
    int dcode = atoi(dcode_str);
    printf("Employee: %s (Dept %04d, Loc %s)\n", ename, dcode, loc);
    int serial = next_tel_serial_for_dept(dcode);
    if(serial > 999){ printf("No more numbers available for this department.\n"); wait_enter(); return; }
    char phone[16];
    sprintf(phone, "%04d%03d", dcode, serial);
    FILE *f = fopen(TEL_FILE, "a");
    if(!f){ perror("Could not open tel file"); return; }
    fprintf(f, "%04d,%s,%s\n", dcode, empid, phone);
    fclose(f);
    printf("Allocated telephone number: %s\n", phone);
    wait_enter();
}

/* Enquiry by employee name (case-insensitive) */
void enquiry_by_name(){
    char q[64];
    printf("\nEnquiry by Name\n---------------\n");
    printf("Enter name to search (case-insensitive): ");
    if(!fgets(q, sizeof(q), stdin)) return;
    trim_newline(q);
    if(strlen(q)==0){ printf("Empty query.\n"); wait_enter(); return; }
    char qlow[MAX_NAME];
    strtolower(q, qlow);
    /* find matching employees */
    FILE *f = fopen(EMP_FILE, "r");
    if(!f){ printf("No employees data.\n"); return; }
    int found = 0;
    char line[MAX_LINE];
    while(fgets(line, sizeof(line), f)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char copy[MAX_LINE]; strncpy(copy, line, MAX_LINE);
        char *eid = strtok(copy, ",");
        char *ename = strtok(NULL, ",");
        char *dcode = strtok(NULL, ",");
        char *loc = strtok(NULL, ",");
        if(eid && ename){
            char elow[MAX_NAME]; strtolower(ename, elow);
            if(strstr(elow, qlow) != NULL){
                found = 1;
                printf("\nFound: %s (ID %s) Dept %s Loc %s\n", ename, eid, dcode?dcode:"", loc?loc:"");
                /* list telephone numbers */
                FILE *t = fopen(TEL_FILE, "r");
                int got = 0;
                if(t){
                    char tline[MAX_LINE];
                    while(fgets(tline, sizeof(tline), t)){
                        trim_newline(tline);
                        if(strlen(tline)==0) continue;
                        char *tsc = strtok(tline, ",");
                        char *teid = strtok(NULL, ",");
                        char *tphone = strtok(NULL, ",");
                        if(teid && strcmp(teid, eid)==0){
                            printf("  Phone: %s\n", tphone);
                            got = 1;
                        }
                    }
                    fclose(t);
                }
                if(!got) printf("  (No phone numbers allocated)\n");
            }
        }
    }
    fclose(f);
    if(!found) printf("No employee matched the name.\n");
    wait_enter();
}

/* Enquiry by phone number */
void enquiry_by_phone(){
    char q[32];
    printf("\nEnquiry by Phone\n----------------\n");
    printf("Enter phone number (7 digits): ");
    if(!fgets(q, sizeof(q), stdin)) return;
    trim_newline(q);
    if(strlen(q)==0){ printf("Empty query.\n"); wait_enter(); return; }
    FILE *t = fopen(TEL_FILE, "r");
    if(!t){ printf("No telephone data.\n"); wait_enter(); return; }
    char line[MAX_LINE];
    int found = 0;
    while(fgets(line, sizeof(line), t)){
        trim_newline(line);
        if(strlen(line)==0) continue;
        char copy[MAX_LINE]; strncpy(copy, line, MAX_LINE);
        char *dcode = strtok(copy, ",");
        char *eid = strtok(NULL, ",");
        char *phone = strtok(NULL, ",");
        if(phone && strcmp(phone, q)==0){
            found = 1;
            /* lookup employee */
            char ename[MAX_NAME], deptcode[16], loc[16];
            if(emp_exists(eid, ename, deptcode, loc)){
                printf("Phone: %s\nEmployee: %s (ID %s)\nDept: %s\nLoc: %s\n", phone, ename, eid, deptcode, loc);
            } else {
                printf("Phone matches, but employee record not found (ID %s)\n", eid);
            }
            break;
        }
    }
    fclose(t);
    if(!found) printf("Telephone number not found.\n");
    wait_enter();
}

/* Simple menu helpers */
void department_menu(){
    while(1){
        printf("\nDepartment Maintenance\n1) Add Department\n2) View Departments\n3) Back\nChoose: ");
        int c = getchar();
        while(getchar()!='\n'); /* flush */
        if(c=='1') add_department();
        else if(c=='2') view_departments();
        else if(c=='3') break;
        else printf("Invalid.\n");
    }
}

void employee_menu(){
    while(1){
        printf("\nEmployee Maintenance\n1) Add Employee\n2) View Employees\n3) Back\nChoose: ");
        int c = getchar();
        while(getchar()!='\n');
        if(c=='1') add_employee();
        else if(c=='2') view_employees();
        else if(c=='3') break;
        else printf("Invalid.\n");
    }
}

void telephone_menu(){
    while(1){
        printf("\nTelephone Directory Maintenance\n1) Add Telephone\n2) Back\nChoose: ");
        int c = getchar();
        while(getchar()!='\n');
        if(c=='1') add_telephone();
        else if(c=='2') break;
        else printf("Invalid.\n");
    }
}

void enquiry_menu(){
    while(1){
        printf("\nTelephone Enquiry\n1) By Employee Name\n2) By Telephone Number\n3) Back\nChoose: ");
        int c = getchar();
        while(getchar()!='\n');
        if(c=='1') enquiry_by_name();
        else if(c=='2') enquiry_by_phone();
        else if(c=='3') break;
        else printf("Invalid.\n");
    }
}

/* If no employee exists yet, allow initial setup without login */
void initial_setup_if_needed(){
    if(file_is_empty(EMP_FILE)){
        printf("No employees found. You need to create at least one department and one employee.\n");
        while(file_is_empty(DEPT_FILE)){
            printf("\nCreate initial department:\n");
            add_department();
        }
        while(file_is_empty(EMP_FILE)){
            printf("\nCreate initial employee:\n");
            add_employee();
        }
    }
}

/* Login: only allow a valid employee id. */
int login(){
    char uid[16];
    printf("Login (enter your Employee ID): ");
    if(!fgets(uid, sizeof(uid), stdin)) return 0;
    trim_newline(uid);
    if(emp_exists(uid, NULL, NULL, NULL)) return 1;
    printf("Login Denied.\n");
    return 0;
}

int main(){
    printf("Telephone Directory Maintenance System (basic)\n");
    initial_setup_if_needed();
    if(!login()) return 0;
    while(1){
        printf("\nMain Menu\n1) Department Maintenance\n2) Employee Maintenance\n3) Telephone Directory Maintenance\n4) Telephone Enquiry\n5) Exit\nChoose: ");
        int c = getchar();
        while(getchar()!='\n');
        if(c=='1') department_menu();
        else if(c=='2') employee_menu();
        else if(c=='3') telephone_menu();
        else if(c=='4') enquiry_menu();
        else if(c=='5'){ printf("Goodbye.\n"); break; }
        else printf("Invalid.\n");
    }
    return 0;
}
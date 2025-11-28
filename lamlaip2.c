#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char id[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDays;
} Employee;

int calculatePageCount(float number) {
    int i = number;
    if (number > i) {
        return i + 1;
    }
    return i;
}

int getIntInput(char label[], int min, int max) {
    char buffer[100];
    int number;
    char *endptr;

    do {
        printf("\n%s: ", label);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Loi khi nhap!\n");
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) == 0) {
            printf("Khong duoc de trong, vui long thu lai!\n");
            continue;
        }
        number = (int)strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Vui long nhap so hop le!\n");
            continue;
        }
        if (number < min || number > max) {
            printf("Vui long nhap so lon hon hoac bang %d va nho hon hoac bang %d\n", min, max);
        } else {
            break;
        }
    } while (1);

    return number;
}

double getDoubleInput(char label[], double min, double max) {
    double number;
    do {
        printf("\n%s: ", label);
        scanf("%lf", &number);
        while (getchar() != '\n');
        if (number < min || number > max) {
            printf("\nVui long nhap so lon hon hoac bang %.0lf va nho hon hoac bang %.0lf", min, max);
        } else {
            break;
        }
    } while (1);
    return number;
}

void getStringInput(char *str, const char label[], int size, int minLen, int maxLen) {
    if (minLen < 0) minLen = 0;
    if (maxLen <= 0 || maxLen >= size) maxLen = size - 1;

    do {
        printf("\n%s: ", label);
        fgets(str, size, stdin);
        if (strchr(str, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        } else {
            str[strcspn(str, "\n")] = '\0';
        }

        int len = strlen(str);
        if (len < minLen || len > maxLen) {
            printf("Vui long nhap lon hon %d ky tu va toi da %d ky tu!\n", minLen, maxLen);
        } else {
            break;
        }
    } while (1);
} 
int findEmployeeIndexById(Employee *list, int count, char *inputId) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].id, inputId) == 0) {
            return i;
        }
    }
    return -1;
}

void createNewEmployee(Employee *list, int *count) {
    int quantity = getIntInput("Nhap so luong", 1, 10);
    int oldCount = *count;
    *count += quantity;

    for (int i = oldCount; i < oldCount + quantity; i++) {
        while (1) {
            printf("---------- Nhan vien thu %d------------", i + 1);
            getStringInput(list[i].id, "Nhap ID nhan vien (toi da 20 ky tu)", sizeof(list[i].id), 1, 20);
            if (findEmployeeIndexById(list, i, list[i].id) >= 0) {
                printf("\nID nay da ton tai, vui long nhap lai!\n");
            } else {
                break;
            }
        }

        getStringInput(list[i].name, "Nhap ten nhan vien (toi da 50 ky tu)", sizeof(list[i].name), 1, 50);
        getStringInput(list[i].position, "Nhap chuc vu (toi da 15 ky tu)", sizeof(list[i].position), 1, 15);
        list[i].baseSalary = getDoubleInput("Nhap luong co ban (1.000 - 200.000.000)", 1000, 200000000);
        list[i].workDays = 0; 
        printf("\nThem nhan vien thanh cong!\n");
    }
}

void updateEmployeeInfo(Employee *list, int *count) {
    char inputId[20];
    getStringInput(inputId, "Nhap id nhan vien muon tim (toi da 20 ky tu)", sizeof(inputId), 1, 20);

    int index = findEmployeeIndexById(list, *count, inputId);

    if (index >= 0) {
        printf("\n\nSua thong tin cua nhan vien: ");
        getStringInput(list[index].position, "Nhap chuc vu moi (toi da 15 ky tu)", sizeof(list[index].position), 1, 15);
        list[index].baseSalary = getDoubleInput("Nhap luong moi (1.000 - 200.000.000)", 1000, 200000000);
    } else {
        printf("\nKhong ton tai nhan vien voi id nay\n");
    }
}

void removeEmployee(Employee *list, int *count) {
    char inputId[20];
    int isConfirm = 0;
    getStringInput(inputId, "Nhap id nhan vien muon xoa (toi da 20 ky tu)", sizeof(inputId), 1, 20);
    int index = findEmployeeIndexById(list, *count, inputId);
    if (index >= 0) {
        isConfirm = getIntInput("Ban co chac muon xoa nhan vien nay? (0 = huy, 1 = dong y)", 0, 1);
        if (isConfirm) {
            for (int i = index; i < *count - 1; i++) {
                list[i] = list[i + 1];
            }
            memset(&list[*count - 1], 0, sizeof(Employee));
            --(*count);
            printf("\nXoa thanh cong!\n");
        }
    } else {
        printf("\nKhong ton tai nhan vien voi id nay\n");
    }
}

void displayEmployeeList(Employee *list, int count) {
    int currentPage = 1;
    int itemsPerPage = 5;
    int startPage, endPage;
    int totalPages = calculatePageCount((float)count / itemsPerPage);

    if (!(count)) {
        printf("\nLoi, khong co nhan su nao!");
        return;
    };

    printf("\n------------- EMPLOYEE PAGE -------------");
    printf("\nTong: %d nhan vien", count);
    printf("\n-----------------------------------------123\n");
    do {
        printf("\n0: thoat\n1-%d: hien thi cac trang tuong ung", totalPages);
        currentPage = getIntInput("Lua chon cua ban", 0, totalPages);
        if (!currentPage) {
            printf("\nDa thoat danh sach nhan vien");
        } else {
            startPage = (currentPage - 1) * itemsPerPage;
            endPage = startPage + itemsPerPage - 1;

            if (endPage > count - 1) {
                endPage = count - 1;
            }

            printf("\n------------- trang: %d/%d-------------", currentPage, totalPages);
            for (int i = startPage; i <= endPage; i++) {
                printf("\nID: %s | ten: %s | chuc vu: %s | luong: %.2lf | ngay lam: %d", 
                       list[i].id, list[i].name, list[i].position, list[i].baseSalary, list[i].workDays);
            }
        }
    } while (currentPage);

}

void searchEmployeeByName(Employee *list, int count) {
    char searchName[50];
    int found = 0;
    getStringInput(searchName, "Nhap ten nhan vien muon tim ", sizeof(searchName), 1, 50);
    printf("\nKet qua tim kiem cho '%s':\n", searchName);
    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, searchName) != NULL) {  
            printf("\nID: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | Ngay lam: %d",
                list[i].id, list[i].name, list[i].position, list[i].baseSalary, list[i].workDays);
            found = 1;
        }
    }
    if (found == 0) {
        printf("\nKhong tim thay nhan vien nao co ten nay!\n");

        return;
    }

}

void sortEmployees(Employee *list, int count) {
    int choice, order;
    printf("\n--- SAP XEP DANH SACH ---");
    printf("\n1. Theo ten nhan vien");
    printf("\n2. Theo luong co ban");
    choice = getIntInput("Nhap lua chon (1-2)", 1, 2);
    order = getIntInput("Chon thu tu (1 = tang dan, 2 = giam dan)", 1, 2);
    // Bubble Sort
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int cmp = 0;
            if (choice == 1) { 
                cmp = strcmp(list[j].name, list[j + 1].name);
            } else if (choice == 2) { 
                if (list[j].baseSalary > list[j + 1].baseSalary) cmp = 1;
                else if (list[j].baseSalary < list[j + 1].baseSalary) cmp = -1;
                else cmp = 0;
            }
            if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                Employee temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printf("\nDanh sach da duoc sap xep!\n");
    for (int i = 0; i < count; i++) {
        printf("\nID: %s | Ten: %s | Chuc vu: %s | Luong: %.2lf | Ngay lam: %d",
               list[i].id, list[i].name, list[i].position, list[i].baseSalary, list[i].workDays);
    }
    printf("\n");
}


void showMenu() {
    printf("--------- MENU QUAN LY NHAN VIEN -----------\n");
    printf("| 1. them nhan vien                        |\n");
    printf("| 2. cap nhat ho so                        |\n");
    printf("| 3. sa thai nhan vien                     |\n");
    printf("| 4. hien thi danh sach                    |\n");
    printf("| 5. tim kiem nhan vien theo ma nhan vien  |\n");
    printf("| 6. sap xep danh sach                     |\n");
    printf("| 7. cham cong theo ngay                   |\n");
    printf("| 8. xem bang cong                         |\n");
    printf("--------------------------------------------\n");
}

int main() {
    int choice;
    int currentCount = 13;
    Employee employeeList[100] = {
        {"E001","Nguyen Van A","Manager",5000,0},
        {"E002","Tran Thi B","Staff",3000,0},
        {"E003","Le Van C","Staff",3200,0},
        {"E004","Pham Thi D","Staff",3100,0},
        {"E005","Hoang Van E","Staff",3050,0},
        {"E006","Nguyen Thi F","Manager",5200,0},
        {"E007","Tran Van G","Staff",3300,0},
        {"E008","Le Thi H","Staff",3000,0},
        {"E009","Pham Van I","Staff",3400,0},
        {"E010","Hoang Thi J","Staff",3150,0},
        {"E011","Nguyen Van K","Staff",3100,0},
        {"E012","Tran Thi L","Manager",5500,0},
        {"E013","Le Van M","Staff",3200,0},
    };

    do {
        showMenu();
        printf("\n");
        choice = getIntInput("Nhap lua chon cua ban 1-8", 1, 8);
        switch (choice) {
            case 1:
                createNewEmployee(employeeList, &currentCount);
                break;
            case 2:
                updateEmployeeInfo(employeeList, &currentCount);
                break;
            case 3:
                removeEmployee(employeeList, &currentCount);
                break;
            case 4:
                displayEmployeeList(employeeList, currentCount);
                break;
            case 5:
                searchEmployeeByName(employeeList, currentCount);
                break;
            case 6:
                sortEmployees(employeeList, currentCount);
                break;
            case 7:
                printf("em van chua lam thay oi ! ");
                break;
            case 8:
                printf("em van chua lam thay oi ! ");
                break;
            default:
                printf("Lua chon khong hop le!");
        }
    } while (choice != 8);

    return 0;
}
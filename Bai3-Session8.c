#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

// Hàm lưu danh sách sinh viên vào file
void saveToFile(struct Student students[], int studentCount, const char* filename) {
    FILE *file = fopen(filename, "w");
    
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de ghi!\n", filename);
        return;
    }

    // Ghi header vào file
    fprintf(file, "+--------+------------------+------+-------+\n");
    fprintf(file, "|   ID   |      Ten         | Tuoi |  GPA  |\n");
    fprintf(file, "+--------+------------------+------+-------+\n");

    // Ghi thông tin từng sinh viên
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "| %-6d | %-16s | %-4d | %-5.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fprintf(file, "+--------+------------------+------+-------+\n");
    fprintf(file, "\nTong so sinh vien: %d\n", studentCount);

    fclose(file);
    printf("Da luu danh sach sinh vien vao file %s thanh cong!\n", filename);
}

int main() {
    // Khởi tạo sẵn 3 sinh viên
    struct Student students[8]; // Tối đa 8 sinh viên (3 khởi tạo + 5 nhập thêm)
    students[0] = (struct Student){1, "Nguyen Van A", 20, 8.5};
    students[1] = (struct Student){2, "Tran Thi B", 21, 9.0};
    students[2] = (struct Student){3, "Le Van C", 19, 7.8};

    int studentCount = 3;
    int maxNewStudents = 5;
    int newStudentCount = 0;

    printf("=== CHUONG TRINH QUAN LY SINH VIEN ===\n\n");
    printf("Hien tai co %d sinh vien duoc khoi tao san.\n", studentCount);
    printf("Ban co the nhap them toi da %d sinh vien.\n\n", maxNewStudents);

    // Nhập thêm sinh viên từ bàn phím
    char choice;
    do {
        if (newStudentCount >= maxNewStudents) {
            printf("Da nhap du so luong toi da (%d sinh vien).\n", maxNewStudents);
            break;
        }

        printf("Ban co muon nhap them sinh vien? (y/n): ");
        scanf(" %c", &choice);
        getchar(); // Xóa ký tự xuống dòng

        if (choice == 'y' || choice == 'Y') {
            printf("\n--- Nhap thong tin sinh vien thu %d ---\n", newStudentCount + 1);
            
            // Nhập ID
            printf("Nhap ID: ");
            scanf("%d", &students[studentCount].id);
            getchar();

            // Nhập tên
            printf("Nhap ten: ");
            fgets(students[studentCount].name, sizeof(students[studentCount].name), stdin);
            students[studentCount].name[strcspn(students[studentCount].name, "\n")] = '\0'; // Xóa ký tự xuống dòng

            // Nhập tuổi
            printf("Nhap tuoi: ");
            scanf("%d", &students[studentCount].age);
            getchar();

            // Nhập GPA
            printf("Nhap GPA: ");
            scanf("%lf", &students[studentCount].gpa);
            getchar();

            studentCount++;
            newStudentCount++;
            printf("Da them sinh vien thanh cong!\n\n");
        } else {
            break;
        }
    } while (newStudentCount < maxNewStudents);

    // In danh sách sinh viên dưới dạng bảng
    printf("\n=== DANH SACH SINH VIEN ===\n");
    printf("+--------+------------------+------+-------+\n");
    printf("|   ID   |      Ten         | Tuoi |  GPA  |\n");
    printf("+--------+------------------+------+-------+\n");

    for (int i = 0; i < studentCount; i++) {
        printf("| %-6d | %-16s | %-4d | %-5.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    printf("+--------+------------------+------+-------+\n");
    printf("\nTong so sinh vien: %d\n", studentCount);
    printf("(Trong do: %d sinh vien khoi tao san, %d sinh vien vua nhap them)\n", 
           studentCount - newStudentCount, newStudentCount);

    // Lưu danh sách sinh viên vào file
    saveToFile(students, studentCount, "students.txt");

    return 0;
}


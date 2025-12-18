#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

int main() {
    // Khởi tạo sẵn 3 sinh viên
    struct Student students[3] = {
        {1, "Nguyen Van A", 20, 8.5},
        {2, "Tran Thi B", 21, 9.0},
        {3, "Le Van C", 19, 7.8}
    };

    int studentCount = 3;

    // In danh sách sinh viên dưới dạng bảng
    printf("\n+--------+------------------+------+-------+\n");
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

    return 0;
}


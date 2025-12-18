#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

/**
 * Hàm tính GPA trung bình của lớp
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param studentCount Số lượng sinh viên trong danh sách
 * @return GPA trung bình của lớp. Trả về 0.0 nếu danh sách rỗng (studentCount = 0)
 * 
 * Hàm này tính tổng tất cả các GPA của sinh viên trong danh sách và chia cho
 * số lượng sinh viên để có được GPA trung bình. Nếu danh sách rỗng, hàm sẽ
 * trả về 0.0 để tránh chia cho 0.
 */
double calculateAverageGPA(struct Student students[], int studentCount) {
    if (studentCount == 0) {
        return 0.0; // Tránh chia cho 0
    }
    
    double sum = 0.0;
    for (int i = 0; i < studentCount; i++) {
        sum += students[i].gpa;
    }
    
    return sum / studentCount;
}

int main() {
    // Khởi tạo 10 sinh viên giả lập với GPA khác nhau
    struct Student students[10] = {
        {1, "Nguyen Van A", 20, 7.0},
        {2, "Tran Thi B", 21, 7.5},
        {3, "Le Van C", 19, 8.0},
        {4, "Pham Thi D", 20, 8.0},
        {5, "Hoang Van E", 21, 8.5},
        {6, "Vu Thi F", 20, 8.5},
        {7, "Do Van G", 19, 8.5},
        {8, "Nguyen Thi H", 21, 8.5},
        {9, "Tran Van I", 20, 9.0},
        {10, "Le Thi K", 19, 9.0}
    };
    
    // Tổng GPA: 7.0 + 7.5 + 8.0 + 8.0 + 8.5 + 8.5 + 8.5 + 8.5 + 9.0 + 9.0 = 82.5
    // GPA trung bình: 82.5 / 10 = 8.25
    
    int studentCount = 10;
    
    // Tính GPA trung bình
    double averageGPA = calculateAverageGPA(students, studentCount);
    
    // In kết quả
    printf("GPA trung binh cua lop la: %.2f\n", averageGPA);
    
    return 0;
}


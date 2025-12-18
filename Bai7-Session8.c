#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

/**
 * Hàm sắp xếp danh sách sinh viên theo GPA giảm dần (từ cao xuống thấp)
 * Sử dụng thuật toán Bubble Sort
 * 
 * @param students Mảng chứa danh sách sinh viên cần sắp xếp
 * @param studentCount Số lượng sinh viên trong danh sách
 * 
 * Logic thuật toán Bubble Sort:
 * 1. Duyệt qua mảng nhiều lần (n-1 lần cho n phần tử)
 * 2. Trong mỗi lần duyệt, so sánh từng cặp phần tử liền kề
 * 3. Nếu phần tử trước có GPA nhỏ hơn phần tử sau, đổi chỗ chúng
 * 4. Sau mỗi lần duyệt, phần tử có GPA thấp nhất sẽ "nổi" lên cuối mảng
 * 5. Tiếp tục cho đến khi toàn bộ mảng được sắp xếp
 * 
 * Độ phức tạp: O(n²) trong trường hợp xấu nhất
 * 
 * Ví dụ với 3 sinh viên:
 * Lần 1: [8.0, 9.0, 7.5] -> [9.0, 8.0, 7.5] -> [9.0, 8.0, 7.5]
 * Lần 2: [9.0, 8.0, 7.5] -> [9.0, 8.0, 7.5] (đã sắp xếp)
 */
void sortStudentsByGPADescending(struct Student students[], int studentCount) {
    if (studentCount <= 1) {
        return; // Không cần sắp xếp nếu có 0 hoặc 1 phần tử
    }
    
    // Bubble Sort: Duyệt qua mảng n-1 lần
    for (int i = 0; i < studentCount - 1; i++) {
        // Duyệt qua các cặp phần tử liền kề
        for (int j = 0; j < studentCount - i - 1; j++) {
            // So sánh GPA: nếu GPA phần tử trước < GPA phần tử sau thì đổi chỗ
            if (students[j].gpa < students[j + 1].gpa) {
                // Đổi chỗ hai sinh viên
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

int main() {
    // Khởi tạo danh sách sinh viên (GPA ngẫu nhiên/thứ tự ban đầu)
    struct Student students[3] = {
        {1, "An", 20, 8.0},
        {2, "Binh", 21, 7.5},
        {3, "Chi", 19, 9.0}
    };
    
    int studentCount = 3;
    
    // Sắp xếp danh sách theo GPA giảm dần
    sortStudentsByGPADescending(students, studentCount);
    
    // In danh sách sau khi sắp xếp
    printf("Danh sach sau khi sap xep:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%d %s %d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    
    return 0;
}


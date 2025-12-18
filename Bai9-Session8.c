#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

#define MAX_STUDENTS 100

/**
 * Hàm thêm sinh viên mới vào danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên hiện tại
 * @param studentCount Con trỏ đến biến số lượng sinh viên hiện tại (sẽ được cập nhật sau khi thêm)
 * @param maxCount Số lượng tối đa sinh viên có thể lưu trong mảng
 * @param newId ID của sinh viên mới cần thêm
 * @param newName Tên của sinh viên mới
 * @param newAge Tuổi của sinh viên mới
 * @param newGpa GPA của sinh viên mới
 * @return 1 nếu thêm thành công, 0 nếu thất bại (trùng ID hoặc mảng đầy)
 * 
 * Logic hoạt động:
 * 1. Kiểm tra xem mảng đã đầy chưa (studentCount >= maxCount)
 * 2. Kiểm tra ID có trùng với sinh viên nào trong danh sách không
 * 3. Nếu không trùng và mảng chưa đầy, thêm sinh viên mới vào cuối danh sách
 * 4. Tăng studentCount lên 1
 * 5. Trả về 1 nếu thành công, 0 nếu thất bại
 * 
 * Ví dụ:
 * - Thêm sinh viên ID=4 vào danh sách có 3 sinh viên (ID=1,2,3) → thành công
 * - Thêm sinh viên ID=2 vào danh sách đã có ID=2 → thất bại (trùng ID)
 */
int addStudent(struct Student students[], int *studentCount, int maxCount, 
               int newId, const char* newName, int newAge, double newGpa) {
    // Kiểm tra mảng đã đầy chưa
    if (*studentCount >= maxCount) {
        printf("Loi: Danh sach da day! Khong the them sinh vien moi.\n");
        return 0; // Thất bại: mảng đầy
    }
    
    // Kiểm tra ID có trùng không
    for (int i = 0; i < *studentCount; i++) {
        if (students[i].id == newId) {
            printf("Loi: ID %d da ton tai! Khong the them sinh vien trung ID.\n", newId);
            return 0; // Thất bại: trùng ID
        }
    }
    
    // Thêm sinh viên mới vào cuối danh sách
    students[*studentCount].id = newId;
    strcpy(students[*studentCount].name, newName);
    students[*studentCount].age = newAge;
    students[*studentCount].gpa = newGpa;
    
    // Tăng số lượng sinh viên
    (*studentCount)++;
    
    printf("Da them sinh vien thanh cong: ID=%d, Name=%s\n", newId, newName);
    return 1; // Thành công
}

/**
 * Hàm xóa sinh viên theo ID khỏi danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param studentCount Con trỏ đến biến số lượng sinh viên hiện tại (sẽ được giảm sau khi xóa)
 * @param deleteId ID của sinh viên cần xóa
 * @return 1 nếu xóa thành công, 0 nếu không tìm thấy sinh viên với ID đó
 * 
 * Logic hoạt động:
 * 1. Tìm vị trí của sinh viên có ID trùng với deleteId trong danh sách
 * 2. Nếu không tìm thấy (duyệt hết danh sách), trả về 0
 * 3. Nếu tìm thấy, dịch tất cả các sinh viên phía sau lên phía trước 1 vị trí
 * 4. Giảm studentCount xuống 1
 * 5. Trả về 1 nếu thành công, 0 nếu thất bại
 * 
 * Ví dụ:
 * - Xóa sinh viên ID=2 trong danh sách [ID=1, ID=2, ID=3] → [ID=1, ID=3] → thành công
 * - Xóa sinh viên ID=5 trong danh sách không có ID=5 → thất bại (không tồn tại)
 */
int deleteStudentById(struct Student students[], int *studentCount, int deleteId) {
    // Tìm vị trí của sinh viên cần xóa
    int foundIndex = -1;
    for (int i = 0; i < *studentCount; i++) {
        if (students[i].id == deleteId) {
            foundIndex = i;
            break; // Tìm thấy, dừng lại
        }
    }
    
    // Kiểm tra có tìm thấy không
    if (foundIndex == -1) {
        printf("Loi: Khong tim thay sinh vien voi ID %d! Khong the xoa.\n", deleteId);
        return 0; // Thất bại: không tìm thấy
    }
    
    // Dịch tất cả các sinh viên phía sau lên phía trước 1 vị trí
    // Để ghi đè lên sinh viên cần xóa
    for (int i = foundIndex; i < *studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Giảm số lượng sinh viên
    (*studentCount)--;
    
    printf("Da xoa sinh vien voi ID %d thanh cong.\n", deleteId);
    return 1; // Thành công
}

int main() {
    struct Student students[MAX_STUDENTS];
    int studentCount = 0;
    
    // Khởi tạo dữ liệu ban đầu: 3 sinh viên
    students[0] = (struct Student){1, "An", 20, 8.0};
    students[1] = (struct Student){2, "Binh", 21, 7.5};
    students[2] = (struct Student){3, "Chi", 19, 9.0};
    studentCount = 3;
    
    // Thêm sinh viên mới
    printf("Them: ");
    int newId, newAge;
    char newName[50];
    double newGpa;
    scanf("%d %s %d %lf", &newId, newName, &newAge, &newGpa);
    addStudent(students, &studentCount, MAX_STUDENTS, newId, newName, newAge, newGpa);
    
    // Xóa sinh viên theo ID
    printf("\nXoa: ");
    int deleteId;
    scanf("%d", &deleteId);
    deleteStudentById(students, &studentCount, deleteId);
    
    // In danh sách sau khi chỉnh sửa
    printf("\nDanh sach sau khi chinh sua:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%d %s %d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    
    return 0;
}


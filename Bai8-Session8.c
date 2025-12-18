#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

/**
 * Hàm đọc danh sách sinh viên từ file
 * Bước 1: Mở file với tên file do người dùng nhập vào
 * Bước 2: Kiểm tra file có mở thành công không, nếu không thì báo lỗi và trả về 0
 * Bước 3: Đọc từng dòng trong file, bỏ qua các dòng trống và header/footer
 * Bước 4: Parse dữ liệu từ mỗi dòng thành các trường: ID, Name, Age, GPA
 * Bước 5: Lưu thông tin vào mảng students và tăng biến đếm
 * Bước 6: Đóng file sau khi đọc xong
 * Bước 7: Trả về số lượng sinh viên đã đọc được
 * 
 * @param students Mảng chứa danh sách sinh viên đọc từ file
 * @param maxCount Số lượng tối đa sinh viên có thể đọc
 * @param filename Tên file cần đọc (ví dụ: "classA.txt", "classB.txt")
 * @return Số lượng sinh viên đã đọc được từ file, 0 nếu không đọc được
 */
int loadFromFile(struct Student students[], int maxCount, const char* filename) {
    // Bước 1: Mở file ở chế độ đọc (read mode)
    FILE *file = fopen(filename, "r");
    
    // Bước 2: Kiểm tra file có mở thành công không
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de doc!\n", filename);
        printf("Vui long kiem tra ten file co dung khong.\n");
        return 0; // Trả về 0 nếu không mở được file
    }

    int count = 0; // Biến đếm số lượng sinh viên đã đọc
    char line[200]; // Buffer để đọc từng dòng trong file
    
    // Bước 3: Đọc từng dòng trong file cho đến khi hết file hoặc đạt maxCount
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        // Bước 3a: Bỏ qua dòng trống hoặc dòng chỉ có khoảng trắng
        int len = strlen(line);
        if (len <= 1) continue;
        
        // Bước 3b: Bỏ qua các dòng header/footer của bảng (bắt đầu bằng + hoặc |)
        // Đây là để xử lý trường hợp file có định dạng bảng
        if (line[0] == '+' || (line[0] == '|' && strstr(line, "ID") != NULL)) {
            continue; // Bỏ qua dòng này và đọc dòng tiếp theo
        }
        
        // Bước 4: Khai báo các biến để lưu dữ liệu parse được
        int id;
        char name[50];
        int age;
        double gpa;
        
        // Bước 4a: Thử đọc từ định dạng bảng: | ID | Name | Age | GPA |
        if (sscanf(line, "| %d | %49s | %d | %lf |", &id, name, &age, &gpa) == 4) {
            // Parse thành công từ định dạng bảng
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++; // Tăng biến đếm sau khi đọc thành công một sinh viên
        }
        // Bước 4b: Nếu không phải định dạng bảng, thử đọc định dạng đơn giản: ID Name Age GPA
        else if (sscanf(line, "%d %49s %d %lf", &id, name, &age, &gpa) == 4) {
            // Parse thành công từ định dạng đơn giản
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++; // Tăng biến đếm sau khi đọc thành công một sinh viên
        }
        // Nếu không parse được cả hai định dạng, bỏ qua dòng đó
    }

    // Bước 6: Đóng file sau khi đọc xong để giải phóng tài nguyên
    fclose(file);
    
    // Bước 7: Trả về số lượng sinh viên đã đọc được
    return count;
}

int main() {
    struct Student students[100]; // Mảng chứa sinh viên đọc từ file
    int studentCount;
    char filename[100]; // Mảng ký tự để lưu tên file do người dùng nhập
    
    // Bước 1: Yêu cầu người dùng nhập tên file
    printf("Nhap ten file: ");
    
    // Bước 2: Đọc tên file từ bàn phím (tối đa 99 ký tự)
    // Sử dụng fgets để đọc cả dòng, sau đó xóa ký tự xuống dòng nếu có
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0'; // Xóa ký tự xuống dòng cuối cùng
    
    // Bước 3: Đọc danh sách sinh viên từ file với tên file vừa nhập
    studentCount = loadFromFile(students, 100, filename);

    // Bước 4: Kiểm tra xem có đọc được dữ liệu không
    if (studentCount == 0) {
        printf("Khong co du lieu trong file %s hoac file khong ton tai!\n", filename);
        return 1; // Thoát chương trình với mã lỗi 1
    }

    // Bước 5: Xác định tên lớp từ tên file (ví dụ: classA.txt -> "A")
    // Tìm vị trí chữ cái đầu tiên trong tên file để xác định lớp
    char className = '?'; // Mặc định là '?' nếu không xác định được
    for (int i = 0; filename[i] != '\0'; i++) {
        if (filename[i] >= 'A' && filename[i] <= 'Z') {
            className = filename[i];
            break;
        }
    }
    
    // Bước 6: In header với tên lớp
    printf("\nDanh sach sinh vien lop %c:\n", className);
    
    // Bước 7: In danh sách sinh viên đã đọc từ file
    // Duyệt qua tất cả các sinh viên trong mảng và in thông tin của từng người
    for (int i = 0; i < studentCount; i++) {
        printf("%d %s %d %.1f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}


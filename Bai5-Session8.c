#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

// Hàm đọc danh sách sinh viên từ file
int loadFromFile(struct Student students[], int maxCount, const char* filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Loi: Khong the mo file %s de doc!\n", filename);
        return 0;
    }

    int count = 0;
    char line[200];
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        // Bỏ qua dòng trống hoặc dòng chỉ có khoảng trắng
        int len = strlen(line);
        if (len <= 1) continue;
        
        // Bỏ qua các dòng header/footer của bảng (bắt đầu bằng + hoặc |)
        if (line[0] == '+' || (line[0] == '|' && strstr(line, "ID") != NULL)) {
            continue;
        }
        
        int id;
        char name[50];
        int age;
        double gpa;
        
        // Thử đọc từ định dạng bảng: | ID | Name | Age | GPA |
        if (sscanf(line, "| %d | %49s | %d | %lf |", &id, name, &age, &gpa) == 4) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
        // Nếu không phải định dạng bảng, thử đọc định dạng đơn giản: ID Name Age GPA
        else if (sscanf(line, "%d %49s %d %lf", &id, name, &age, &gpa) == 4) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(file);
    return count;
}

/**
 * Hàm nhập ID cần tìm từ bàn phím
 * 
 * @return ID được nhập từ người dùng (có thể là số nguyên dương hoặc âm)
 */
int inputSearchId() {
    int id;
    printf("Nhap ID can tim: ");
    scanf("%d", &id);
    return id;
}

/**
 * Hàm tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param studentCount Số lượng sinh viên trong danh sách
 * @param searchId ID cần tìm kiếm
 * @return Chỉ số của sinh viên trong mảng nếu tìm thấy, -1 nếu không tìm thấy
 * 
 * Hàm này duyệt qua toàn bộ danh sách sinh viên và so sánh ID của từng sinh viên
 * với ID cần tìm. Trả về vị trí đầu tiên tìm thấy trong mảng, hoặc -1 nếu không
 * tìm thấy sinh viên nào có ID trùng khớp.
 */
int searchStudentById(struct Student students[], int studentCount, int searchId) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == searchId) {
            return i; // Tìm thấy, trả về chỉ số trong mảng
        }
    }
    return -1; // Không tìm thấy
}

int main() {
    struct Student students[100]; // Mảng chứa sinh viên đọc từ file
    int studentCount;

    // Đọc danh sách sinh viên từ file
    studentCount = loadFromFile(students, 100, "students.txt");

    if (studentCount == 0) {
        printf("Khong co du lieu trong file students.txt hoac file khong ton tai!\n");
        return 1;
    }

    // Nhập ID cần tìm
    int searchId = inputSearchId();

    // Tìm kiếm sinh viên theo ID
    int foundIndex = searchStudentById(students, studentCount, searchId);

    // In kết quả tìm kiếm
    printf("\nKet qua tim kiem:\n");
    if (foundIndex != -1) {
        printf("ID: %d, Name: %s, Age: %d, GPA: %.1f\n",
               students[foundIndex].id,
               students[foundIndex].name,
               students[foundIndex].age,
               students[foundIndex].gpa);
    } else {
        printf("Khong tim thay\n");
    }

    return 0;
}


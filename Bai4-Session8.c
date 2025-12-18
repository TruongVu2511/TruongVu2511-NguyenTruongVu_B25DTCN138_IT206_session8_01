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

int main() {
    struct Student students[100]; // Mảng chứa sinh viên đọc từ file
    int studentCount;

    // Đọc danh sách sinh viên từ file
    studentCount = loadFromFile(students, 100, "students.txt");

    if (studentCount == 0) {
        printf("Khong co du lieu trong file students.txt hoac file khong ton tai!\n");
        return 1;
    }

    // In danh sách đọc từ file
    printf("Danh sach doc tu file:\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }

    return 0;
}


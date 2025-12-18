#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    int age;
    double gpa;
};

#define MAX_STUDENTS 100

// Biến toàn cục để lưu danh sách sinh viên
struct Student students[MAX_STUDENTS];
int studentCount = 0;

/**
 * Chức năng 1: Nhập sinh viên từ bàn phím
 * 
 * Cho phép người dùng nhập thông tin sinh viên mới từ bàn phím.
 * Kiểm tra trùng ID trước khi thêm vào danh sách.
 * 
 * Luồng xử lý:
 * 1. Yêu cầu nhập ID, tên, tuổi, GPA
 * 2. Kiểm tra ID có trùng không
 * 3. Nếu không trùng, thêm vào danh sách
 * 4. Tăng số lượng sinh viên
 */
void inputStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Danh sach da day! Khong the them sinh vien moi.\n");
        return;
    }
    
    printf("\n--- Nhap thong tin sinh vien moi ---\n");
    
    int id;
    char name[50];
    int age;
    double gpa;
    
    printf("Nhap ID: ");
    scanf("%d", &id);
    getchar();
    
    // Kiểm tra trùng ID
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            printf("Loi: ID %d da ton tai!\n", id);
            return;
        }
    }
    
    printf("Nhap ten: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    
    printf("Nhap tuoi: ");
    scanf("%d", &age);
    getchar();
    
    printf("Nhap GPA: ");
    scanf("%lf", &gpa);
    getchar();
    
    // Thêm sinh viên vào danh sách
    students[studentCount].id = id;
    strcpy(students[studentCount].name, name);
    students[studentCount].age = age;
    students[studentCount].gpa = gpa;
    studentCount++;
    
    printf("Da them sinh vien thanh cong!\n");
}

/**
 * Chức năng 2: In danh sách sinh viên ra màn hình
 * 
 * Hiển thị toàn bộ danh sách sinh viên hiện có dưới dạng bảng.
 * Nếu danh sách rỗng, thông báo cho người dùng.
 * 
 * Luồng xử lý:
 * 1. Kiểm tra danh sách có rỗng không
 * 2. In header của bảng
 * 3. Duyệt qua tất cả sinh viên và in thông tin
 * 4. In footer của bảng
 */
void displayStudents() {
    if (studentCount == 0) {
        printf("\nDanh sach sinh vien trong!\n");
        return;
    }
    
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
    printf("Tong so: %d sinh vien\n", studentCount);
}

/**
 * Chức năng 3: Ghi danh sách sinh viên vào file
 * 
 * Lưu toàn bộ danh sách sinh viên vào file với tên do người dùng nhập.
 * Hỗ trợ định dạng bảng để dễ đọc.
 * 
 * Luồng xử lý:
 * 1. Yêu cầu nhập tên file
 * 2. Mở file ở chế độ ghi
 * 3. Ghi header và dữ liệu vào file
 * 4. Đóng file và thông báo thành công
 */
void saveToFile() {
    if (studentCount == 0) {
        printf("Danh sach trong! Khong co gi de luu.\n");
        return;
    }
    
    char filename[100];
    printf("\nNhap ten file de luu (vd: students.txt): ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Loi: Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi header
    fprintf(file, "+--------+------------------+------+-------+\n");
    fprintf(file, "|   ID   |      Ten         | Tuoi |  GPA  |\n");
    fprintf(file, "+--------+------------------+------+-------+\n");
    
    // Ghi dữ liệu
    for (int i = 0; i < studentCount; i++) {
        fprintf(file, "| %-6d | %-16s | %-4d | %-5.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    fprintf(file, "+--------+------------------+------+-------+\n");
    fprintf(file, "Tong so: %d sinh vien\n", studentCount);
    
    fclose(file);
    printf("Da luu danh sach vao file %s thanh cong!\n", filename);
}

/**
 * Chức năng 4: Đọc danh sách sinh viên từ file
 * 
 * Đọc dữ liệu sinh viên từ file và thêm vào danh sách hiện tại.
 * Hỗ trợ nhiều định dạng file (bảng hoặc đơn giản).
 * 
 * Luồng xử lý:
 * 1. Yêu cầu nhập tên file
 * 2. Mở file ở chế độ đọc
 * 3. Đọc từng dòng và parse dữ liệu
 * 4. Thêm vào danh sách (kiểm tra trùng ID)
 * 5. Đóng file và thông báo số lượng đọc được
 */
void loadFromFile() {
    char filename[100];
    printf("\nNhap ten file de doc (vd: students.txt): ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s!\n", filename);
        return;
    }
    
    char line[200];
    int count = 0;
    
    while (fgets(line, sizeof(line), file) != NULL && studentCount < MAX_STUDENTS) {
        int len = strlen(line);
        if (len <= 1) continue;
        
        if (line[0] == '+' || (line[0] == '|' && strstr(line, "ID") != NULL)) {
            continue;
        }
        
        int id;
        char name[50];
        int age;
        double gpa;
        
        // Thử đọc định dạng bảng
        if (sscanf(line, "| %d | %49s | %d | %lf |", &id, name, &age, &gpa) == 4) {
            // Kiểm tra trùng ID
            int exists = 0;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].id == id) {
                    exists = 1;
                    break;
                }
            }
            if (!exists) {
                students[studentCount].id = id;
                strcpy(students[studentCount].name, name);
                students[studentCount].age = age;
                students[studentCount].gpa = gpa;
                studentCount++;
                count++;
            }
        }
        // Thử đọc định dạng đơn giản
        else if (sscanf(line, "%d %49s %d %lf", &id, name, &age, &gpa) == 4) {
            // Kiểm tra trùng ID
            int exists = 0;
            for (int i = 0; i < studentCount; i++) {
                if (students[i].id == id) {
                    exists = 1;
                    break;
                }
            }
            if (!exists) {
                students[studentCount].id = id;
                strcpy(students[studentCount].name, name);
                students[studentCount].age = age;
                students[studentCount].gpa = gpa;
                studentCount++;
                count++;
            }
        }
    }
    
    fclose(file);
    printf("Da doc duoc %d sinh vien tu file %s.\n", count, filename);
}

/**
 * Chức năng 5: Tìm kiếm sinh viên theo ID
 * 
 * Cho phép người dùng nhập ID và tìm kiếm sinh viên tương ứng.
 * Hiển thị thông tin đầy đủ nếu tìm thấy, ngược lại báo không tìm thấy.
 * 
 * Luồng xử lý:
 * 1. Yêu cầu nhập ID cần tìm
 * 2. Duyệt qua danh sách để tìm ID trùng khớp
 * 3. Nếu tìm thấy, in thông tin sinh viên
 * 4. Nếu không tìm thấy, thông báo lỗi
 */
void searchStudent() {
    if (studentCount == 0) {
        printf("Danh sach trong! Khong co gi de tim kiem.\n");
        return;
    }
    
    int searchId;
    printf("\nNhap ID can tim: ");
    scanf("%d", &searchId);
    getchar();
    
    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == searchId) {
            printf("\nKet qua tim kiem:\n");
            printf("ID: %d, Name: %s, Age: %d, GPA: %.2f\n",
                   students[i].id,
                   students[i].name,
                   students[i].age,
                   students[i].gpa);
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Khong tim thay sinh vien voi ID %d.\n", searchId);
    }
}

/**
 * Chức năng 6: Sắp xếp danh sách sinh viên theo GPA giảm dần
 * 
 * Sử dụng thuật toán Bubble Sort để sắp xếp danh sách.
 * Sau khi sắp xếp, tự động hiển thị danh sách mới.
 * 
 * Luồng xử lý:
 * 1. Kiểm tra danh sách có rỗng không
 * 2. Áp dụng Bubble Sort để sắp xếp theo GPA giảm dần
 * 3. Hiển thị danh sách sau khi sắp xếp
 */
void sortStudents() {
    if (studentCount == 0) {
        printf("Danh sach trong! Khong co gi de sap xep.\n");
        return;
    }
    
    // Bubble Sort
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            if (students[j].gpa < students[j + 1].gpa) {
                struct Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    
    printf("Da sap xep danh sach theo GPA giam dan.\n");
    displayStudents(); // Hiển thị danh sách sau khi sắp xếp
}

/**
 * Chức năng 7: Thêm sinh viên mới vào danh sách
 * 
 * Tương tự chức năng 1, nhưng được tách riêng để dễ quản lý.
 * Kiểm tra trùng ID và mảng đầy trước khi thêm.
 * 
 * Luồng xử lý:
 * 1. Kiểm tra mảng có đầy không
 * 2. Nhập thông tin sinh viên
 * 3. Kiểm tra trùng ID
 * 4. Thêm vào danh sách nếu hợp lệ
 */
void addStudent() {
    inputStudent(); // Sử dụng lại hàm nhập sinh viên
}

/**
 * Chức năng 8: Xóa sinh viên theo ID
 * 
 * Cho phép người dùng nhập ID và xóa sinh viên tương ứng khỏi danh sách.
 * Dịch các phần tử phía sau lên để lấp chỗ trống.
 * 
 * Luồng xử lý:
 * 1. Yêu cầu nhập ID cần xóa
 * 2. Tìm vị trí sinh viên có ID trùng khớp
 * 3. Nếu tìm thấy, dịch các phần tử phía sau lên
 * 4. Giảm số lượng sinh viên
 * 5. Nếu không tìm thấy, thông báo lỗi
 */
void deleteStudent() {
    if (studentCount == 0) {
        printf("Danh sach trong! Khong co gi de xoa.\n");
        return;
    }
    
    int deleteId;
    printf("\nNhap ID sinh vien can xoa: ");
    scanf("%d", &deleteId);
    getchar();
    
    int foundIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == deleteId) {
            foundIndex = i;
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("Khong tim thay sinh vien voi ID %d.\n", deleteId);
        return;
    }
    
    // Dịch các phần tử phía sau lên
    for (int i = foundIndex; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    
    studentCount--;
    printf("Da xoa sinh vien voi ID %d thanh cong.\n", deleteId);
}

/**
 * Hàm hiển thị menu chính
 * 
 * In ra màn hình menu với tất cả các chức năng có sẵn.
 * Menu được format đẹp với đường viền.
 */
void displayMenu() {
    printf("\n===== Student Manager =====\n");
    printf("1. Nhap sinh vien\n");
    printf("2. In danh sach\n");
    printf("3. Ghi file\n");
    printf("4. Doc file\n");
    printf("5. Tim kiem\n");
    printf("6. Sap xep\n");
    printf("7. Them sinh vien\n");
    printf("8. Xoa sinh vien\n");
    printf("0. Thoat\n");
    printf("===========================\n");
    printf("Chon chuc nang: ");
}

/**
 * Hàm khởi tạo dữ liệu mẫu (10 sinh viên giả lập)
 * 
 * Tạo sẵn 10 sinh viên với thông tin đa dạng để test các chức năng.
 * Được gọi một lần khi chương trình khởi động.
 */
void initSampleData() {
    struct Student sample[] = {
        {1, "Nguyen Van A", 20, 8.5},
        {2, "Tran Thi B", 21, 9.0},
        {3, "Le Van C", 19, 7.8},
        {4, "Pham Thi D", 20, 8.2},
        {5, "Hoang Van E", 21, 7.5},
        {6, "Vu Thi F", 20, 9.2},
        {7, "Do Van G", 19, 8.0},
        {8, "Nguyen Thi H", 21, 7.0},
        {9, "Tran Van I", 20, 8.8},
        {10, "Le Thi K", 19, 9.5}
    };
    
    for (int i = 0; i < 10; i++) {
        students[i] = sample[i];
    }
    studentCount = 10;
    
    printf("Da khoi tao 10 sinh vien mau de test.\n");
}

/**
 * Hàm main - Luồng chạy chính của chương trình
 * 
 * LUỒNG CHẠY CHƯƠNG TRÌNH:
 * 
 * Bước 1: Khởi tạo dữ liệu mẫu (10 sinh viên)
 * Bước 2: Vào vòng lặp menu chính
 *   - Hiển thị menu
 *   - Đọc lựa chọn từ người dùng
 *   - Xử lý lựa chọn:
 *     * 1: Gọi hàm inputStudent() - Nhập sinh viên mới
 *     * 2: Gọi hàm displayStudents() - In danh sách
 *     * 3: Gọi hàm saveToFile() - Lưu vào file
 *     * 4: Gọi hàm loadFromFile() - Đọc từ file
 *     * 5: Gọi hàm searchStudent() - Tìm kiếm theo ID
 *     * 6: Gọi hàm sortStudents() - Sắp xếp theo GPA
 *     * 7: Gọi hàm addStudent() - Thêm sinh viên
 *     * 8: Gọi hàm deleteStudent() - Xóa sinh viên
 *     * 0: Thoát khỏi vòng lặp và kết thúc chương trình
 *   - Lặp lại cho đến khi chọn 0
 * Bước 3: Kết thúc chương trình
 * 
 * Đặc điểm:
 * - Menu lặp lại liên tục cho đến khi người dùng chọn thoát
 * - Mỗi chức năng độc lập, có thể gọi bất kỳ lúc nào
 * - Dữ liệu được lưu trong biến toàn cục, giữ nguyên giữa các lần gọi
 */
int main() {
    // Khởi tạo dữ liệu mẫu
    initSampleData();
    
    int choice;
    
    // Vòng lặp menu chính
    do {
        displayMenu(); // Hiển thị menu
        scanf("%d", &choice); // Đọc lựa chọn
        getchar(); // Xóa ký tự xuống dòng
        
        // Xử lý lựa chọn
        switch (choice) {
            case 1:
                inputStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                saveToFile();
                break;
            case 4:
                loadFromFile();
                break;
            case 5:
                searchStudent();
                break;
            case 6:
                sortStudents();
                break;
            case 7:
                addStudent();
                break;
            case 8:
                deleteStudent();
                break;
            case 0:
                printf("\nCam on ban da su dung chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le! Vui long chon lai.\n");
        }
        
        // Tạm dừng để người dùng xem kết quả
        if (choice != 0) {
            printf("\nNhan Enter de tiep tuc...");
            getchar();
        }
        
    } while (choice != 0); // Lặp lại cho đến khi chọn 0
    
    return 0;
}


#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

/*
  BÀI 8: ĐỌC DỮ LIỆU NHIỀU LỚP TỪ NHIỀU FILE

  - Mỗi lớp là một file riêng: classA.txt, classB.txt, classC.txt...
  - Người dùng nhập tên file -> chương trình mở file và đọc dữ liệu.
  - File dữ liệu theo định dạng 1 dòng / 1 học sinh:
      <student_id>|<full_name>|<gender>|<birth_year>|<math>|<literature>|<english>

  Gợi ý:
  - Có thể nhập: classA.txt hoặc e:\Bai Tap\classA.txt
  - Các dòng bắt đầu bằng '#' là comment, chương trình sẽ bỏ qua.
*/

// Cấu trúc lưu thông tin 1 học sinh
struct Student {
    string id;
    string fullName;
    string gender; // "M" hoặc "F" (hoặc chuỗi khác nếu bạn muốn)
    int birthYear{};
    double math{};
    double literature{};
    double english{};

    // Tính điểm trung bình 3 môn (có thể sửa công thức nếu đề bài yêu cầu khác)
    double avg() const {
        return (math + literature + english) / 3.0;
    }
};

// Hàm tiện ích: tách 1 dòng theo ký tự phân cách '|'
static vector<string> splitByPipe(const string& line) {
    vector<string> parts;

    // Dùng stringstream để đọc từng token phân tách bởi '|'
    string token;
    stringstream ss(line);
    while (getline(ss, token, '|')) {
        parts.push_back(token);
    }

    return parts;
}

/*
  Parse 1 dòng dữ liệu thành Student.

  - Trả về true nếu parse thành công.
  - Trả về false nếu dòng bị lỗi định dạng / thiếu cột / chuyển kiểu thất bại.

  Lý do tách parse riêng:
  - Đọc file: lấy được từng dòng
  - Parse: kiểm tra định dạng, chuyển string -> số
  - Nếu lỗi: có thể báo dòng nào lỗi mà không làm crash chương trình
*/
static bool parseStudentLine(const string& line, Student& outStudent) {
    // 1) Tách dòng thành các cột
    const vector<string> cols = splitByPipe(line);

    // 2) Kiểm tra đủ 7 cột theo format đã định nghĩa
    if (cols.size() != 7) {
        return false;
    }

    // 3) Gán các cột dạng chuỗi
    outStudent.id = cols[0];
    outStudent.fullName = cols[1];
    outStudent.gender = cols[2];

    // 4) Chuyển các cột số (năm sinh, điểm) từ string sang int/double
    //    Dùng stoi/stod và try/catch để tránh chương trình bị lỗi khi dữ liệu xấu.
    try {
        outStudent.birthYear = stoi(cols[3]);
        outStudent.math = stod(cols[4]);
        outStudent.literature = stod(cols[5]);
        outStudent.english = stod(cols[6]);
    } catch (...) {
        return false;
    }

    return true;
}

/*
  Đọc danh sách học sinh từ file.

  Các bước xử lý file (comment chi tiết theo yêu cầu):
  - B1: Mở file bằng ifstream
  - B2: Nếu mở thất bại -> trả về false
  - B3: Duyệt từng dòng bằng getline
  - B4: Bỏ qua dòng rỗng và dòng comment (#...)
  - B5: Parse dòng thành Student; nếu lỗi thì ghi nhận dòng lỗi
  - B6: Đưa Student hợp lệ vào vector
*/
static bool readStudentsFromFile(const string& filename, vector<Student>& outStudents) {
    outStudents.clear();

    // B1: Mở file
    ifstream fin(filename);

    // B2: Kiểm tra mở file thành công hay không
    if (!fin.is_open()) {
        return false;
    }

    // B3: Đọc từng dòng
    string line;
    int lineNo = 0;

    while (getline(fin, line)) {
        lineNo++;

        // B4: Bỏ qua dòng rỗng
        if (line.empty()) {
            continue;
        }

        // B4 (tiếp): Bỏ qua dòng comment bắt đầu bằng '#'
        //            (Nếu bạn muốn bỏ qua cả dòng có khoảng trắng trước '#', có thể trim rồi kiểm tra)
        if (!line.empty() && line[0] == '#') {
            continue;
        }

        // B5: Parse
        Student st;
        if (!parseStudentLine(line, st)) {
            // Với bài học, ta in cảnh báo để biết dòng nào bị sai.
            // (Vẫn tiếp tục đọc dòng sau thay vì dừng chương trình)
            cerr << "[WARN] Line " << lineNo << " in file '" << filename
                 << "' has invalid format: " << line << "\n";
            continue;
        }

        // B6: Lưu vào danh sách
        outStudents.push_back(st);
    }

    // Đóng file tự động khi ifstream ra khỏi scope
    return true;
}

// In danh sách học sinh dạng bảng
static void printStudentsTable(const vector<Student>& students) {
    // Header
    cout << left << setw(8) << "ID"
         << left << setw(22) << "Full name"
         << left << setw(8) << "Gender"
         << right << setw(10) << "Year"
         << right << setw(8) << "Math"
         << right << setw(8) << "Lit"
         << right << setw(8) << "Eng"
         << right << setw(8) << "Avg" << "\n";

    cout << string(80, '-') << "\n";

    // Rows
    cout << fixed << setprecision(2);
    for (const auto& s : students) {
        cout << left << setw(8) << s.id
             << left << setw(22) << s.fullName
             << left << setw(8) << s.gender
             << right << setw(10) << s.birthYear
             << right << setw(8) << s.math
             << right << setw(8) << s.literature
             << right << setw(8) << s.english
             << right << setw(8) << s.avg() << "\n";
    }
}

// Tính điểm trung bình của cả lớp (trung bình của avg từng học sinh)
static double classAverage(const vector<Student>& students) {
    if (students.empty()) return 0.0;

    double sum = 0.0;
    for (const auto& s : students) {
        sum += s.avg();
    }
    return sum / static_cast<double>(students.size());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Màn hình hướng dẫn ngắn
    cout << "Nhap ten file lop (VD: classA.txt / classB.txt / classC.txt): ";

    // Đọc cả dòng để hỗ trợ tên path có khoảng trắng (nếu có)
    string filename;
    getline(cin, filename);

    // Nếu người dùng lỡ bấm Enter (chuỗi rỗng), ta nhắc lại
    if (filename.empty()) {
        cout << "Ban chua nhap ten file. Ket thuc!\n";
        return 0;
    }

    // Đọc dữ liệu từ file
    vector<Student> students;
    if (!readStudentsFromFile(filename, students)) {
        cout << "Khong mo duoc file: '" << filename << "'\n";
        cout << "Goi y: thu nhap dung ten file (classA.txt) hoac duong dan day du.\n";
        return 0;
    }

    // Hiển thị kết quả
    cout << "\nDoc thanh cong " << students.size() << " hoc sinh tu file: " << filename << "\n\n";

    if (students.empty()) {
        cout << "File khong co du lieu hop le (hoac tat ca dong bi sai dinh dang).\n";
        return 0;
    }

    printStudentsTable(students);

    cout << "\nDiem trung binh ca lop: " << fixed << setprecision(2) << classAverage(students) << "\n";

    return 0;
}

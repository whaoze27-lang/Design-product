#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cctype>
#include <cstring>
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <limits>
#include <cstdlib>
#include <climits>  // 添加这个头文件以解决 INT_MIN/INT_MAX 问题

using namespace std;

// ===================== LANGUAGE SYSTEM =====================
enum Language { ENGLISH, CHINESE };

class LanguageManager {
private:
    static Language currentLanguage;
    static map<string, map<Language, string>> translations;

public:
    static void initialize() {
        // Menu translations
        translations["main_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "               STUDENT MANAGEMENT SYSTEM\n"
                     "===================================================================\n"
                     "1. Student Operations\n"
                     "2. Class Operations\n"
                     "3. Grade Operations\n"
                     "4. System Operations\n"
                     "5. View Statistics & Dashboard\n"
                     "6. Search Student (Global)\n"
                     "7. Export to CSV (Excel)\n"
                     "8. Language Settings\n"
                     "9. Exit\n"
                     "===================================================================\n"
                     "Enter your choice (1-9): "},
            {CHINESE, "===================================================================\n"
                     "               学生成绩管理系统\n"
                     "===================================================================\n"
                     "1. 学生操作\n"
                     "2. 班级操作\n"
                     "3. 年级操作\n"
                     "4. 系统操作\n"
                     "5. 查看统计与仪表盘\n"
                     "6. 搜索学生（全局）\n"
                     "7. 导出为CSV文件（Excel）\n"
                     "8. 语言设置\n"
                     "9. 退出\n"
                     "===================================================================\n"
                     "请输入选择 (1-9): "}
        };

        translations["student_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "                    STUDENT OPERATIONS\n"
                     "===================================================================\n"
                     "1. Add New Student\n"
                     "2. Update Student\n"
                     "3. View Student\n"
                     "4. Remove Student\n"
                     "5. Sort Students by Weighted Average\n"
                     "6. Back to Main Menu\n"
                     "===================================================================\n"
                     "Enter your choice (1-6): "},
            {CHINESE, "===================================================================\n"
                     "                    学生操作菜单\n"
                     "===================================================================\n"
                     "1. 添加新学生\n"
                     "2. 更新学生信息\n"
                     "3. 查看学生信息\n"
                     "4. 删除学生\n"
                     "5. 按加权平均分排序\n"
                     "6. 返回主菜单\n"
                     "===================================================================\n"
                     "请输入选择 (1-6): "}
        };

        translations["grade_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "                    GRADE OPERATIONS\n"
                     "===================================================================\n"
                     "1. Add New Grade\n"
                     "2. Remove Grade\n"
                     "3. View Grade Information\n"
                     "4. Back to Main Menu\n"
                     "===================================================================\n"
                     "Enter your choice (1-4): "},
            {CHINESE, "===================================================================\n"
                     "                    年级操作菜单\n"
                     "===================================================================\n"
                     "1. 添加新年级\n"
                     "2. 删除年级\n"
                     "3. 查看年级信息\n"
                     "4. 返回主菜单\n"
                     "===================================================================\n"
                     "请输入选择 (1-4): "}
        };

        translations["class_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "                    CLASS OPERATIONS\n"
                     "===================================================================\n"
                     "1. Add New Class\n"
                     "2. Remove Class\n"
                     "3. View Class Information\n"
                     "4. Back to Main Menu\n"
                     "===================================================================\n"
                     "Enter your choice (1-4): "},
            {CHINESE, "===================================================================\n"
                     "                    班级操作菜单\n"
                     "===================================================================\n"
                     "1. 添加新班级\n"
                     "2. 删除班级\n"
                     "3. 查看班级信息\n"
                     "4. 返回主菜单\n"
                     "===================================================================\n"
                     "请输入选择 (1-4): "}
        };

        translations["system_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "                    SYSTEM OPERATIONS\n"
                     "===================================================================\n"
                     "1. Graduate Students (Simulate Graduation)\n"
                     "2. Backup and Delete All Data\n"
                     "3. Restore from Backup\n"
                     "4. Manage Subject Weights\n"
                     "5. Back to Main Menu\n"
                     "===================================================================\n"
                     "Enter your choice (1-5): "},
            {CHINESE, "===================================================================\n"
                     "                    系统操作菜单\n"
                     "===================================================================\n"
                     "1. 模拟学生毕业\n"
                     "2. 备份并删除所有数据\n"
                     "3. 从备份恢复\n"
                     "4. 管理科目权重\n"
                     "5. 返回主菜单\n"
                     "===================================================================\n"
                     "请输入选择 (1-5): "}
        };

        translations["language_menu"] = {
            {ENGLISH, "===================================================================\n"
                     "                    LANGUAGE SETTINGS\n"
                     "===================================================================\n"
                     "1. English\n"
                     "2. Chinese\n"
                     "3. Back to Main Menu\n"
                     "===================================================================\n"
                     "Enter your choice (1-3): "},
            {CHINESE, "===================================================================\n"
                     "                    语言设置\n"
                     "===================================================================\n"
                     "1. English\n"
                     "2. 中文\n"
                     "3. 返回主菜单\n"
                     "===================================================================\n"
                     "请输入选择 (1-3): "}
        };

        // Common messages
        translations["enter_name"] = {{ENGLISH, "Enter student name: "}, {CHINESE, "请输入学生姓名: "}};
        translations["select_gender"] = {{ENGLISH, "Select gender (1-Male, 2-Female, 3-Other): "}, {CHINESE, "选择性别 (1-男, 2-女, 3-其他): "}};
        translations["enter_age"] = {{ENGLISH, "Enter age (10-25): "}, {CHINESE, "请输入年龄 (10-25): "}};
        translations["success"] = {{ENGLISH, "✓ Operation completed successfully!"}, {CHINESE, "✓ 操作成功完成！"}};
        translations["failed"] = {{ENGLISH, "✗ Operation failed!"}, {CHINESE, "✗ 操作失败！"}};
        translations["not_found"] = {{ENGLISH, "Not found!"}, {CHINESE, "未找到！"}};
        translations["confirm"] = {{ENGLISH, "Are you sure? (y/n): "}, {CHINESE, "确定吗？(y/n): "}};
        translations["press_enter"] = {{ENGLISH, "Press Enter to continue..."}, {CHINESE, "按Enter键继续..."}};
        translations["invalid_choice"] = {{ENGLISH, "Invalid choice! Please enter a valid number."}, {CHINESE, "无效选择！请输入有效数字。"}};
        translations["no_data"] = {{ENGLISH, "No data available!"}, {CHINESE, "无可用数据！"}};
        translations["grade_exists"] = {{ENGLISH, "Grade already exists!"}, {CHINESE, "年级已存在！"}};
        translations["class_exists"] = {{ENGLISH, "Class already exists!"}, {CHINESE, "班级已存在！"}};
        translations["student_exists"] = {{ENGLISH, "Student already exists!"}, {CHINESE, "学生已存在！"}};
        translations["grade_number"] = {{ENGLISH, "Enter grade number (1-12): "}, {CHINESE, "请输入年级编号 (1-12): "}};
        translations["class_name"] = {{ENGLISH, "Enter class name (e.g., A, B, 1, 2): "}, {CHINESE, "请输入班级名称 (例如: A, B, 1, 2): "}};
        translations["enter_scores"] = {{ENGLISH, "\nEnter scores for 10 subjects (0-100):\n"}, {CHINESE, "\n输入10门科目的成绩 (0-100):\n"}};
        translations["invalid_score"] = {{ENGLISH, "Invalid score! Please enter between 0-100: "}, {CHINESE, "无效的成绩！请输入0-100之间的值: "}};
        translations["update_info"] = {{ENGLISH, "Enter new information (press Enter to keep current):\n"}, {CHINESE, "输入新信息（按Enter保持当前值）:\n"}};
        translations["update_scores"] = {{ENGLISH, "\nUpdate scores (press Enter to keep current):\n"}, {CHINESE, "\n更新成绩（按Enter保持当前值）:\n"}};
        translations["weight_settings"] = {{ENGLISH, "===================================================================\n"
                                                    "                     WEIGHT SETTINGS\n"
                                                    "==================================================================="}, {CHINESE, "===================================================================\n"
                                                                        "                     权重设置\n"
                                                                        "==================================================================="}};
        translations["current_weights"] = {{ENGLISH, "Current Weights:"}, {CHINESE, "当前权重:"}};
        translations["enter_weight"] = {{ENGLISH, "Enter weight for "}, {CHINESE, "输入权重为 "}};
        translations["weights_updated"] = {{ENGLISH, "✓ Weights updated successfully!"}, {CHINESE, "✓ 权重更新成功！"}};
        translations["new_name"] = {{ENGLISH, "New Name ["}, {CHINESE, "新姓名 ["}};
        translations["new_age"] = {{ENGLISH, "New Age ["}, {CHINESE, "新年龄 ["}};
        translations["available_grades"] = {{ENGLISH, "Available Grades:\n"}, {CHINESE, "可用年级:\n"}};
        translations["select_grade"] = {{ENGLISH, "Select grade (1-"}, {CHINESE, "选择年级 (1-"}};
        translations["available_classes"] = {{ENGLISH, "Available Classes in Grade "}, {CHINESE, "年级 "}};
        translations["select_class"] = {{ENGLISH, "Select class (1-"}, {CHINESE, "选择班级 (1-"}};
        translations["students_in_class"] = {{ENGLISH, "Students in Class "}, {CHINESE, "班级 "}};
        translations["select_student"] = {{ENGLISH, "Select student (1-"}, {CHINESE, "选择学生 (1-"}};
        translations["search_student"] = {{ENGLISH, "Enter student name to search: "}, {CHINESE, "输入要搜索的学生姓名: "}};
        translations["search_results"] = {{ENGLISH, "Search Results for: "}, {CHINESE, "搜索结果: "}};
        translations["export_csv"] = {{ENGLISH, "Export all student data to CSV file"}, {CHINESE, "导出所有学生数据到CSV文件"}};
        translations["export_success"] = {{ENGLISH, "✓ Data exported successfully to: "}, {CHINESE, "✓ 数据成功导出到: "}};
        translations["system_info"] = {{ENGLISH, "System Information"}, {CHINESE, "系统信息"}};
        translations["data_location"] = {{ENGLISH, "Data Location: "}, {CHINESE, "数据位置: "}};
        translations["csv_exported"] = {{ENGLISH, "CSV exported to: "}, {CHINESE, "CSV导出到: "}};
    }

    static string get(const string& key) {
        auto it = translations.find(key);
        if (it != translations.end()) {
            return it->second[currentLanguage];
        }
        return key;
    }

    static void setLanguage(Language lang) {
        currentLanguage = lang;
    }

    static Language getCurrentLanguage() {
        return currentLanguage;
    }

    static string getLanguageName(Language lang) {
        return (lang == ENGLISH) ? "English" : "中文";
    }
};

Language LanguageManager::currentLanguage = ENGLISH;
map<string, map<Language, string>> LanguageManager::translations;

// ===================== INPUT HELPER (Robust Input Handling) =====================
class InputHelper {
public:
    static int getInt(const string& prompt, int min = INT_MIN, int max = INT_MAX) {
        int value;
        while (true) {
            cout << prompt;
            if (!(cin >> value)) {
                cout << "Invalid input! Please enter a number." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            if (value < min || value > max) {
                cout << "Please enter a value between " << min << " and " << max << "." << endl;
                continue;
            }
            return value;
        }
    }

    static double getDouble(const string& prompt, double min = -1e9, double max = 1e9) {
        double value;
        while (true) {
            cout << prompt;
            if (!(cin >> value)) {
                cout << "Invalid input! Please enter a number." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
            if (value < min || value > max) {
                cout << "Please enter a value between " << min << " and " << max << "." << endl;
                continue;
            }
            return value;
        }
    }

    static string getString(const string& prompt, bool allowEmpty = false) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);
            
            if (!allowEmpty && value.empty()) {
                cout << "Input cannot be empty!" << endl;
                continue;
            }
            return value;
        }
    }

    static bool getConfirmation(const string& prompt) {
        char choice;
        while (true) {
            cout << prompt;
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = tolower(choice);
            
            if (choice == 'y' || choice == 'n') {
                return choice == 'y';
            }
            cout << "Please enter 'y' for Yes or 'n' for No." << endl;
        }
    }

    static void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
};

// ===================== DATA STRUCTURES AND CONSTANTS =====================
enum Subject {
    SCIENCE, MATH, DESIGN, IAND_S, VA, PA, PHE, ENGLISH_SUBJECT, NORWEGIAN, FRENCH, SUBJECT_COUNT
};

const string SUBJECT_NAMES_EN[SUBJECT_COUNT] = {
    "Science", "Mathematics", "Design", "I&S", "Visual Arts", "Performing Arts", "PHE", "English", "Norwegian", "French"
};

const string SUBJECT_NAMES_CN[SUBJECT_COUNT] = {
    "科学", "数学", "设计", "社会研究", "视觉艺术", "表演艺术", "体育", "英语", "挪威语", "法语"
};

enum Gender { MALE, FEMALE, OTHER };

const string GENDER_STRINGS_EN[3] = {"Male", "Female", "Other"};
const string GENDER_STRINGS_CN[3] = {"男", "女", "其他"};

// Weight system
double subjectWeights[SUBJECT_COUNT] = {1.0, 1.2, 1.0, 1.0, 0.8, 0.8, 0.8, 1.1, 1.0, 1.0};

// ===================== FILE SYSTEM OPERATIONS =====================
class FileSystem {
public:
    static bool exists(const string& path) {
        return _access(path.c_str(), 0) == 0;
    }

    static bool createDirectory(const string& path) {
        return _mkdir(path.c_str()) == 0;
    }

    static bool createDirectories(const string& path) {
        string currentPath;
        vector<string> directories;
        
        size_t pos = 0;
        string tempPath = path;
        while ((pos = tempPath.find('\\')) != string::npos) {
            directories.push_back(tempPath.substr(0, pos));
            tempPath = tempPath.substr(pos + 1);
        }
        directories.push_back(tempPath);
        
        for (const string& dir : directories) {
            if (currentPath.empty()) {
                currentPath = dir;
            } else {
                currentPath = currentPath + "\\" + dir;
            }
            
            if (!exists(currentPath)) {
                if (!createDirectory(currentPath)) {
                    return false;
                }
            }
        }
        return true;
    }

    static bool removeFile(const string& path) {
        return remove(path.c_str()) == 0;
    }

    static bool removeDirectory(const string& path) {
        string searchPath = path + "\\*.*";
        _finddata_t fileInfo;
        intptr_t handle = _findfirst(searchPath.c_str(), &fileInfo);
        
        if (handle == -1) return false;
        
        do {
            if (strcmp(fileInfo.name, ".") == 0 || strcmp(fileInfo.name, "..") == 0) {
                continue;
            }
            
            string fullPath = path + "\\" + fileInfo.name;
            
            if (fileInfo.attrib & _A_SUBDIR) {
                removeDirectory(fullPath);
            } else {
                removeFile(fullPath);
            }
        } while (_findnext(handle, &fileInfo) == 0);
        
        _findclose(handle);
        
        return _rmdir(path.c_str()) == 0;
    }

    static bool copyFile(const string& src, const string& dst) {
        ifstream source(src, ios::binary);
        ofstream dest(dst, ios::binary);
        
        if (!source || !dest) {
            return false;
        }
        
        dest << source.rdbuf();
        return true;
    }

    static bool rename(const string& oldName, const string& newName) {
        return ::rename(oldName.c_str(), newName.c_str()) == 0;
    }

    static long getFileSize(const string& path) {
        ifstream file(path, ios::binary | ios::ate);
        if (!file) return 0;
        return file.tellg();
    }

    static vector<string> listDirectory(const string& path) {
        vector<string> result;
        string searchPath = path + "\\*.*";
        _finddata_t fileInfo;
        intptr_t handle = _findfirst(searchPath.c_str(), &fileInfo);
        
        if (handle == -1) return result;
        
        do {
            if (strcmp(fileInfo.name, ".") == 0 || strcmp(fileInfo.name, "..") == 0) {
                continue;
            }
            result.push_back(fileInfo.name);
        } while (_findnext(handle, &fileInfo) == 0);
        
        _findclose(handle);
        return result;
    }

    static bool isDirectory(const string& path) {
        _finddata_t fileInfo;
        intptr_t handle = _findfirst(path.c_str(), &fileInfo);
        if (handle == -1) return false;
        _findclose(handle);
        return (fileInfo.attrib & _A_SUBDIR) != 0;
    }

    static string getProgramDirectory() {
        char buffer[1024];
        // 使用 GetModuleFileNameA 代替 GetModuleFileName 以避免字符编码问题
        GetModuleFileNameA(NULL, buffer, sizeof(buffer));
        string exePath = buffer;
        size_t lastSlash = exePath.find_last_of("\\/");
        if (lastSlash != string::npos) {
            return exePath.substr(0, lastSlash);
        }
        return ".";
    }
};

// ===================== STUDENT CLASS =====================
class Student {
private:
    string name;
    Gender gender;
    int age;
    vector<double> scores;
    double averageScore;
    double weightedAverage;

public:
    Student() : name(""), gender(MALE), age(0), averageScore(0.0), weightedAverage(0.0) {
        scores.resize(SUBJECT_COUNT, 0.0);
    }

    Student(const string& name, Gender gender, int age) 
        : name(name), gender(gender), age(age), averageScore(0.0), weightedAverage(0.0) {
        scores.resize(SUBJECT_COUNT, 0.0);
    }

    string getName() const { return name; }
    Gender getGender() const { return gender; }
    int getAge() const { return age; }
    double getScore(Subject subject) const { return scores[subject]; }
    double getAverageScore() const { return averageScore; }
    double getWeightedAverage() const { return weightedAverage; }
    vector<double> getAllScores() const { return scores; }

    void setName(const string& name) { this->name = name; }
    void setGender(Gender gender) { this->gender = gender; }
    void setAge(int age) { this->age = age; }

    void setScore(Subject subject, double score) {
        if (subject >= 0 && subject < SUBJECT_COUNT) {
            scores[subject] = score;
            calculateAverages();
        }
    }

    void calculateAverages() {
        double sum = 0.0;
        double weightedSum = 0.0;
        double totalWeight = 0.0;

        for (int i = 0; i < SUBJECT_COUNT; i++) {
            sum += scores[i];
            weightedSum += scores[i] * subjectWeights[i];
            totalWeight += subjectWeights[i];
        }

        averageScore = (scores.empty() ? 0.0 : sum / scores.size());
        weightedAverage = (totalWeight > 0) ? (weightedSum / totalWeight) : 0.0;
    }

    void displayInfo() const {
        if (LanguageManager::getCurrentLanguage() == ENGLISH) {
            cout << "\n═══════════════════════════════════════════════════════════════════\n";
            cout << "                       STUDENT INFORMATION\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << "  Name: " << name << endl;
            cout << "  Gender: " << GENDER_STRINGS_EN[gender] << endl;
            cout << "  Age: " << age << endl;
            cout << "  Average Score: " << fixed << setprecision(2) << averageScore << endl;
            cout << "  Weighted Average: " << fixed << setprecision(2) << weightedAverage << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
        } else {
            cout << "\n═══════════════════════════════════════════════════════════════════\n";
            cout << "                       学生信息\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << "  姓名: " << name << endl;
            cout << "  性别: " << GENDER_STRINGS_CN[gender] << endl;
            cout << "  年龄: " << age << endl;
            cout << "  平均分: " << fixed << setprecision(2) << averageScore << endl;
            cout << "  加权平均分: " << fixed << setprecision(2) << weightedAverage << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
        }
    }

    void displayScores() const {
        if (LanguageManager::getCurrentLanguage() == ENGLISH) {
            cout << "\n═══════════════════════════════════════════════════════════════════\n";
            cout << "                         SCORES DETAIL\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                cout << "  " << setw(15) << left << SUBJECT_NAMES_EN[i] << ": " 
                     << setw(6) << right << fixed << setprecision(2) << scores[i] 
                     << " (Weight: " << setw(4) << fixed << setprecision(2) << subjectWeights[i] << ")" << endl;
            }
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << "  Average: " << fixed << setprecision(2) << averageScore << endl;
            cout << "  Weighted Average: " << fixed << setprecision(2) << weightedAverage << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
        } else {
            cout << "\n═══════════════════════════════════════════════════════════════════\n";
            cout << "                         成绩详情\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                cout << "  " << setw(8) << left << SUBJECT_NAMES_CN[i] << ": " 
                     << setw(6) << right << fixed << setprecision(2) << scores[i] 
                     << " (权重: " << setw(4) << fixed << setprecision(2) << subjectWeights[i] << ")" << endl;
            }
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << "  平均分: " << fixed << setprecision(2) << averageScore << endl;
            cout << "  加权平均分: " << fixed << setprecision(2) << weightedAverage << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
        }
    }

    bool saveToFile(const string& filePath) const {
        ofstream file(filePath);
        if (!file.is_open()) return false;

        file << "Name: " << name << endl;
        file << "Gender: " << (LanguageManager::getCurrentLanguage() == ENGLISH ? GENDER_STRINGS_EN[gender] : GENDER_STRINGS_CN[gender]) << endl;
        file << "Age: " << age << endl;
        
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            file << (LanguageManager::getCurrentLanguage() == ENGLISH ? SUBJECT_NAMES_EN[i] : SUBJECT_NAMES_CN[i])
                 << ": " << fixed << setprecision(2) << scores[i] << endl;
        }
        
        file << "Average: " << fixed << setprecision(2) << averageScore << endl;
        file << "Weighted_Average: " << fixed << setprecision(2) << weightedAverage << endl;
        file.close();
        return true;
    }

    bool loadFromFile(const string& filePath) {
        ifstream file(filePath);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            size_t colonPos = line.find(':');
            if (colonPos != string::npos) {
                string key = line.substr(0, colonPos);
                string value = line.substr(colonPos + 2);

                if (key == "Name") {
                    name = value;
                } else if (key == "Gender") {
                    for (int i = 0; i < 3; i++) {
                        if (value == GENDER_STRINGS_EN[i] || value == GENDER_STRINGS_CN[i]) {
                            gender = static_cast<Gender>(i);
                            break;
                        }
                    }
                } else if (key == "Age") {
                    age = stoi(value);
                } else if (key == "Average") {
                    averageScore = stod(value);
                } else if (key == "Weighted_Average") {
                    weightedAverage = stod(value);
                } else {
                    for (int i = 0; i < SUBJECT_COUNT; i++) {
                        if (key == SUBJECT_NAMES_EN[i] || key == SUBJECT_NAMES_CN[i]) {
                            scores[i] = stod(value);
                            break;
                        }
                    }
                }
            }
        }

        file.close();
        return true;
    }

    string toCSVRow() const {
        stringstream ss;
        ss << name << ",";
        ss << (LanguageManager::getCurrentLanguage() == ENGLISH ? GENDER_STRINGS_EN[gender] : GENDER_STRINGS_CN[gender]) << ",";
        ss << age << ",";
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            ss << fixed << setprecision(2) << scores[i] << ",";
        }
        ss << fixed << setprecision(2) << averageScore << ",";
        ss << fixed << setprecision(2) << weightedAverage;
        return ss.str();
    }

    static string getCSVHeader() {
        stringstream ss;
        ss << "Name,Gender,Age,";
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            ss << SUBJECT_NAMES_EN[i] << ",";
        }
        ss << "Average,Weighted_Average";
        return ss.str();
    }
};

// ===================== FILE MANAGER WITH RELATIVE PATH =====================
class FileManager {
private:
    static string BASE_PATH;

public:
    static void initializeBasePath() {
        // Use program directory/data as base path
        string programDir = FileSystem::getProgramDirectory();
        BASE_PATH = programDir + "\\data";
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Data will be stored in: " : "数据将存储在: ") << BASE_PATH << endl;
    }

    static string getBasePath() {
        return BASE_PATH;
    }

    static bool initializeSystem() {
        if (!FileSystem::exists(BASE_PATH)) {
            if (!FileSystem::createDirectories(BASE_PATH)) {
                cerr << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "Failed to create base directory!" : "创建基础目录失败！") << endl;
                return false;
            }
        }

        // Create 10 grade directories with sample classes
        for (int grade = 1; grade <= 10; grade++) {
            string gradePath = getGradePath(grade);
            if (!FileSystem::exists(gradePath)) {
                if (!FileSystem::createDirectory(gradePath)) {
                    cerr << (LanguageManager::getCurrentLanguage() == ENGLISH ?
                        "Failed to create grade directory!" : "创建年级目录失败！") << endl;
                    return false;
                }

                vector<string> sampleClasses = {"A", "B", "C"};
                for (const string& className : sampleClasses) {
                    addClass(grade, className);
                }
            }
        }

        // Load weight settings
        loadWeights();
        return true;
    }

    static string getGradePath(int gradeNumber) {
        return BASE_PATH + "\\Grade_" + to_string(gradeNumber);
    }

    static string getClassPath(int gradeNumber, const string& className) {
        return getGradePath(gradeNumber) + "\\Class_" + className;
    }

    static string getStudentPath(int gradeNumber, const string& className, const string& studentName) {
        return getClassPath(gradeNumber, className) + "\\" + studentName;
    }

    static bool gradeExists(int gradeNumber) {
        return FileSystem::exists(getGradePath(gradeNumber));
    }

    static bool classExists(int gradeNumber, const string& className) {
        return FileSystem::exists(getClassPath(gradeNumber, className));
    }

    static bool studentExists(int gradeNumber, const string& className, const string& studentName) {
        string studentPath = getStudentPath(gradeNumber, className, studentName);
        string studentFile = studentPath + "\\info.txt";
        return FileSystem::exists(studentPath) && FileSystem::exists(studentFile);
    }

    static vector<int> getAllGrades() {
        vector<int> grades;
        for (int grade = 1; grade <= 10; grade++) {
            if (gradeExists(grade)) grades.push_back(grade);
        }
        return grades;
    }

    static vector<string> getClassesInGrade(int gradeNumber) {
        vector<string> classes;
        if (!gradeExists(gradeNumber)) return classes;

        vector<string> items = FileSystem::listDirectory(getGradePath(gradeNumber));
        for (const string& item : items) {
            if (item.find("Class_") == 0) {
                classes.push_back(item.substr(6));
            }
        }
        return classes;
    }

    static vector<string> getStudentsInClass(int gradeNumber, const string& className) {
        vector<string> students;
        if (!classExists(gradeNumber, className)) return students;

        vector<string> items = FileSystem::listDirectory(getClassPath(gradeNumber, className));
        for (const string& item : items) {
            string fullPath = getClassPath(gradeNumber, className) + "\\" + item;
            if (FileSystem::isDirectory(fullPath)) {
                students.push_back(item);
            }
        }
        return students;
    }

    static bool addGrade(int gradeNumber) {
        if (gradeExists(gradeNumber)) {
            cout << LanguageManager::get("grade_exists") << endl;
            return false;
        }
        return FileSystem::createDirectory(getGradePath(gradeNumber));
    }

    static bool removeGrade(int gradeNumber) {
        if (!gradeExists(gradeNumber)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        return FileSystem::removeDirectory(getGradePath(gradeNumber));
    }

    static bool addClass(int gradeNumber, const string& className) {
        if (!gradeExists(gradeNumber)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        if (classExists(gradeNumber, className)) {
            cout << LanguageManager::get("class_exists") << endl;
            return false;
        }
        return FileSystem::createDirectory(getClassPath(gradeNumber, className));
    }

    static bool removeClass(int gradeNumber, const string& className) {
        if (!classExists(gradeNumber, className)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        return FileSystem::removeDirectory(getClassPath(gradeNumber, className));
    }

    static bool addStudent(int gradeNumber, const string& className, const Student& student) {
        if (!classExists(gradeNumber, className)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        if (studentExists(gradeNumber, className, student.getName())) {
            cout << LanguageManager::get("student_exists") << endl;
            return false;
        }

        string studentPath = getStudentPath(gradeNumber, className, student.getName());
        if (!FileSystem::createDirectory(studentPath)) return false;

        string studentFile = studentPath + "\\info.txt";
        return student.saveToFile(studentFile);
    }

    static bool updateStudent(int gradeNumber, const string& className,
                            const string& studentName, const Student& student) {
        if (!studentExists(gradeNumber, className, studentName)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }

        if (studentName != student.getName()) {
            string oldPath = getStudentPath(gradeNumber, className, studentName);
            string newPath = getStudentPath(gradeNumber, className, student.getName());
            
            if (FileSystem::exists(newPath)) {
                FileSystem::removeDirectory(newPath);
            }
            
            if (!FileSystem::rename(oldPath, newPath)) {
                return false;
            }
        }

        string studentFile = getStudentPath(gradeNumber, className, student.getName()) + "\\info.txt";
        return student.saveToFile(studentFile);
    }

    static bool removeStudent(int gradeNumber, const string& className, const string& studentName) {
        if (!studentExists(gradeNumber, className, studentName)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        return FileSystem::removeDirectory(getStudentPath(gradeNumber, className, studentName));
    }

    static Student getStudent(int gradeNumber, const string& className, const string& studentName) {
        Student student;
        if (studentExists(gradeNumber, className, studentName)) {
            string studentFile = getStudentPath(gradeNumber, className, studentName) + "\\info.txt";
            student.loadFromFile(studentFile);
        }
        return student;
    }

    static vector<Student> getAllStudentsInClass(int gradeNumber, const string& className) {
        vector<Student> students;
        if (!classExists(gradeNumber, className)) return students;

        vector<string> studentNames = getStudentsInClass(gradeNumber, className);
        for (const string& studentName : studentNames) {
            Student student = getStudent(gradeNumber, className, studentName);
            if (!student.getName().empty()) {
                students.push_back(student);
            }
        }
        return students;
    }

    // Get all students from all grades and classes
    static vector<pair<pair<int, string>, Student>> getAllStudents() {
        vector<pair<pair<int, string>, Student>> allStudents;
        vector<int> grades = getAllGrades();
        
        for (int grade : grades) {
            vector<string> classes = getClassesInGrade(grade);
            for (const string& className : classes) {
                vector<Student> students = getAllStudentsInClass(grade, className);
                for (const Student& student : students) {
                    allStudents.push_back({{grade, className}, student});
                }
            }
        }
        return allStudents;
    }

    // Search students by name (case-insensitive)
    static vector<tuple<int, string, Student>> searchStudentsByName(const string& searchName) {
        vector<tuple<int, string, Student>> results;
        vector<int> grades = getAllGrades();
        
        string searchLower = searchName;
        transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);
        
        for (int grade : grades) {
            vector<string> classes = getClassesInGrade(grade);
            for (const string& className : classes) {
                vector<Student> students = getAllStudentsInClass(grade, className);
                for (const Student& student : students) {
                    string studentNameLower = student.getName();
                    transform(studentNameLower.begin(), studentNameLower.end(), studentNameLower.begin(), ::tolower);
                    
                    if (studentNameLower.find(searchLower) != string::npos) {
                        results.push_back(make_tuple(grade, className, student));
                    }
                }
            }
        }
        return results;
    }

    static bool graduateStudents(int gradeNumber) {
        if (!gradeExists(gradeNumber)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }

        string backupPath = BASE_PATH + "\\backup_grade_" + to_string(gradeNumber);
        if (!FileSystem::exists(backupPath)) {
            FileSystem::createDirectory(backupPath);
        }

        string gradePath = getGradePath(gradeNumber);
        string backupGradePath = backupPath + "\\Grade_" + to_string(gradeNumber);
        
        if (!copyDirectory(gradePath, backupGradePath)) {
            return false;
        }
        
        return FileSystem::removeDirectory(gradePath);
    }

    static bool backupAndDeleteAll() {
        string programDir = FileSystem::getProgramDirectory();
        string backupPath = programDir + "\\student_backup_" + to_string(time(nullptr));
        
        if (!FileSystem::createDirectories(backupPath)) {
            return false;
        }
        
        string backupDataPath = backupPath + "\\data";
        if (!copyDirectory(BASE_PATH, backupDataPath)) {
            return false;
        }
        
        string weightFile = BASE_PATH + "\\weights.txt";
        if (FileSystem::exists(weightFile)) {
            FileSystem::copyFile(weightFile, backupPath + "\\weights.txt");
        }
        
        return FileSystem::removeDirectory(BASE_PATH);
    }

    static bool restoreFromBackup() {
        string programDir = FileSystem::getProgramDirectory();
        if (!FileSystem::exists(programDir)) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        
        vector<string> backups;
        vector<string> items = FileSystem::listDirectory(programDir);
        
        for (const string& item : items) {
            string fullPath = programDir + "\\" + item;
            if (FileSystem::isDirectory(fullPath) && 
                item.find("student_backup_") == 0) {
                backups.push_back(item);
            }
        }
        
        if (backups.empty()) {
            cout << LanguageManager::get("not_found") << endl;
            return false;
        }
        
        sort(backups.begin(), backups.end());
        string latestBackup = programDir + "\\" + backups.back();
        
        string backupDataPath = latestBackup + "\\data";
        if (FileSystem::exists(backupDataPath)) {
            if (FileSystem::exists(BASE_PATH)) {
                FileSystem::removeDirectory(BASE_PATH);
            }
            
            if (copyDirectory(backupDataPath, BASE_PATH)) {
                string backupWeightFile = latestBackup + "\\weights.txt";
                if (FileSystem::exists(backupWeightFile)) {
                    FileSystem::copyFile(backupWeightFile, BASE_PATH + "\\weights.txt");
                    loadWeights();
                }
                return true;
            }
        }
        
        return false;
    }

    // Export all students to CSV file
    static bool exportToCSV(const string& filename = "students_export.csv") {
        string programDir = FileSystem::getProgramDirectory();
        string csvPath = programDir + "\\" + filename;
        
        ofstream csvFile(csvPath);
        if (!csvFile.is_open()) {
            return false;
        }
        
        // Write header
        csvFile << Student::getCSVHeader() << ",Grade,Class" << endl;
        
        // Write all student data
        vector<pair<pair<int, string>, Student>> allStudents = getAllStudents();
        for (const auto& entry : allStudents) {
            int grade = entry.first.first;
            string className = entry.first.second;
            const Student& student = entry.second;
            
            csvFile << student.toCSVRow() << "," << grade << "," << className << endl;
        }
        
        csvFile.close();
        return csvFile.good();
    }

    // Get detailed statistics
    static map<string, double> getDetailedStatistics() {
        map<string, double> stats;
        vector<pair<pair<int, string>, Student>> allStudents = getAllStudents();
        
        if (allStudents.empty()) {
            return stats;
        }
        
        // Calculate various statistics
        double totalAverage = 0;
        double totalWeightedAverage = 0;
        double maxAverage = -1;
        double minAverage = 101;
        double maxWeighted = -1;
        double minWeighted = 101;
        string topStudent, worstStudent, topWeightedStudent, worstWeightedStudent;
        
        map<int, double> gradeAverages; // Average by grade
        map<int, int> gradeCounts;      // Student count by grade
        
        map<string, double> subjectAverages; // Average by subject
        map<string, int> subjectCounts;      // Count by subject
        
        for (const auto& entry : allStudents) {
            const Student& student = entry.second;
            int grade = entry.first.first;
            
            double avg = student.getAverageScore();
            double weighted = student.getWeightedAverage();
            
            totalAverage += avg;
            totalWeightedAverage += weighted;
            
            // Track max/min averages
            if (avg > maxAverage) {
                maxAverage = avg;
                topStudent = student.getName();
            }
            if (avg < minAverage) {
                minAverage = avg;
                worstStudent = student.getName();
            }
            
            // Track max/min weighted averages
            if (weighted > maxWeighted) {
                maxWeighted = weighted;
                topWeightedStudent = student.getName();
            }
            if (weighted < minWeighted) {
                minWeighted = weighted;
                worstWeightedStudent = student.getName();
            }
            
            // Grade statistics
            gradeAverages[grade] += avg;
            gradeCounts[grade]++;
            
            // Subject statistics
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                string subject = SUBJECT_NAMES_EN[i];
                double score = student.getScore(static_cast<Subject>(i));
                subjectAverages[subject] += score;
                subjectCounts[subject]++;
            }
        }
        
        int totalStudents = allStudents.size();
        
        // Store statistics
        stats["total_students"] = totalStudents;
        stats["avg_school_average"] = totalAverage / totalStudents;
        stats["avg_school_weighted"] = totalWeightedAverage / totalStudents;
        stats["max_average"] = maxAverage;
        stats["min_average"] = minAverage;
        stats["max_weighted"] = maxWeighted;
        stats["min_weighted"] = minWeighted;
        
        // Calculate grade averages
        for (const auto& grade : gradeAverages) {
            if (gradeCounts[grade.first] > 0) {
                stats["grade_" + to_string(grade.first) + "_avg"] = grade.second / gradeCounts[grade.first];
            }
        }
        
        // Calculate subject averages
        for (const auto& subject : subjectAverages) {
            if (subjectCounts[subject.first] > 0) {
                stats["subject_" + subject.first + "_avg"] = subject.second / subjectCounts[subject.first];
            }
        }
        
        // Store top performing students
        stats["has_top_student"] = !topStudent.empty() ? 1 : 0;
        stats["has_top_weighted_student"] = !topWeightedStudent.empty() ? 1 : 0;
        
        return stats;
    }

    static int countStudentsInGrade(int gradeNumber) {
        int count = 0;
        vector<string> classes = getClassesInGrade(gradeNumber);
        for (const string& className : classes) {
            count += getStudentsInClass(gradeNumber, className).size();
        }
        return count;
    }

    static int countAllStudents() {
        int total = 0;
        vector<int> grades = getAllGrades();
        for (int grade : grades) total += countStudentsInGrade(grade);
        return total;
    }

    static void saveWeights() {
        string weightFile = BASE_PATH + "\\weights.txt";
        ofstream file(weightFile);
        if (file.is_open()) {
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                file << subjectWeights[i] << endl;
            }
            file.close();
        }
    }

    static void loadWeights() {
        string weightFile = BASE_PATH + "\\weights.txt";
        ifstream file(weightFile);
        if (file.is_open()) {
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                file >> subjectWeights[i];
            }
            file.close();
        }
    }

private:
    static bool copyDirectory(const string& src, const string& dst) {
        if (!FileSystem::createDirectory(dst)) {
            return false;
        }
        
        vector<string> items = FileSystem::listDirectory(src);
        for (const string& item : items) {
            string srcPath = src + "\\" + item;
            string dstPath = dst + "\\" + item;
            
            if (FileSystem::isDirectory(srcPath)) {
                if (!copyDirectory(srcPath, dstPath)) {
                    return false;
                }
            } else {
                if (!FileSystem::copyFile(srcPath, dstPath)) {
                    return false;
                }
            }
        }
        
        return true;
    }
};

string FileManager::BASE_PATH = "";

// ===================== MENU SYSTEM =====================
class Menu {
private:
    static void clearScreen() {
        system("cls");
    }

    // 将 pause 方法改为 public
public:
    static void pause() {
        cout << "\n" << LanguageManager::get("press_enter");
        InputHelper::clearInputBuffer();
        cin.get();
    }

private:
    static void printHeader(const string& title) {
        cout << "\n═══════════════════════════════════════════════════════════════════\n";
        if (LanguageManager::getCurrentLanguage() == ENGLISH) {
            cout << "                    " << title << "\n";
        } else {
            cout << "                    " << title << "\n";
        }
        cout << "═══════════════════════════════════════════════════════════════════\n";
    }

public:
    static void displayMainMenu() {
        clearScreen();
        cout << LanguageManager::get("main_menu");
    }

    static void displayStudentMenu() {
        clearScreen();
        cout << LanguageManager::get("student_menu");
    }

    static void displayGradeMenu() {
        clearScreen();
        cout << LanguageManager::get("grade_menu");
    }

    static void displayClassMenu() {
        clearScreen();
        cout << LanguageManager::get("class_menu");
    }

    static void displaySystemMenu() {
        clearScreen();
        cout << LanguageManager::get("system_menu");
    }

    static void displayLanguageMenu() {
        clearScreen();
        cout << LanguageManager::get("language_menu");
    }

    static void displayWeightSettings() {
        clearScreen();
        cout << LanguageManager::get("weight_settings") << endl;
        cout << "═══════════════════════════════════════════════════════════════════\n";
        cout << LanguageManager::get("current_weights") << endl;
        
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            string subjectName = (LanguageManager::getCurrentLanguage() == ENGLISH) ? 
                                SUBJECT_NAMES_EN[i] : SUBJECT_NAMES_CN[i];
            cout << "  " << (i+1) << ". " << setw(20) << left << subjectName 
                 << ": " << fixed << setprecision(2) << subjectWeights[i] << endl;
        }
        
        cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Enter subject number to change weight (0 to save and exit): " :
            "  输入科目编号修改权重 (0保存并退出): ");
    }

    static int selectGrade() {
        vector<int> grades = FileManager::getAllGrades();
        if (grades.empty()) {
            cout << LanguageManager::get("no_data") << endl;
            return -1;
        }

        cout << "\n" << LanguageManager::get("available_grades");
        for (size_t i = 0; i < grades.size(); i++) {
            cout << "  " << i + 1 << ". Grade " << grades[i] << "\n";
        }

        int choice = InputHelper::getInt("\n" + LanguageManager::get("select_grade") + to_string(grades.size()) + "): ", 1, grades.size());

        return grades[choice - 1];
    }

    static string selectClass(int gradeNumber) {
        vector<string> classes = FileManager::getClassesInGrade(gradeNumber);
        if (classes.empty()) {
            cout << LanguageManager::get("no_data") << endl;
            return "";
        }

        cout << "\n";
        if (LanguageManager::getCurrentLanguage() == ENGLISH) {
            cout << "Available Classes in Grade " << gradeNumber << ":\n";
        } else {
            cout << "年级 " << gradeNumber << " 的可用班级:\n";
        }
        
        for (size_t i = 0; i < classes.size(); i++) {
            cout << "  " << i + 1 << ". Class " << classes[i] << "\n";
        }

        int choice = InputHelper::getInt("\n" + LanguageManager::get("select_class") + to_string(classes.size()) + "): ", 1, classes.size());

        return classes[choice - 1];
    }

    static string selectStudent(int gradeNumber, const string& className) {
        vector<string> students = FileManager::getStudentsInClass(gradeNumber, className);
        if (students.empty()) {
            cout << LanguageManager::get("no_data") << endl;
            return "";
        }

        cout << "\n";
        if (LanguageManager::getCurrentLanguage() == ENGLISH) {
            cout << "Students in Class " << className << ":\n";
        } else {
            cout << "班级 " << className << " 的学生:\n";
        }
        
        for (size_t i = 0; i < students.size(); i++) {
            cout << "  " << i + 1 << ". " << students[i] << "\n";
        }

        int choice = InputHelper::getInt("\n" + LanguageManager::get("select_student") + to_string(students.size()) + "): ", 1, students.size());

        return students[choice - 1];
    }

    // New: Global student search
    static void searchStudentGlobal() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? "GLOBAL STUDENT SEARCH" : "全局学生搜索");
        
        string searchName = InputHelper::getString(LanguageManager::get("search_student"), true);
        
        if (searchName.empty()) {
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Search cancelled." : "搜索已取消。") << endl;
            pause();
            return;
        }
        
        vector<tuple<int, string, Student>> results = FileManager::searchStudentsByName(searchName);
        
        if (results.empty()) {
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "\nNo students found matching: " : "\n未找到匹配的学生: ") << searchName << endl;
        } else {
            cout << "\n" << LanguageManager::get("search_results") << searchName << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << setw(5) << left << "No." 
                 << setw(25) << "Name" 
                 << setw(10) << "Grade" 
                 << setw(10) << "Class"
                 << setw(12) << "Average"
                 << setw(15) << "Weighted Avg" << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
            
            for (size_t i = 0; i < results.size(); i++) {
                int grade = get<0>(results[i]);
                string className = get<1>(results[i]);
                Student student = get<2>(results[i]);
                
                cout << setw(5) << left << (i + 1)
                     << setw(25) << student.getName()
                     << setw(10) << grade
                     << setw(10) << className
                     << setw(12) << fixed << setprecision(2) << student.getAverageScore()
                     << setw(15) << fixed << setprecision(2) << student.getWeightedAverage()
                     << endl;
            }
            
            cout << "\n═══════════════════════════════════════════════════════════════════\n";
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Found " : "找到 ") << results.size() 
                 << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    " student(s)." : " 名学生。") << endl;
            
            // Option to view detailed information
            if (!results.empty()) {
                cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "Enter student number to view details (0 to skip): " : 
                    "输入学生编号查看详情 (0跳过): ");
                int choice = InputHelper::getInt("", 0, results.size());
                
                if (choice > 0 && choice <= (int)results.size()) {
                    int grade = get<0>(results[choice - 1]);
                    string className = get<1>(results[choice - 1]);
                    Student student = get<2>(results[choice - 1]);
                    
                    clearScreen();
                    printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
                        "STUDENT DETAILS" : "学生详情");
                    cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                        "Grade: " : "年级: ") << grade << " | " 
                         << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                            "Class: " : "班级: ") << className << endl;
                    
                    student.displayInfo();
                    student.displayScores();
                }
            }
        }
        
        pause();
    }

    // New: Export to CSV
    static void exportToCSV() {
        clearScreen();
        printHeader(LanguageManager::get("export_csv"));
        
        int totalStudents = FileManager::countAllStudents();
        if (totalStudents == 0) {
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "No student data to export!" : "没有学生数据可导出！") << endl;
            pause();
            return;
        }
        
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Total students to export: " : "待导出学生总数: ") << totalStudents << endl;
        
        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            string filename = "students_export_" + to_string(time(nullptr)) + ".csv";
            if (FileManager::exportToCSV(filename)) {
                cout << LanguageManager::get("export_success") << filename << endl;
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "You can open this file in Excel or any spreadsheet software." : 
                    "您可以在Excel或任何电子表格软件中打开此文件。") << endl;
                
                // Show file location
                string programDir = FileSystem::getProgramDirectory();
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "File location: " : "文件位置: ") << programDir << "\\" << filename << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    // New: Enhanced statistics dashboard
    static void displayStatisticsDashboard() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "STATISTICS DASHBOARD" : "统计仪表盘");
        
        // Get system information
        cout << "\n" << LanguageManager::get("system_info") << ":\n";
        cout << "═══════════════════════════════════════════════════════════════════\n";
        cout << LanguageManager::get("data_location") << FileManager::getBasePath() << endl;
        
        int totalStudents = FileManager::countAllStudents();
        vector<int> grades = FileManager::getAllGrades();
        
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Total Students: " : "学生总数: ") << totalStudents << endl;
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Total Grades: " : "年级总数: ") << grades.size() << endl;
        
        if (totalStudents > 0) {
            // Get detailed statistics
            map<string, double> stats = FileManager::getDetailedStatistics();
            
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "OVERALL PERFORMANCE" : "整体表现") << ":\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  School Average Score: " : "  全校平均分: ") 
                 << fixed << setprecision(2) << stats["avg_school_average"] << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  School Weighted Average: " : "  全校加权平均分: ") 
                 << fixed << setprecision(2) << stats["avg_school_weighted"] << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Highest Average: " : "  最高平均分: ") 
                 << fixed << setprecision(2) << stats["max_average"] << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Lowest Average: " : "  最低平均分: ") 
                 << fixed << setprecision(2) << stats["min_average"] << endl;
            
            // Grade-wise statistics
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "GRADE-WISE STATISTICS" : "年级统计") << ":\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            for (int grade : grades) {
                string key = "grade_" + to_string(grade) + "_avg";
                if (stats.find(key) != stats.end()) {
                    cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                        "  Grade " : "  年级 ") << grade << ": " 
                         << fixed << setprecision(2) << stats[key] 
                         << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                            " (Avg)" : " (平均分)") << endl;
                }
            }
            
            // Subject-wise statistics (top 5 subjects)
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "TOP 5 SUBJECTS BY AVERAGE" : "平均分前5科目") << ":\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            vector<pair<string, double>> subjectAvgs;
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                string subject = SUBJECT_NAMES_EN[i];
                string key = "subject_" + subject + "_avg";
                if (stats.find(key) != stats.end()) {
                    subjectAvgs.push_back({subject, stats[key]});
                }
            }
            
            // Sort by average (descending)
            sort(subjectAvgs.begin(), subjectAvgs.end(), 
                 [](const pair<string, double>& a, const pair<string, double>& b) {
                     return a.second > b.second;
                 });
            
            for (int i = 0; i < min(5, (int)subjectAvgs.size()); i++) {
                cout << "  " << (i+1) << ". " << setw(15) << left << subjectAvgs[i].first
                     << ": " << fixed << setprecision(2) << subjectAvgs[i].second << endl;
            }
            
            // Distribution statistics
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "PERFORMANCE DISTRIBUTION" : "成绩分布") << ":\n";
            cout << "═══════════════════════════════════════════════════════════════════\n";
            
            // Get all students for distribution
            vector<pair<pair<int, string>, Student>> allStudents = FileManager::getAllStudents();
            vector<double> averages;
            for (const auto& entry : allStudents) {
                averages.push_back(entry.second.getAverageScore());
            }
            
            // Calculate distribution
            int excellent = 0, good = 0, average = 0, poor = 0;
            for (double avg : averages) {
                if (avg >= 90) excellent++;
                else if (avg >= 80) good++;
                else if (avg >= 60) average++;
                else poor++;
            }
            
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Excellent (≥90): " : "  优秀 (≥90): ") 
                 << excellent << " (" << fixed << setprecision(1) 
                 << (totalStudents > 0 ? (excellent * 100.0 / totalStudents) : 0) << "%)" << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Good (80-89): " : "  良好 (80-89): ") 
                 << good << " (" << fixed << setprecision(1) 
                 << (totalStudents > 0 ? (good * 100.0 / totalStudents) : 0) << "%)" << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Average (60-79): " : "  中等 (60-79): ") 
                 << average << " (" << fixed << setprecision(1) 
                 << (totalStudents > 0 ? (average * 100.0 / totalStudents) : 0) << "%)" << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Needs Improvement (<60): " : "  待提高 (<60): ") 
                 << poor << " (" << fixed << setprecision(1) 
                 << (totalStudents > 0 ? (poor * 100.0 / totalStudents) : 0) << "%)" << endl;
        } else {
            cout << "\n" << LanguageManager::get("no_data") << endl;
        }
        
        pause();
    }

    // Existing functions (modified to use InputHelper)
    static void addStudent() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "ADD NEW STUDENT" : "添加新学生");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }

        Student student;
        inputStudentInfo(student);
        inputScores(student);

        if (FileManager::addStudent(grade, className, student)) {
            cout << LanguageManager::get("success") << endl;
        } else {
            cout << LanguageManager::get("failed") << endl;
        }
        
        pause();
    }

    static void updateStudent() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "UPDATE STUDENT" : "更新学生信息");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }
        
        string studentName = selectStudent(grade, className);
        if (studentName.empty()) { pause(); return; }

        Student student = FileManager::getStudent(grade, className, studentName);
        if (student.getName().empty()) {
            cout << LanguageManager::get("not_found") << endl;
            pause();
            return;
        }

        student.displayInfo();
        cout << "\n" << LanguageManager::get("update_info");
        
        InputHelper::clearInputBuffer();
        updateStudentInfo(student);
        updateScores(student);

        if (FileManager::updateStudent(grade, className, studentName, student)) {
            cout << LanguageManager::get("success") << endl;
        } else {
            cout << LanguageManager::get("failed") << endl;
        }
        
        pause();
    }

    static void viewStudent() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "VIEW STUDENT" : "查看学生信息");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }
        
        string studentName = selectStudent(grade, className);
        if (studentName.empty()) { pause(); return; }

        Student student = FileManager::getStudent(grade, className, studentName);
        if (student.getName().empty()) {
            cout << LanguageManager::get("not_found") << endl;
        } else {
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Grade: " : "年级: ") << grade << " | " 
                 << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "Class: " : "班级: ") << className << endl;
            student.displayInfo();
            student.displayScores();
        }
        
        pause();
    }

    static void removeStudent() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "REMOVE STUDENT" : "删除学生");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }
        
        string studentName = selectStudent(grade, className);
        if (studentName.empty()) { pause(); return; }

        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            if (FileManager::removeStudent(grade, className, studentName)) {
                cout << LanguageManager::get("success") << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    static void sortStudentsByWeightedAverage() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "SORT BY WEIGHTED AVERAGE" : "按加权平均分排序");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }

        vector<Student> students = FileManager::getAllStudentsInClass(grade, className);
        if (students.empty()) {
            cout << LanguageManager::get("no_data") << endl;
            pause();
            return;
        }

        sort(students.begin(), students.end(), 
             [](const Student& a, const Student& b) {
                 return a.getWeightedAverage() > b.getWeightedAverage();
             });

        cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Rank | Name                    | Gender | Age | Avg Score | Weighted Avg" : 
            "排名 | 姓名                    | 性别   | 年龄 | 平均分    | 加权平均分") << endl;
        cout << "═══════════════════════════════════════════════════════════════════\n";
        
        for (size_t i = 0; i < students.size(); i++) {
            cout << setw(4) << right << (i + 1) << " | "
                 << setw(22) << left << students[i].getName() << " | "
                 << setw(6) << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                               GENDER_STRINGS_EN[students[i].getGender()] : 
                               GENDER_STRINGS_CN[students[i].getGender()]) << " | "
                 << setw(3) << students[i].getAge() << " | "
                 << setw(9) << fixed << setprecision(2) << students[i].getAverageScore() << " | "
                 << setw(12) << fixed << setprecision(2) << students[i].getWeightedAverage()
                 << endl;
        }
        
        pause();
    }

    static void addGrade() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "ADD NEW GRADE" : "添加新年级");
        
        int gradeNumber = InputHelper::getInt(LanguageManager::get("grade_number"), 1, 12);

        if (FileManager::addGrade(gradeNumber)) {
            cout << LanguageManager::get("success") << endl;
        } else {
            cout << LanguageManager::get("failed") << endl;
        }
        
        pause();
    }

    static void removeGrade() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "REMOVE GRADE" : "删除年级");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }

        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "WARNING: This will delete ALL classes and students in this grade!\n" :
            "警告：这将删除该年级的所有班级和学生！\n");
        
        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            if (FileManager::removeGrade(grade)) {
                cout << LanguageManager::get("success") << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    static void viewGrade() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "VIEW GRADE INFORMATION" : "查看年级信息");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }

        vector<string> classes = FileManager::getClassesInGrade(grade);
        int studentCount = FileManager::countStudentsInGrade(grade);
        
        cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Grade Information" : "年级信息") << ":\n";
        cout << "═══════════════════════════════════════════════════════════════════\n";
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Grade Number: " : "  年级编号: ") << grade << endl;
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Number of Classes: " : "  班级数量: ") << classes.size() << endl;
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Total Students: " : "  学生总数: ") << studentCount << endl;
        
        if (!classes.empty()) {
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Classes in this Grade:" : "该年级的班级:") << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
            for (const string& className : classes) {
                int classStudentCount = FileManager::getStudentsInClass(grade, className).size();
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "  Class " : "  班级 ") << className << ": " << classStudentCount 
                     << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                        " students" : " 名学生") << endl;
            }
        }
        
        pause();
    }

    static void addClass() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "ADD NEW CLASS" : "添加新班级");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }

        string className = InputHelper::getString(LanguageManager::get("class_name"));

        if (FileManager::addClass(grade, className)) {
            cout << LanguageManager::get("success") << endl;
        } else {
            cout << LanguageManager::get("failed") << endl;
        }
        
        pause();
    }

    static void removeClass() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "REMOVE CLASS" : "删除班级");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }

        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "WARNING: This will delete ALL students in this class!\n" :
            "警告：这将删除该班级的所有学生！\n");
        
        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            if (FileManager::removeClass(grade, className)) {
                cout << LanguageManager::get("success") << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    static void viewClass() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "VIEW CLASS INFORMATION" : "查看班级信息");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }
        
        string className = selectClass(grade);
        if (className.empty()) { pause(); return; }

        vector<Student> students = FileManager::getAllStudentsInClass(grade, className);
        
        cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "Class Information" : "班级信息") << ":\n";
        cout << "═══════════════════════════════════════════════════════════════════\n";
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Grade: " : "  年级: ") << grade << endl;
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Class: " : "  班级: ") << className << endl;
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "  Number of Students: " : "  学生数量: ") << students.size() << endl;
        
        if (!students.empty()) {
            double classAverage = 0;
            double classWeightedAverage = 0;
            
            for (const Student& student : students) {
                classAverage += student.getAverageScore();
                classWeightedAverage += student.getWeightedAverage();
            }
            
            classAverage /= students.size();
            classWeightedAverage /= students.size();
            
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Class Average Score: " : "  班级平均分: ") 
                 << fixed << setprecision(2) << classAverage << endl;
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "  Class Weighted Average: " : "  班级加权平均分: ") 
                 << fixed << setprecision(2) << classWeightedAverage << endl;
            
            cout << "\n" << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Student List:" : "学生列表:") << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
            cout << setw(25) << left << (LanguageManager::getCurrentLanguage() == ENGLISH ? "Name" : "姓名")
                 << setw(8) << (LanguageManager::getCurrentLanguage() == ENGLISH ? "Gender" : "性别")
                 << setw(5) << (LanguageManager::getCurrentLanguage() == ENGLISH ? "Age" : "年龄")
                 << setw(10) << (LanguageManager::getCurrentLanguage() == ENGLISH ? "Avg Score" : "平均分")
                 << setw(15) << (LanguageManager::getCurrentLanguage() == ENGLISH ? "Weighted Avg" : "加权平均分") << endl;
            cout << "═══════════════════════════════════════════════════════════════════\n";
            
            for (const Student& student : students) {
                cout << setw(25) << left << student.getName()
                     << setw(8) << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                                   GENDER_STRINGS_EN[student.getGender()] : 
                                   GENDER_STRINGS_CN[student.getGender()])
                     << setw(5) << student.getAge()
                     << setw(10) << fixed << setprecision(2) << student.getAverageScore()
                     << setw(15) << fixed << setprecision(2) << student.getWeightedAverage()
                     << endl;
            }
        }
        
        pause();
    }

    static void graduateStudents() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "GRADUATE STUDENTS" : "模拟学生毕业");
        
        int grade = selectGrade();
        if (grade == -1) { pause(); return; }

        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "This will archive Grade " : "这将归档年级 ") << grade 
             << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                 " and remove it from active records.\n" : 
                 " 并将其从活动记录中移除。\n");
        
        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            if (FileManager::graduateStudents(grade)) {
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "✓ Grade " : "✓ 年级 ") << grade 
                     << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                         " graduated successfully!\n" : " 毕业模拟成功！\n");
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "Data backed up to: " : "数据已备份到: ") 
                     << FileManager::getBasePath() << "\\backup_grade_" << grade << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    static void backupAndDeleteAll() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "BACKUP AND DELETE ALL DATA" : "备份并删除所有数据");
        
        cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "⚠️  WARNING: This will create a backup and then DELETE ALL current data!\n" :
            "⚠️  警告：这将创建备份，然后删除所有当前数据！\n");
        
        if (InputHelper::getConfirmation(LanguageManager::get("confirm"))) {
            if (FileManager::backupAndDeleteAll()) {
                cout << LanguageManager::get("success") << endl;
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "Backup created in program directory." : "备份已创建在程序目录中。") << endl;
            } else {
                cout << LanguageManager::get("failed") << endl;
            }
        }
        
        pause();
    }

    static void restoreFromBackup() {
        clearScreen();
        printHeader(LanguageManager::getCurrentLanguage() == ENGLISH ? 
            "RESTORE FROM BACKUP" : "从备份恢复");
        
        if (FileManager::restoreFromBackup()) {
            cout << LanguageManager::get("success") << endl;
        } else {
            cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                "Restore failed or no backup found!" : "恢复失败或未找到备份！") << endl;
        }
        
        pause();
    }

    static void manageWeights() {
        while (true) {
            displayWeightSettings();
            int choice = InputHelper::getInt("", 0, SUBJECT_COUNT);
            
            if (choice == 0) {
                FileManager::saveWeights();
                cout << LanguageManager::get("weights_updated") << endl;
                pause();
                return;
            }
            
            if (choice >= 1 && choice <= SUBJECT_COUNT) {
                double newWeight;
                string subjectName = (LanguageManager::getCurrentLanguage() == ENGLISH) ? 
                                    SUBJECT_NAMES_EN[choice-1] : SUBJECT_NAMES_CN[choice-1];
                
                cout << LanguageManager::get("enter_weight") << subjectName 
                     << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                         " (current: " : " (当前: ") 
                     << fixed << setprecision(2) << subjectWeights[choice-1] << "): ";
                
                newWeight = InputHelper::getDouble("", 0, 5.0);
                
                subjectWeights[choice-1] = newWeight;
                cout << (LanguageManager::getCurrentLanguage() == ENGLISH ? 
                    "✓ Weight updated!\n" : "✓ 权重已更新！\n");
            }
        }
    }

private:
    static void inputStudentInfo(Student& student) {
        string name = InputHelper::getString(LanguageManager::get("enter_name"));
        
        cout << LanguageManager::get("select_gender");
        int genderChoice = InputHelper::getInt("", 1, 3);
        
        int age = InputHelper::getInt(LanguageManager::get("enter_age"), 10, 25);
        
        student.setName(name);
        student.setGender(static_cast<Gender>(genderChoice - 1));
        student.setAge(age);
    }

    static void inputScores(Student& student) {
        cout << LanguageManager::get("enter_scores");
        
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            string subjectName = (LanguageManager::getCurrentLanguage() == ENGLISH) ? 
                                SUBJECT_NAMES_EN[i] : SUBJECT_NAMES_CN[i];
            
            double score = InputHelper::getDouble(subjectName + ": ", 0, 100);
            student.setScore(static_cast<Subject>(i), score);
        }
    }

    static void updateStudentInfo(Student& student) {
        cout << LanguageManager::get("new_name") << student.getName() << "]: ";
        string name;
        getline(cin, name);
        if (!name.empty()) student.setName(name);
        
        cout << LanguageManager::get("new_age") << student.getAge() << "]: ";
        string ageStr;
        getline(cin, ageStr);
        if (!ageStr.empty()) {
            try {
                student.setAge(stoi(ageStr));
            } catch (...) {
                // Keep current age if invalid input
            }
        }
    }

    static void updateScores(Student& student) {
        cout << LanguageManager::get("update_scores");
        
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            string scoreStr;
            string subjectName = (LanguageManager::getCurrentLanguage() == ENGLISH) ? 
                                SUBJECT_NAMES_EN[i] : SUBJECT_NAMES_CN[i];
            
            cout << subjectName << " [" 
                 << fixed << setprecision(2) << student.getScore(static_cast<Subject>(i))
                 << "]: ";
            getline(cin, scoreStr);
            
            if (!scoreStr.empty()) {
                try {
                    double score = stod(scoreStr);
                    if (score >= 0 && score <= 100) {
                        student.setScore(static_cast<Subject>(i), score);
                    }
                } catch (...) {
                    // Keep current score if invalid input
                }
            }
        }
    }
};

// ===================== MAIN FUNCTION =====================
int main() {
    // 使用 SetConsoleOutputCP 设置控制台代码页为 UTF-8
    SetConsoleOutputCP(65001);
    // 使用 SetConsoleTitleA 避免字符编码问题
    SetConsoleTitleA("Student Management System v2.0");
    
    LanguageManager::initialize();
    LanguageManager::setLanguage(ENGLISH);
    
    cout << "═══════════════════════════════════════════════════════════════════\n";
    cout << "                STUDENT MANAGEMENT SYSTEM v2.0\n";
    cout << "═══════════════════════════════════════════════════════════════════\n\n";
    
    // Initialize base path (relative to program directory)
    FileManager::initializeBasePath();
    
    cout << "\nInitializing system...\n";
    
    if (!FileManager::initializeSystem()) {
        cout << "✗ Failed to initialize system! Exiting...\n";
        return 1;
    }
    
    cout << "✓ System initialized successfully!\n\n";
    
    int choice;
    bool running = true;
    
    while (running) {
        Menu::displayMainMenu();
        choice = InputHelper::getInt("", 1, 9);
        
        switch (choice) {
            case 1: { // Student Operations
                int studentChoice;
                bool studentMenu = true;
                
                while (studentMenu) {
                    Menu::displayStudentMenu();
                    studentChoice = InputHelper::getInt("", 1, 6);
                    
                    switch (studentChoice) {
                        case 1: Menu::addStudent(); break;
                        case 2: Menu::updateStudent(); break;
                        case 3: Menu::viewStudent(); break;
                        case 4: Menu::removeStudent(); break;
                        case 5: Menu::sortStudentsByWeightedAverage(); break;
                        case 6: studentMenu = false; break;
                    }
                }
                break;
            }
            
            case 2: { // Class Operations
                int classChoice;
                bool classMenu = true;
                
                while (classMenu) {
                    Menu::displayClassMenu();
                    classChoice = InputHelper::getInt("", 1, 4);
                    
                    switch (classChoice) {
                        case 1: Menu::addClass(); break;
                        case 2: Menu::removeClass(); break;
                        case 3: Menu::viewClass(); break;
                        case 4: classMenu = false; break;
                    }
                }
                break;
            }
            
            case 3: { // Grade Operations
                int gradeChoice;
                bool gradeMenu = true;
                
                while (gradeMenu) {
                    Menu::displayGradeMenu();
                    gradeChoice = InputHelper::getInt("", 1, 4);
                    
                    switch (gradeChoice) {
                        case 1: Menu::addGrade(); break;
                        case 2: Menu::removeGrade(); break;
                        case 3: Menu::viewGrade(); break;
                        case 4: gradeMenu = false; break;
                    }
                }
                break;
            }
            
            case 4: { // System Operations
                int systemChoice;
                bool systemMenu = true;
                
                while (systemMenu) {
                    Menu::displaySystemMenu();
                    systemChoice = InputHelper::getInt("", 1, 5);
                    
                    switch (systemChoice) {
                        case 1: Menu::graduateStudents(); break;
                        case 2: Menu::backupAndDeleteAll(); break;
                        case 3: Menu::restoreFromBackup(); break;
                        case 4: Menu::manageWeights(); break;
                        case 5: systemMenu = false; break;
                    }
                }
                break;
            }
            
            case 5: // View Statistics & Dashboard
                Menu::displayStatisticsDashboard();
                break;
                
            case 6: // Search Student (Global)
                Menu::searchStudentGlobal();
                break;
                
            case 7: // Export to CSV (Excel)
                Menu::exportToCSV();
                break;
                
            case 8: { // Language Settings
                int langChoice;
                bool langMenu = true;
                
                while (langMenu) {
                    Menu::displayLanguageMenu();
                    langChoice = InputHelper::getInt("", 1, 3);
                    
                    switch (langChoice) {
                        case 1: 
                            LanguageManager::setLanguage(ENGLISH);
                            cout << "✓ Language changed to English\n";
                            Menu::pause();
                            break;
                        case 2: 
                            LanguageManager::setLanguage(CHINESE);
                            cout << "✓ 语言已切换为中文\n";
                            Menu::pause();
                            break;
                        case 3: 
                            langMenu = false;
                            break;
                    }
                }
                break;
            }
                
            case 9: // Exit
                if (LanguageManager::getCurrentLanguage() == ENGLISH) {
                    cout << "\nThank you for using Student Management System v2.0!\n";
                } else {
                    cout << "\n感谢使用学生成绩管理系统 v2.0！\n";
                }
                running = false;
                break;
        }
    }
    
    return 0;
}
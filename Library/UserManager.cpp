#include "UserManager.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Library.h"
#include "Teacher.h"

namespace {

// 文件内辅助函数：字符串转 int / time_t
int toInt(const std::string& text)
{
    std::istringstream iss(text);
    int value = 0;
    iss >> value;
    return value;
}

std::time_t toTimeT(const std::string& text)
{
    std::istringstream iss(text);
    long long value = 0;
    iss >> value;
    return static_cast<std::time_t>(value);
}

}  // namespace

UserManager::UserManager() {}

UserManager::~UserManager()
{
    for (Student* user : users) {
        delete user;
    }
    users.clear();
}

bool UserManager::isValidMaxBorrow(int maxBorrow)
{
    return maxBorrow > 0 && maxBorrow <= 100;
}

bool UserManager::hasId(const std::string& id) const
{
    for (Student* user : users) {
        if (user->getStuId() == id) {
            return true;
        }
    }
    return false;
}

void UserManager::addDefaultUsers()
{
    for (Student* user : users) {
        delete user;
    }
    users.clear();

    Student* student = new Student();
    student->initStudent("2025001", "张三", "计算机学院", 3);
    users.push_back(student);

    Teacher* teacher = new Teacher();
    teacher->initTeacher("T2025001", "李老师", "计算机学院");
    users.push_back(teacher);

    std::cout << "默认用户加载完成。" << std::endl;
}

bool UserManager::addStudent(const std::string& id, const std::string& name,
                             const std::string& dep, int maxBorrow)
{
    if (id.empty() || name.empty() || dep.empty()) {
        std::cout << "添加失败：编号、姓名、院系不能为空。" << std::endl;
        return false;
    }
    if (!isValidMaxBorrow(maxBorrow)) {
        std::cout << "添加失败：最大借阅数量应在 1~100 之间。" << std::endl;
        return false;
    }
    if (hasId(id)) {
        std::cout << "添加失败：该编号已存在。" << std::endl;
        return false;
    }

    Student* student = new Student();
    student->initStudent(id, name, dep, maxBorrow);
    users.push_back(student);
    std::cout << "学生添加成功。" << std::endl;
    return true;
}

bool UserManager::addTeacher(const std::string& id, const std::string& name,
                             const std::string& dep, int maxBorrow)
{
    if (id.empty() || name.empty() || dep.empty()) {
        std::cout << "添加失败：编号、姓名、院系不能为空。" << std::endl;
        return false;
    }
    if (!isValidMaxBorrow(maxBorrow)) {
        std::cout << "添加失败：最大借阅数量应在 1~100 之间。" << std::endl;
        return false;
    }
    if (hasId(id)) {
        std::cout << "添加失败：该编号已存在。" << std::endl;
        return false;
    }

    Teacher* teacher = new Teacher();
    teacher->initTeacher(id, name, dep);
    teacher->setMaxBorrow(maxBorrow);
    users.push_back(teacher);
    std::cout << "教师添加成功。" << std::endl;
    return true;
}

Student* UserManager::findUser(const std::string& id) const
{
    for (Student* user : users) {
        if (user->getStuId() == id) {
            return user;
        }
    }
    return nullptr;
}

void UserManager::showUser(const std::string& id) const
{
    Student* user = findUser(id);
    if (user == nullptr) {
        std::cout << "未找到该用户。" << std::endl;
        return;
    }
    user->showStudentInfo();
}

void UserManager::showAllUsers() const
{
    std::cout << "\n===== 全部用户 =====" << std::endl;
    if (users.empty()) {
        std::cout << "暂无用户。" << std::endl;
        return;
    }
    for (Student* user : users) {
        user->showStudentInfo();
        std::cout << "-------------------------" << std::endl;
    }
}

void UserManager::showOverdueUsers() const
{
    std::time_t now = std::time(nullptr);
    int overdueCount = 0;
    double totalFine = 0.0;

    std::cout << "\n===== 逾期名单 =====" << std::endl;
    for (Student* user : users) {
        for (const BorrowRecord& record : user->getBorrowRecords()) {
            int overdueDays = calculateOverdueDays(record.dueTime, now);
            if (overdueDays <= 0) {
                continue;
            }
            double fine = calculateFine(record.dueTime, now, FINE_PER_DAY);
            ++overdueCount;
            totalFine += fine;
            std::cout << "用户: " << user->getStuName()
                      << "（" << user->getRole() << " " << user->getStuId()
                      << "）" << std::endl;
            std::cout << "  图书: " << record.bookName
                      << " | 条码: " << record.barcode
                      << " | ISBN: " << record.isbn << std::endl;
            std::cout << "  应还日期: " << formatDate(record.dueTime)
                      << "，已逾期 " << overdueDays << " 天，罚款 "
                      << fine << " 元" << std::endl;
        }
    }

    if (overdueCount == 0) {
        std::cout << "当前没有逾期记录。" << std::endl;
    }
    else {
        std::cout << "共 " << overdueCount << " 条逾期记录，合计罚款 "
                  << totalFine << " 元。" << std::endl;
    }
}

bool UserManager::editUser(const std::string& id, const std::string& newName,
                           const std::string& newDep, int newMaxBorrow)
{
    Student* user = findUser(id);
    if (user == nullptr) {
        std::cout << "未找到该用户。" << std::endl;
        return false;
    }
    if (newName.empty() || newDep.empty()) {
        std::cout << "修改失败：姓名、院系不能为空。" << std::endl;
        return false;
    }
    if (!isValidMaxBorrow(newMaxBorrow)) {
        std::cout << "修改失败：最大借阅数量应在 1~100 之间。" << std::endl;
        return false;
    }
    user->editInfo(newName, newDep, newMaxBorrow);
    std::cout << "用户信息修改成功。" << std::endl;
    return true;
}

bool UserManager::deleteUser(const std::string& id)
{
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getStuId() == id) {
            if ((*it)->hasBorrowedBooks()) {
                std::cout << "删除失败：该用户还有未归还的图书。" << std::endl;
                return false;
            }
            delete *it;
            users.erase(it);
            std::cout << "用户删除成功。" << std::endl;
            return true;
        }
    }
    std::cout << "未找到该用户，删除失败。" << std::endl;
    return false;
}

bool UserManager::loadFromFile(const std::string& filename, const Library& lib)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cout << "提示：未找到用户数据文件，将使用默认用户。" << std::endl;
        return false;
    }

    for (Student* user : users) {
        delete user;
    }
    users.clear();

    struct UserLine {
        int type;
        std::string id;
        std::string name;
        std::string dep;
        int maxBorrow;
        int loanDays;
    };

    struct BorrowLine {
        std::string userId;
        std::string barcode;
        std::string isbn;
        std::time_t borrowTime;
        std::time_t dueTime;
        int renewCount;
    };

    std::vector<UserLine> userLines;
    std::vector<BorrowLine> borrowLines;

    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> fields;
        std::string field;
        std::istringstream lineStream(line);
        while (std::getline(lineStream, field, '|')) {
            fields.push_back(field);
        }

        if (fields.size() >= 7 && fields[0] == "U") {
            UserLine item;
            item.type = toInt(fields[1]);
            item.id = fields[2];
            item.name = fields[3];
            item.dep = fields[4];
            item.maxBorrow = toInt(fields[5]);
            item.loanDays = toInt(fields[6]);
            if (!item.id.empty() && isValidMaxBorrow(item.maxBorrow) &&
                item.loanDays > 0) {
                userLines.push_back(item);
            }
        }
        else if (fields.size() >= 7 && fields[0] == "B") {
            // 新格式：B|userId|barcode|isbn|borrowTime|dueTime|renewCount
            BorrowLine item;
            item.userId = fields[1];
            item.barcode = fields[2];
            item.isbn = fields[3];
            item.borrowTime = toTimeT(fields[4]);
            item.dueTime = toTimeT(fields[5]);
            item.renewCount = toInt(fields[6]);
            if (!item.userId.empty() && !item.barcode.empty()) {
                borrowLines.push_back(item);
            }
        }
        else if (fields.size() >= 6 && fields[0] == "B") {
            // 旧格式：B|userId|isbn|borrowTime|dueTime|renewCount
            // 按 ISBN 找不到唯一副本时，改为该 ISBN 的第一册，完成数据迁移。
            BorrowLine item;
            item.userId = fields[1];
            item.isbn = fields[2];
            item.borrowTime = toTimeT(fields[3]);
            item.dueTime = toTimeT(fields[4]);
            item.renewCount = toInt(fields[5]);

            Book* book = lib.findByBarcode(item.isbn);
            if (book == nullptr) {
                book = lib.findFirstByIsbn(item.isbn);
            }
            if (book != nullptr) {
                item.barcode = book->getBarcode();
                item.isbn = book->getIsbn();
            }
            else {
                item.barcode = fields[2];
            }
            if (!item.userId.empty() && !item.barcode.empty()) {
                borrowLines.push_back(item);
            }
        }
    }
    inFile.close();

    if (userLines.empty()) {
        std::cout << "加载失败：用户文件没有有效记录。" << std::endl;
        return false;
    }

    for (const UserLine& item : userLines) {
        if (item.type == 2) {
            Teacher* teacher = new Teacher();
            teacher->initTeacher(item.id, item.name, item.dep);
            teacher->setMaxBorrow(item.maxBorrow);
            teacher->setLoanDays(item.loanDays);
            users.push_back(teacher);
        }
        else {
            Student* student = new Student();
            student->initStudent(item.id, item.name, item.dep, item.maxBorrow);
            student->setLoanDays(item.loanDays);
            users.push_back(student);
        }
    }

    for (const BorrowLine& item : borrowLines) {
        Student* user = findUser(item.userId);
        if (user == nullptr) {
            continue;
        }
        Book* book = lib.findByBarcode(item.barcode);
        std::string bookName = (book != nullptr)
            ? book->getBookName() : "未知图书";
        std::string isbn = (book != nullptr) ? book->getIsbn() : item.isbn;
        user->addBorrowRecord(item.barcode, isbn, bookName,
                              item.borrowTime, item.dueTime,
                              item.renewCount);
    }

    std::cout << "用户数据加载成功。" << std::endl;
    return true;
}

void UserManager::saveToFile(const std::string& filename) const
{
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cout << "保存用户数据失败：无法打开文件。" << std::endl;
        return;
    }

    for (Student* user : users) {
        int type = (user->getRole() == "教师") ? 2 : 1;
        outFile << "U|" << type << "|"
                << user->getStuId() << "|"
                << user->getStuName() << "|"
                << user->getDepartment() << "|"
                << user->getMaxBorrow() << "|"
                << user->getLoanDays() << std::endl;
    }

    for (Student* user : users) {
        for (const BorrowRecord& record : user->getBorrowRecords()) {
            outFile << "B|" << user->getStuId() << "|"
                    << record.barcode << "|"
                    << record.isbn << "|"
                    << record.borrowTime << "|"
                    << record.dueTime << "|"
                    << record.renewCount << std::endl;
        }
    }

    outFile.close();
    std::cout << "用户数据保存成功。" << std::endl;
}

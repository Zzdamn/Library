#include "Student.h"

#include <iostream>

Student::Student() : maxBorrow(3), loanDays(30), role("学生") {}

Student::~Student()
{
    // borrowBooks 中只保存条码、ISBN 和日期，不保存 Book*，
    // 因此这里不需要释放图书，也不会和 Library 重复释放。
    borrowBooks.clear();
}

void Student::initStudent(const std::string& id, const std::string& name,
                          const std::string& dep, int maxBor)
{
    stuId = id;
    stuName = name;
    department = dep;
    maxBorrow = maxBor;
    loanDays = 30;
    role = "学生";
    borrowBooks.clear();
}

std::string Student::getStuId() const { return stuId; }
std::string Student::getStuName() const { return stuName; }
std::string Student::getDepartment() const { return department; }
std::string Student::getRole() const { return role; }

std::string Student::getChannelName() const
{
    return role + "通道";
}

int Student::getMaxBorrow() const { return maxBorrow; }
int Student::getLoanDays() const { return loanDays; }

void Student::setMaxBorrow(int maxBor)
{
    if (maxBor > 0) {
        maxBorrow = maxBor;
    }
}

void Student::setLoanDays(int days)
{
    if (days > 0) {
        loanDays = days;
    }
}

void Student::editInfo(const std::string& newName, const std::string& newDep,
                       int newMaxBorrow)
{
    stuName = newName;
    department = newDep;
    setMaxBorrow(newMaxBorrow);
}

bool Student::canBorrowMore() const
{
    return borrowBooks.size() < static_cast<std::size_t>(maxBorrow);
}

void Student::addBorrowRecord(Book* book, int days, std::time_t now)
{
    if (book == nullptr) {
        return;
    }
    BorrowRecord record;
    record.barcode = book->getBarcode();
    record.isbn = book->getIsbn();
    record.bookName = book->getBookName();
    record.borrowTime = now;
    record.dueTime = now + static_cast<std::time_t>(days) * 24 * 60 * 60;
    borrowBooks.push_back(record);
}

void Student::addBorrowRecord(const std::string& barcode, const std::string& isbn,
                              const std::string& bookName,
                              std::time_t borrowTime, std::time_t dueTime,
                              int renewCount)
{
    BorrowRecord record;
    record.barcode = barcode;
    record.isbn = isbn;
    record.bookName = bookName;
    record.borrowTime = borrowTime;
    record.dueTime = dueTime;
    record.renewCount = renewCount;
    borrowBooks.push_back(record);
}

bool Student::hasBorrowed(const std::string& barcode) const
{
    for (const BorrowRecord& record : borrowBooks) {
        if (record.barcode == barcode) {
            return true;
        }
    }
    return false;
}

bool Student::findBorrowRecord(const std::string& barcode,
                               BorrowRecord& record) const
{
    for (const BorrowRecord& item : borrowBooks) {
        if (item.barcode == barcode) {
            record = item;
            return true;
        }
    }
    return false;
}

bool Student::removeBorrowRecord(const std::string& barcode, BorrowRecord& record)
{
    for (auto it = borrowBooks.begin(); it != borrowBooks.end(); ++it) {
        if (it->barcode == barcode) {
            record = *it;
            borrowBooks.erase(it);
            return true;
        }
    }
    return false;
}

bool Student::renewBorrowRecord(const std::string& barcode, int days)
{
    if (days <= 0) {
        return false;
    }
    for (BorrowRecord& record : borrowBooks) {
        if (record.barcode == barcode) {
            record.renewCount++;
            record.dueTime += static_cast<std::time_t>(days) * 24 * 60 * 60;
            return true;
        }
    }
    return false;
}

bool Student::hasBorrowedBooks() const
{
    return !borrowBooks.empty();
}

std::size_t Student::getBorrowCount() const
{
    return borrowBooks.size();
}

const std::vector<BorrowRecord>& Student::getBorrowRecords() const
{
    return borrowBooks;
}

bool Student::makeOverdue(const std::string& barcode, int days)
{
    if (days <= 0) {
        return false;
    }
    for (BorrowRecord& record : borrowBooks) {
        if (record.barcode == barcode) {
            // 把应还时间改到 days 天前，归还时就能看到逾期和罚款
            record.dueTime = std::time(nullptr)
                - static_cast<std::time_t>(days) * 24 * 60 * 60;
            return true;
        }
    }
    return false;
}

void Student::showStudentInfo() const
{
    std::cout << "\n===== 用户信息 =====" << std::endl;
    std::cout << "身份: " << role << std::endl;
    std::cout << (role == "教师" ? "工号: " : "学号: ") << stuId << std::endl;
    std::cout << "姓名: " << stuName << std::endl;
    std::cout << "院系: " << department << std::endl;
    std::cout << "最大借阅数量: " << maxBorrow << " 本" << std::endl;
    std::cout << "借阅期限: " << loanDays << " 天" << std::endl;
    std::cout << "当前已借: " << borrowBooks.size() << " 本" << std::endl;
    std::cout << "借阅列表:" << std::endl;

    if (borrowBooks.empty()) {
        std::cout << "  （暂无借阅）" << std::endl;
        return;
    }

    std::time_t now = std::time(nullptr);
    for (const BorrowRecord& record : borrowBooks) {
        std::cout << "  " << record.bookName
                  << " | 条码: " << record.barcode
                  << " | ISBN: " << record.isbn << std::endl;
        std::cout << "    借阅日期: " << formatDate(record.borrowTime)
                  << "，应还日期: " << formatDate(record.dueTime)
                  << "，已续借 " << record.renewCount << " 次";

        int overdueDays = calculateOverdueDays(record.dueTime, now);
        if (overdueDays > 0) {
            std::cout << "，已逾期 " << overdueDays << " 天"
                      << "，预计罚款 "
                      << calculateFine(record.dueTime, now, FINE_PER_DAY)
                      << " 元" << std::endl;
        }
        else {
            std::cout << "，状态: 正常" << std::endl;
        }
    }
}

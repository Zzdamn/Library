#include "Student.h"

#include <cstddef>
#include <iostream>

Student::Student() : maxBorrow(3), role("学生") {}

Student::~Student()
{
    // borrowBooks 中保存的是 Library 管理的图书指针，
    // 这里只清空容器，不能 delete，否则会和 Library 重复释放。
    borrowBooks.clear();
}

void Student::initStudent(const std::string& id, const std::string& name,
                          const std::string& dep, int maxBor)
{
    stuId = id;
    stuName = name;
    department = dep;
    maxBorrow = maxBor;
    role = "学生";
    borrowBooks.clear();
}

std::string Student::getStuId() const { return stuId; }
std::string Student::getRole() const { return role; }

std::string Student::getChannelName() const
{
    return role + "通道";
}

void Student::editInfo(const std::string& newName, const std::string& newDep)
{
    stuName = newName;
    department = newDep;
}

bool Student::canBorrowMore() const
{
    return borrowBooks.size() < static_cast<std::size_t>(maxBorrow);
}

void Student::addBorrowRecord(Book* book)
{
    borrowBooks.push_back(book);
}

bool Student::hasBorrowed(const std::string& isbn) const
{
    for (const Book* book : borrowBooks) {
        if (book->getIsbn() == isbn) {
            return true;
        }
    }
    return false;
}

bool Student::removeBorrowRecord(const std::string& isbn)
{
    for (auto it = borrowBooks.begin(); it != borrowBooks.end(); ++it) {
        if ((*it)->getIsbn() == isbn) {
            borrowBooks.erase(it);
            return true;
        }
    }
    return false;
}

void Student::showStudentInfo() const
{
    std::cout << "\n===== 用户信息 =====" << std::endl;
    std::cout << "身份: " << role << std::endl;
    std::cout << "编号: " << stuId << std::endl;
    std::cout << "姓名: " << stuName << std::endl;
    std::cout << "院系: " << department << std::endl;
    std::cout << "最大借阅数量: " << maxBorrow << " 本" << std::endl;
    std::cout << "当前已借: " << borrowBooks.size() << " 本" << std::endl;
    std::cout << "借阅列表:" << std::endl;
    for (const Book* book : borrowBooks) {
        std::cout << "  " << book->getBookName()
                  << " | ISBN: " << book->getIsbn() << std::endl;
    }
}

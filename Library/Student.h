#pragma once

#include <cstddef>
#include <ctime>
#include <string>
#include <vector>

#include "Book.h"
#include "BorrowRecord.h"

// ============================================================
// 借阅人基类 Student：
// - 保存借阅人信息、借阅记录和借阅期限；
// - 借还的校验与状态变更由 Library 统一完成；
// - 借阅记录以 barcode 为键，isbn 只作为书目信息保存。
// ============================================================
class Student {
protected:
    std::string stuId;              // 学号 / 工号
    std::string stuName;            // 姓名
    std::string department;         // 院系
    int maxBorrow;                  // 最大可借数量
    int loanDays;                   // 借阅期限（天）
    std::string role;               // 身份："学生" 或 "教师"
    std::vector<BorrowRecord> borrowBooks; // 借阅记录，保存 barcode/ISBN/日期

public:
    Student();
    virtual ~Student();             // 用 Student* 删除 Teacher 对象时需要虚析构

    void initStudent(const std::string& id, const std::string& name,
                     const std::string& dep, int maxBor);

    std::string getStuId() const;
    std::string getStuName() const;
    std::string getDepartment() const;
    std::string getRole() const;
    std::string getChannelName() const; // 返回 "学生通道" / "教师通道"

    int getMaxBorrow() const;
    int getLoanDays() const;
    void setMaxBorrow(int maxBor);
    void setLoanDays(int days);

    void editInfo(const std::string& newName, const std::string& newDep,
                  int newMaxBorrow);

    // 以下函数供 Library 在借书、还书时调用
    bool canBorrowMore() const;                       // 是否还没达到上限
    void addBorrowRecord(Book* book, int loanDays, std::time_t now);
    void addBorrowRecord(const std::string& barcode, const std::string& isbn,
                         const std::string& bookName,
                         std::time_t borrowTime, std::time_t dueTime,
                         int renewCount = 0);
    bool hasBorrowed(const std::string& barcode) const;  // 是否借过这一册
    bool findBorrowRecord(const std::string& barcode, BorrowRecord& record) const;
    bool removeBorrowRecord(const std::string& barcode, BorrowRecord& record);
    bool renewBorrowRecord(const std::string& barcode, int days); // 续借一次
    bool hasBorrowedBooks() const;
    std::size_t getBorrowCount() const;
    const std::vector<BorrowRecord>& getBorrowRecords() const;

    // 答辩演示用：把某条借阅记录的应还时间改到过去，制造逾期
    bool makeOverdue(const std::string& barcode, int days);

    void showStudentInfo() const;
};

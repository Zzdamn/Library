#pragma once

#include <string>
#include <vector>

#include "Book.h"

// ============================================================
// 借阅人基类 Student：保存借阅人信息和借阅记录
// 借还的校验与计数由 Library 统一完成，本类只负责记录数据。
// ============================================================
class Student {
protected:
    std::string stuId;              // 学号 / 工号
    std::string stuName;            // 姓名
    std::string department;         // 院系
    int maxBorrow;                  // 最大可借数量
    std::string role;               // 身份："学生" 或 "教师"
    std::vector<Book*> borrowBooks; // 借阅记录，只保存指针，不负责释放图书

public:
    Student();
    virtual ~Student();             // 用 Student* 删除 Teacher 对象时需要虚析构

    void initStudent(const std::string& id, const std::string& name,
                     const std::string& dep, int maxBor);

    std::string getStuId() const;
    std::string getRole() const;
    std::string getChannelName() const; // 返回 "学生通道" / "教师通道"

    void editInfo(const std::string& newName, const std::string& newDep);

    // 以下函数供 Library 在借书、还书时调用
    bool canBorrowMore() const;                       // 是否还没达到上限
    void addBorrowRecord(Book* book);                 // 添加一条借阅记录
    bool hasBorrowed(const std::string& isbn) const;  // 是否借过这本书
    bool removeBorrowRecord(const std::string& isbn); // 删除一条借阅记录

    void showStudentInfo() const;
};

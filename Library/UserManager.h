#pragma once

#include <string>
#include <vector>

#include "Student.h"

class Library;

// ============================================================
// 用户管理类：统一管理学生、教师以及他们的借阅记录
// 负责用户的增删改查，以及 users_data.txt 的保存和加载
// ============================================================
class UserManager {
private:
    std::vector<Student*> users;

    bool hasId(const std::string& id) const;
    static bool isValidMaxBorrow(int maxBorrow);

public:
    UserManager();
    ~UserManager();

    void addDefaultUsers();

    bool addStudent(const std::string& id, const std::string& name,
                    const std::string& dep, int maxBorrow);
    bool addTeacher(const std::string& id, const std::string& name,
                    const std::string& dep, int maxBorrow);

    Student* findUser(const std::string& id) const;
    void showUser(const std::string& id) const;
    void showAllUsers() const;
    void showOverdueUsers() const;   // 扩展功能：逾期名单

    bool editUser(const std::string& id, const std::string& newName,
                  const std::string& newDep, int newMaxBorrow);
    bool deleteUser(const std::string& id);

    // 先加载图书，再加载用户，才能把借阅记录里的 barcode/ISBN 对应到实体书
    bool loadFromFile(const std::string& filename, const Library& lib);
    void saveToFile(const std::string& filename) const;
};

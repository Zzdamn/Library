#pragma once

#include "Student.h"

// ============================================================
// 教师类：继承自 Student，复用借阅人信息和借阅记录，
// 只修改身份标识和最大借阅数量（10 本）。
// ============================================================
class Teacher : public Student {
public:
    Teacher();
    void initTeacher(const std::string& id, const std::string& name,
                     const std::string& dep);
};

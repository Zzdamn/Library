#include "Teacher.h"

Teacher::Teacher()
{
    maxBorrow = 10;
    loanDays = 60;
    role = "教师";
}

void Teacher::initTeacher(const std::string& id, const std::string& name,
                          const std::string& dep)
{
    // 复用基类的初始化逻辑，再覆盖教师专属的数据
    initStudent(id, name, dep, 10);
    loanDays = 60;
    role = "教师";
}

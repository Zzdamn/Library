#include <iostream>
#include <string>
#include <vector>

#include <windows.h>

#include "Book.h"
#include "Library.h"
#include "Student.h"
#include "Teacher.h"

// 打印主菜单：main 只负责菜单、调度和打印
void printMenu()
{
    std::cout << "\n===== 图书借阅管理系统 =====" << std::endl;
    std::cout << "1. 添加新资源" << std::endl;
    std::cout << "2. 增加馆藏数量" << std::endl;
    std::cout << "3. 按 ISBN 查询图书" << std::endl;
    std::cout << "4. 显示全部馆藏" << std::endl;
    std::cout << "5. 减少馆藏数量" << std::endl;
    std::cout << "6. 删除资源" << std::endl;
    std::cout << "7. 学生借书" << std::endl;
    std::cout << "8. 学生还书" << std::endl;
    std::cout << "9. 查看学生借阅信息" << std::endl;
    std::cout << "10. 教师借书" << std::endl;
    std::cout << "11. 教师还书" << std::endl;
    std::cout << "12. 查看教师借阅信息" << std::endl;
    std::cout << "13. 添加学生/教师" << std::endl;
    std::cout << "14. 修改用户信息" << std::endl;
    std::cout << "15. 修改图书信息" << std::endl;
    std::cout << "16. 显示全部用户" << std::endl;
    std::cout << "0. 退出系统" << std::endl;
}

int main()
{
    // 控制台使用 UTF-8，保证中文正常显示
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Library lib;

    // 借阅人统一用基类指针保存，便于菜单 16 遍历学生和教师
    std::vector<Student*> users;

    Student* stu = new Student();
    stu->initStudent("2025001", "张三", "计算机学院", 3);
    users.push_back(stu);

    Teacher* tea = new Teacher();
    tea->initTeacher("T2025001", "李老师", "计算机学院");
    users.push_back(tea);

    // 先尝试从文件加载；文件不存在或格式不正确时使用默认样例数据
    if (!lib.loadFromFile("library_data.txt")) {
        lib.loadDefaultData();
    }

    int choice = -1;
    while (true) {
        printMenu();
        std::cout << "请输入选项: ";

        // 防止输入字母导致 cin 失效、菜单死循环
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "输入无效，请重新选择！" << std::endl;
            continue;
        }

        if (choice == 0) {
            break;
        }

        std::string isbn;
        std::string name;
        std::string pub;
        int num = 0;
        int type = 0;
        double price = 0.0;

        switch (choice) {
        case 1: {
            std::cout << "请选择资源类型（1-普通图书 2-杂志 3-电子书）: ";
            std::cin >> type;
            std::cout << "请输入 ISBN: ";
            std::cin >> isbn;
            std::cout << "请输入书名: ";
            std::cin >> name;
            std::cout << "请输入出版社: ";
            std::cin >> pub;
            std::cout << "请输入价格: ";
            std::cin >> price;
            std::cout << "请输入初始数量: ";
            std::cin >> num;

            if (type == 1) {
                int page = 0;
                std::cout << "请输入页数: ";
                std::cin >> page;
                GeneralBook* gb = new GeneralBook();
                gb->initGeneralBook(name, isbn, pub, price, num, page);
                lib.addResource(gb);
            }
            else if (type == 2) {
                std::string issue;
                std::cout << "请输入期号: ";
                std::cin >> issue;
                Magazine* mg = new Magazine();
                mg->initMagazine(name, isbn, pub, price, num, issue);
                lib.addResource(mg);
            }
            else if (type == 3) {
                double fileSize = 0.0;
                std::string format;
                std::cout << "请输入文件大小（MB）: ";
                std::cin >> fileSize;
                std::cout << "请输入文件格式: ";
                std::cin >> format;
                EBook* eb = new EBook();
                eb->initEBook(name, isbn, pub, price, num, fileSize, format);
                lib.addResource(eb);
            }
            else {
                std::cout << "资源类型无效！" << std::endl;
            }
            break;
        }

        case 2:
            std::cout << "请输入 ISBN: ";
            std::cin >> isbn;
            std::cout << "请输入增加数量: ";
            std::cin >> num;
            lib.addResourceCount(isbn, num);
            break;

        case 3:
            std::cout << "请输入 ISBN: ";
            std::cin >> isbn;
            lib.showResource(isbn);
            break;

        case 4:
            lib.showAllResources();
            break;

        case 5:
            std::cout << "请输入 ISBN: ";
            std::cin >> isbn;
            std::cout << "请输入减少数量: ";
            std::cin >> num;
            lib.reduceResourceCount(isbn, num);
            break;

        case 6:
            std::cout << "请输入 ISBN: ";
            std::cin >> isbn;
            lib.deleteResource(isbn);
            break;

        case 7:
            std::cout << "请输入要借阅的 ISBN: ";
            std::cin >> isbn;
            lib.borrowResource(isbn, *stu);
            break;

        case 8:
            std::cout << "请输入要归还的 ISBN: ";
            std::cin >> isbn;
            lib.returnResource(isbn, *stu);
            break;

        case 9:
            stu->showStudentInfo();
            break;

        case 10:
            std::cout << "请输入要借阅的 ISBN: ";
            std::cin >> isbn;
            lib.borrowResource(isbn, *tea);
            break;

        case 11:
            std::cout << "请输入要归还的 ISBN: ";
            std::cin >> isbn;
            lib.returnResource(isbn, *tea);
            break;

        case 12:
            tea->showStudentInfo();
            break;

        case 13: {
            int userType = 0;
            std::cout << "请选择用户类型（1-学生 2-教师）: ";
            std::cin >> userType;

            std::string uid;
            std::string uname;
            std::string udep;
            std::cout << "请输入编号: ";
            std::cin >> uid;
            std::cout << "请输入姓名: ";
            std::cin >> uname;
            std::cout << "请输入院系: ";
            std::cin >> udep;

            if (userType == 1) {
                Student* newStu = new Student();
                newStu->initStudent(uid, uname, udep, 3);
                users.push_back(newStu);
                std::cout << "学生添加成功。" << std::endl;
            }
            else if (userType == 2) {
                Teacher* newTea = new Teacher();
                newTea->initTeacher(uid, uname, udep);
                users.push_back(newTea);
                std::cout << "教师添加成功。" << std::endl;
            }
            else {
                std::cout << "用户类型无效！" << std::endl;
            }
            break;
        }

        case 14: {
            std::string editId;
            std::cout << "请输入要修改的用户编号: ";
            std::cin >> editId;

            std::string newName;
            std::string newDep;
            std::cout << "请输入新姓名: ";
            std::cin >> newName;
            std::cout << "请输入新院系: ";
            std::cin >> newDep;

            bool found = false;
            for (Student* user : users) {
                if (user->getStuId() == editId) {
                    user->editInfo(newName, newDep);
                    found = true;
                    break;
                }
            }
            if (found) {
                std::cout << "用户信息修改成功。" << std::endl;
            }
            else {
                std::cout << "未找到该用户。" << std::endl;
            }
            break;
        }

        case 15: {
            std::string editIsbn;
            std::cout << "请输入要修改的 ISBN: ";
            std::cin >> editIsbn;

            std::string newName;
            std::string newPub;
            double newPrice = 0.0;
            std::cout << "请输入新书名: ";
            std::cin >> newName;
            std::cout << "请输入新出版社: ";
            std::cin >> newPub;
            std::cout << "请输入新价格: ";
            std::cin >> newPrice;

            lib.editResource(editIsbn, newName, newPub, newPrice);
            break;
        }

        case 16:
            std::cout << "\n===== 全部用户 =====" << std::endl;
            for (Student* user : users) {
                user->showStudentInfo();
            }
            break;

        default:
            std::cout << "输入无效，请重新选择！" << std::endl;
            break;
        }
    }

    // 退出前保存馆藏数据
    lib.saveToFile("library_data.txt");

    // 释放动态创建的借阅人对象
    for (Student* user : users) {
        delete user;
    }
    users.clear();

    std::cout << "系统已退出。" << std::endl;
    return 0;
}

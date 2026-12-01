#include <iostream>
#include <string>
#include <vector>

#include <windows.h>

#include "Book.h"
#include "Library.h"
#include "Student.h"
#include "UserManager.h"

// 读取一整行文本，支持书名、作者、姓名中的空格
std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string text;
    std::getline(std::cin >> std::ws, text);
    return text;
}

// 读取整数，输入非数字时提示重输
int readInt(const std::string& prompt)
{
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(10000, '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效，请输入数字。" << std::endl;
    }
}

// 读取小数，输入非数字时提示重输
double readDouble(const std::string& prompt)
{
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(10000, '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "输入无效，请输入数字。" << std::endl;
    }
}

// 打印主菜单：main 只负责菜单、调度和打印
void printMenu()
{
    std::cout << "\n===== 图书借阅管理系统 =====" << std::endl;
    std::cout << "1. 添加一册新资源" << std::endl;
    std::cout << "2. 按 ISBN 增加馆藏数量（自动生成条码）" << std::endl;
    std::cout << "3. 按条码号查询图书" << std::endl;
    std::cout << "4. 显示全部馆藏" << std::endl;
    std::cout << "5. 按 ISBN 减少馆藏数量" << std::endl;
    std::cout << "6. 按条码号删除一册" << std::endl;
    std::cout << "7. 学生借书" << std::endl;
    std::cout << "8. 学生还书" << std::endl;
    std::cout << "9. 查看学生借阅信息" << std::endl;
    std::cout << "10. 教师借书" << std::endl;
    std::cout << "11. 教师还书" << std::endl;
    std::cout << "12. 查看教师借阅信息" << std::endl;
    std::cout << "13. 添加学生/教师" << std::endl;
    std::cout << "14. 修改用户信息" << std::endl;
    std::cout << "15. 按条码号修改图书信息" << std::endl;
    std::cout << "16. 显示全部用户" << std::endl;
    std::cout << "17. 删除用户" << std::endl;
    std::cout << "18. 模拟逾期（答辩演示）" << std::endl;
    std::cout << "19. 按书名/作者查询" << std::endl;
    std::cout << "20. 续借" << std::endl;
    std::cout << "21. 馆藏统计" << std::endl;
    std::cout << "22. 逾期名单" << std::endl;
    std::cout << "23. 按 ISBN 查看所有副本" << std::endl;
    std::cout << "0. 退出系统" << std::endl;
}

// 按用户编号借书，并校验用户身份；借还的键是 barcode
void borrowForUser(Library& lib, UserManager& users, const std::string& role)
{
    std::string userId = readLine("请输入" + role + "编号: ");
    Student* user = users.findUser(userId);
    if (user == nullptr) {
        std::cout << "未找到该用户。" << std::endl;
        return;
    }
    if (user->getRole() != role) {
        std::cout << "该编号不是" << role << "。" << std::endl;
        return;
    }
    std::string barcode = readLine("请输入要借阅的图书条码号: ");
    lib.borrowResource(barcode, *user);
}

// 按用户编号还书，并校验用户身份
void returnForUser(Library& lib, UserManager& users, const std::string& role)
{
    std::string userId = readLine("请输入" + role + "编号: ");
    Student* user = users.findUser(userId);
    if (user == nullptr) {
        std::cout << "未找到该用户。" << std::endl;
        return;
    }
    if (user->getRole() != role) {
        std::cout << "该编号不是" << role << "。" << std::endl;
        return;
    }
    std::string barcode = readLine("请输入要归还的图书条码号: ");
    lib.returnResource(barcode, *user);
}

// 按用户编号查看借阅信息
void showUserFor(UserManager& users, const std::string& role)
{
    std::string userId = readLine("请输入" + role + "编号: ");
    Student* user = users.findUser(userId);
    if (user == nullptr) {
        std::cout << "未找到该用户。" << std::endl;
        return;
    }
    if (user->getRole() != role) {
        std::cout << "该编号不是" << role << "。" << std::endl;
        return;
    }
    user->showStudentInfo();
}

int main()
{
    // 控制台使用 UTF-8，保证中文正常显示
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    Library lib;
    UserManager users;

    // 先加载图书，再加载用户：用户借阅记录里的 barcode/ISBN 需要对应到实体书
    if (!lib.loadFromFile("library_data.txt")) {
        lib.loadDefaultData();
    }
    if (!users.loadFromFile("users_data.txt", lib)) {
        users.addDefaultUsers();
    }

    while (true) {
        printMenu();
        int choice = readInt("请输入选项: ");

        if (choice == 0) {
            break;
        }

        switch (choice) {
        case 1: {
            int type = readInt("请选择资源类型（1-普通图书 2-杂志 3-电子书）: ");
            std::string isbn = readLine("请输入 ISBN: ");
            std::string barcode = readLine("请输入这一册的条码号: ");
            std::string name = readLine("请输入书名: ");
            std::string author = readLine("请输入作者: ");
            std::string pub = readLine("请输入出版社: ");
            double price = readDouble("请输入价格: ");

            if (type == 1) {
                int page = readInt("请输入页数: ");
                lib.addResource(new GeneralBook(name, isbn, author, pub,
                                                barcode, price, page));
            }
            else if (type == 2) {
                std::string issue = readLine("请输入期号: ");
                lib.addResource(new Magazine(name, isbn, author, pub,
                                             barcode, price, issue));
            }
            else if (type == 3) {
                double fileSize = readDouble("请输入文件大小（MB）: ");
                std::string format = readLine("请输入文件格式: ");
                lib.addResource(new EBook(name, isbn, author, pub,
                                          barcode, price, fileSize, format));
            }
            else {
                std::cout << "资源类型无效！" << std::endl;
            }
            break;
        }

        case 2: {
            std::string isbn = readLine("请输入要增加馆藏的 ISBN: ");
            std::vector<Book*> copies = lib.findAllByIsbn(isbn);
            if (copies.empty()) {
                std::cout << "未找到 ISBN 为 " << isbn << " 的资源。" << std::endl;
                break;
            }

            int available = 0;
            for (Book* book : copies) {
                if (book->isAvailable()) {
                    ++available;
                }
            }
            std::cout << "该 ISBN 当前有 " << copies.size()
                      << " 册，可借 " << available << " 册。" << std::endl;

            int num = readInt("请输入增加数量: ");
            lib.addCopiesByIsbn(isbn, num);
            break;
        }

        case 3: {
            std::string barcode = readLine("请输入图书条码号: ");
            lib.showResource(barcode);
            break;
        }

        case 4:
            lib.showAllResources();
            break;

        case 5: {
            std::string isbn = readLine("请输入要减少馆藏的 ISBN: ");
            int num = readInt("请输入减少数量: ");
            lib.reduceCopiesByIsbn(isbn, num);
            break;
        }

        case 6: {
            std::string barcode = readLine("请输入要删除的图书条码号: ");
            lib.deleteResource(barcode);
            break;
        }

        case 7:
            borrowForUser(lib, users, "学生");
            break;

        case 8:
            returnForUser(lib, users, "学生");
            break;

        case 9:
            showUserFor(users, "学生");
            break;

        case 10:
            borrowForUser(lib, users, "教师");
            break;

        case 11:
            returnForUser(lib, users, "教师");
            break;

        case 12:
            showUserFor(users, "教师");
            break;

        case 13: {
            int type = readInt("请选择用户类型（1-学生 2-教师）: ");
            std::string id = readLine("请输入编号: ");
            std::string name = readLine("请输入姓名: ");
            std::string dep = readLine("请输入院系: ");
            int maxBorrow = readInt("请输入最大借阅数量: ");

            if (type == 1) {
                users.addStudent(id, name, dep, maxBorrow);
            }
            else if (type == 2) {
                users.addTeacher(id, name, dep, maxBorrow);
            }
            else {
                std::cout << "用户类型无效！" << std::endl;
            }
            break;
        }

        case 14: {
            std::string id = readLine("请输入要修改的用户编号: ");
            std::string newName = readLine("请输入新姓名: ");
            std::string newDep = readLine("请输入新院系: ");
            int newMaxBorrow = readInt("请输入新的最大借阅数量: ");
            users.editUser(id, newName, newDep, newMaxBorrow);
            break;
        }

        case 15: {
            std::string barcode = readLine("请输入要修改的图书条码号: ");
            std::string newName = readLine("请输入新书名: ");
            std::string newAuthor = readLine("请输入新作者: ");
            std::string newPub = readLine("请输入新出版社: ");
            double newPrice = readDouble("请输入新价格: ");
            lib.editResource(barcode, newName, newAuthor, newPub, newPrice);
            break;
        }

        case 16:
            users.showAllUsers();
            break;

        case 17: {
            std::string id = readLine("请输入要删除的用户编号: ");
            users.deleteUser(id);
            break;
        }

        case 18: {
            std::string userId = readLine("请输入用户编号: ");
            std::string barcode = readLine("请输入要模拟逾期的图书条码号: ");
            int days = readInt("请输入模拟逾期天数: ");

            Student* user = users.findUser(userId);
            if (user == nullptr) {
                std::cout << "未找到该用户。" << std::endl;
            }
            else if (!user->hasBorrowed(barcode)) {
                std::cout << "该用户没有借阅这一册。" << std::endl;
            }
            else if (user->makeOverdue(barcode, days)) {
                std::cout << "已将该借阅记录的应还日期改到 " << days
                          << " 天前，请执行还书查看逾期罚款。" << std::endl;
            }
            else {
                std::cout << "模拟逾期失败：天数必须大于 0。" << std::endl;
            }
            break;
        }

        case 19: {
            std::string keyword = readLine("请输入书名或作者关键词: ");
            lib.searchResources(keyword);
            break;
        }

        case 20: {
            std::string userId = readLine("请输入用户编号: ");
            Student* user = users.findUser(userId);
            if (user == nullptr) {
                std::cout << "未找到该用户。" << std::endl;
                break;
            }
            std::string barcode = readLine("请输入要续借的图书条码号: ");
            lib.renewResource(barcode, *user);
            break;
        }

        case 21:
            lib.showStatistics();
            break;

        case 22:
            users.showOverdueUsers();
            break;

        case 23: {
            std::string isbn = readLine("请输入 ISBN: ");
            lib.showResourcesByIsbn(isbn);
            break;
        }

        default:
            std::cout << "输入无效，请重新选择！" << std::endl;
            break;
        }
    }

    // 退出前保存图书和用户数据
    lib.saveToFile("library_data.txt");
    users.saveToFile("users_data.txt");

    std::cout << "系统已退出。" << std::endl;
    return 0;
}

#pragma once

#include <string>
#include <vector>

#include "Book.h"

class Student;  // 前向声明，Library.cpp 中再包含 Student.h

// ============================================================
// 图书馆类：组合多个 Book 对象，统一管理馆藏和借还业务
// main 只通过本类提供的接口完成操作，不直接操作 Book 子类。
// ============================================================
class Library {
private:
    std::vector<Book*> resourceList;  // 组合关系：图书馆拥有所有图书资源

public:
    Library();
    ~Library();                       // 析构时统一释放所有图书对象

    // 传入的 Book* 由 Library 接管，调用方不要再 delete
    void addResource(Book* res);

    bool addResourceCount(const std::string& isbn, int num);
    Book* findResource(const std::string& isbn) const;
    void showResource(const std::string& isbn) const;
    void showAllResources() const;
    bool reduceResourceCount(const std::string& isbn, int num);
    bool editResource(const std::string& isbn, const std::string& newName,
                      const std::string& newAuthor,
                      const std::string& newPub, double newPrice);
    bool deleteResource(const std::string& isbn);

    // 扩展功能：按书名/作者模糊查询、馆藏统计
    void searchResources(const std::string& keyword) const;
    void showStatistics() const;

    // 借书 / 还书 / 续借业务统一封装在 Library 中
    bool borrowResource(const std::string& isbn, Student& user);
    bool returnResource(const std::string& isbn, Student& user);
    bool renewResource(const std::string& isbn, Student& user);

    // 文件持久化
    bool loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;
    void loadDefaultData();           // 文件不存在或格式错误时加载样例数据
};

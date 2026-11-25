#pragma once

#include <string>
#include <vector>

#include "Book.h"

class Student;  // 前向声明，Library.cpp 中再包含 Student.h

// ============================================================
// 图书馆类：组合多个“实体馆藏” Book 对象
//
// 关键约定：
// - 每个 Book* 是一册实体书，barcode 唯一；
// - 同一 ISBN/书名允许多册，借还/续借按 barcode 定位；
// - 馆藏“种数”按 ISBN 去重，“册数”按 Book* 个数统计。
// ============================================================
class Library {
private:
    std::vector<Book*> resourceList;  // 组合关系：图书馆拥有所有实体馆藏

public:
    Library();
    ~Library();                       // 析构时统一释放所有图书对象

    // 传入的 Book* 由 Library 接管，调用方不要再 delete
    void addResource(Book* res);

    // 按 ISBN 复制 num 册，自动生成不重复的新 barcode
    bool addCopiesByIsbn(const std::string& isbn, int num);

    // 按 barcode 精确定位一册
    Book* findByBarcode(const std::string& barcode) const;

    // 按 ISBN 找第一册 / 全部副本
    Book* findFirstByIsbn(const std::string& isbn) const;
    std::vector<Book*> findAllByIsbn(const std::string& isbn) const;

    void showResource(const std::string& barcode) const;
    void showResourcesByIsbn(const std::string& isbn) const;
    void showAllResources() const;

    // 按 ISBN 减少可借副本；已借出的副本不会被删除
    bool reduceCopiesByIsbn(const std::string& isbn, int num);

    // 按 barcode 修改/删除某一册
    bool editResource(const std::string& barcode, const std::string& newName,
                      const std::string& newAuthor,
                      const std::string& newPub, double newPrice);
    bool deleteResource(const std::string& barcode);

    // 扩展功能：按书名/作者模糊查询、馆藏统计
    void searchResources(const std::string& keyword) const;
    void showStatistics() const;

    // 借书 / 还书 / 续借业务统一封装在 Library 中
    bool borrowResource(const std::string& barcode, Student& user);
    bool returnResource(const std::string& barcode, Student& user);
    bool renewResource(const std::string& barcode, Student& user);

    // 文件持久化
    bool loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;
    void loadDefaultData();           // 文件不存在或格式错误时加载样例数据
};

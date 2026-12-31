#ifndef USER_H
#define USER_H
#include <string>

class User {
protected:
    int userId;
    std::string name;
    std::string area;
    static int totalUsers;
public:
    User();
    User(int id, const std::string& n, const std::string& a);
    virtual ~User();
    virtual void displayInfo() const = 0;
    virtual std::string getRole() const = 0;
    int getUserId() const;
    std::string getName() const;
    std::string getArea() const;
    static int getTotalUsers();
};
#endif

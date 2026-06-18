#ifndef USER_HPP
#define USER_HPP

#include "Cart.hpp"
#include <string>

class User {
protected:
    int id;
    std::string username;

public:
    User();
    User(int id, const std::string& username);
    virtual ~User();

    int getId() const;
    std::string getUsername() const;

    virtual std::string getRole() const = 0;
};

class Customer : public User {
private:
    Cart cart;

public:
    Customer();
    Customer(int id, const std::string& username);

    Cart& getCart();
    const Cart& getCart() const;
    std::string getRole() const override;
};

class Admin : public User {
public:
    Admin();
    Admin(int id, const std::string& username);

    std::string getRole() const override;
};

#endif

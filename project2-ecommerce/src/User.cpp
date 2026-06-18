#include "User.hpp"

using namespace std;

User::User() : id(0), username("") {}
User::User(int id, const string& username) : id(id), username(username) {}
User::~User() {}

int User::getId() const { return id; }
string User::getUsername() const { return username; }

Customer::Customer() : User() {}
Customer::Customer(int id, const string& username) : User(id, username) {}

Cart& Customer::getCart() { return cart; }
const Cart& Customer::getCart() const { return cart; }
string Customer::getRole() const { return "Customer"; }

Admin::Admin() : User() {}
Admin::Admin(int id, const string& username) : User(id, username) {}
string Admin::getRole() const { return "Admin"; }

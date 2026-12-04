#pragma once
#include <string>
#include <iostream>
#include <memory>
using namespace std;

class User {
protected:
	string username;
	string passwordHash;
	string role;

	string hashPassword(const string& pwd) const;
public:
	User(const string& uname, const string& pwd, const string& r);
	virtual ~User() = default;

	virtual void showMenu() const = 0; // чисто виртуальная функция
	string getUsername() const;
	string getRole() const;
	bool checkPassword(const string& pwd) const;
	string getPasswordHash() const;
	void setPasswordHash(const string& hash);
	virtual string serialize() const = 0;

	friend ostream& operator<<(ostream& os, const User& user);
	friend istream& operator>>(istream& is, User& user);
};

class Employee : public User {
protected:
	double salary;
public:
	Employee(const string& uname, const string& pwd, const string& r, double sal);
	void showMenu() const override;
	string serialize() const override;
};

class Admin : public Employee {
public:
	Admin(const string& uname, const string& pwd, double sal);
	void showMenu() const override;
	string serialize() const override;
};

class Manager : public Employee {
public:
	Manager(const string& uname, const string& pwd, double sal);
	void showMenu() const override;
	string serialize() const override;
};

class Client : public User {
protected:
	string phoneNumber;
public:
	Client(const string& uname, const string& pwd, const string& phone);
	void showMenu() const override;
	string serialize() const override;
};

namespace TravelAgency {

	class UserFactory {
	public:
		static unique_ptr<User> createClient(const string& uname, const string& pwd, const string& phone);
		static unique_ptr<User> createEmployee(const string& role, const string& uname, const string& pwd, double salary);
	};

} // namespace TravelAgency
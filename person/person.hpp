#pragma once
#include<string>


class Person {
public:
	Person() = delete;
	Person(const std::string& fam_name, const std::string& name,
		const std::string& patronymic, unsigned int passport);
	Person(const Person& src) = default;
	~Person() = default;
private:
	std::string fam_name_;
	std::string name_;
	std::string patronymic_;
	//или string?
	unsigned int passport_ = 0;
};
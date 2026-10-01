#include "person.hpp"

Person::Person(const std::string& fam_name, const std::string& name,
    const std::string& patronymic, unsigned int passport)
    :fam_name_(fam_name)
    , name_(name)
    , patronymic_(patronymic)
    , passport_(passport){
}
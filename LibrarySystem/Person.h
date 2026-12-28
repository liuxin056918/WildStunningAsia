#ifndef PERSON_H
#define PERSON_H
#include <string>

class Person {
    std::string id_, name_, password_;
public:
    Person(const std::string& id, const std::string& name, const std::string& password);
    virtual ~Person() = default;            
    virtual std::string role() const = 0;   //   说明身份
    virtual std::string info() const;          //展示默认数据，还有拓展
    const std::string& getId() const;
    bool checkPassword(const std::string& password) const;
    std::string record() const;                 
};
#endif

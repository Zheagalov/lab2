#pragma once
#include <iostream>
#include <string>
class STUDENT {
private:
    std::string name;
    std::string group;
    std::string* subjects;
    int* grades;
    int count;
public:
    STUDENT();
    STUDENT(std::string name, std::string group, int count);
    STUDENT(const STUDENT& other);
    ~STUDENT();
    STUDENT& operator=(const STUDENT& other);
    void setName(const std::string& value);
    void setGroup(const std::string& value);
    void setCount(int value);
    void setSubject(int index, const std::string& value);
    void setGrade(int index, int value);
    std::string getName() const;
    std::string getGroup() const;
    int getCount() const;
    std::string getSubject(int index) const;
    int getGrade(int index) const;
    double average() const;
    bool hasBadGrade() const;
    friend std::istream& operator>>(std::istream& in, STUDENT& s);
    friend std::ostream& operator<<(std::ostream& out, const STUDENT& s);
};

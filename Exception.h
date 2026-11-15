#pragma once
#include <exception>
#include <string>

class CustomException : public std::exception {
private:
    std::string m_msg;
public:
    explicit CustomException(const std::string& message) : m_msg("[ОШИБКА]: " + message) {}
    const char* what() const noexcept override {
        return m_msg.c_str();
    }
};

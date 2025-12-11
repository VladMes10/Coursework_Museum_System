/**
 * @file Visitor.hpp
 * @brief Клас відвідувача музею
 * 
 * Реалізує сутність відвідувача музею.
 * Демонструє: успадкування, поліморфізм, інкапсуляцію.
 */

#ifndef VISITOR_HPP
#define VISITOR_HPP

#include "IMuseumEntity.hpp"
#include <string>
#include <vector>
#include <sstream>
#include <cstdio>
#include <iomanip>
#include <ctime>
#include <iomanip>

/**
 * @brief Тип відвідувача (для системи знижок)
 */
enum class VisitorType {
    REGULAR,    // Звичайний відвідувач
    STUDENT,    // Студент
    PENSIONER,  // Пенсіонер
    CHILD,      // Дитина
    VIP,        // VIP-відвідувач
    GROUP       // Груповий квиток
};

/**
 * @brief Конвертує тип відвідувача в рядок
 */
inline std::string visitorTypeToString(VisitorType type) {
    switch (type) {
        case VisitorType::REGULAR: return "Звичайний";
        case VisitorType::STUDENT: return "Студент";
        case VisitorType::PENSIONER: return "Пенсіонер";
        case VisitorType::CHILD: return "Дитина";
        case VisitorType::VIP: return "VIP";
        case VisitorType::GROUP: return "Групова";
        default: return "Звичайний";
    }
}

/**
 * @brief Конвертує рядок у тип відвідувача
 */
inline VisitorType stringToVisitorType(const std::string& str) {
    if (str == "REGULAR" || str == "regular" || str == "Звичайний") return VisitorType::REGULAR;
    if (str == "STUDENT" || str == "student" || str == "Студент") return VisitorType::STUDENT;
    if (str == "PENSIONER" || str == "pensioner" || str == "Пенсіонер") return VisitorType::PENSIONER;
    if (str == "CHILD" || str == "child" || str == "Дитина") return VisitorType::CHILD;
    if (str == "VIP" || str == "vip" || str == "VIP") return VisitorType::VIP;
    if (str == "GROUP" || str == "group" || str == "Групова") return VisitorType::GROUP;
    return VisitorType::REGULAR;
}

/**
 * @brief Конвертує тип у API рядок
 */
inline std::string visitorTypeToApiString(VisitorType type) {
    switch (type) {
        case VisitorType::REGULAR: return "REGULAR";
        case VisitorType::STUDENT: return "STUDENT";
        case VisitorType::PENSIONER: return "PENSIONER";
        case VisitorType::CHILD: return "CHILD";
        case VisitorType::VIP: return "VIP";
        case VisitorType::GROUP: return "GROUP";
        default: return "REGULAR";
    }
}

/**
 * @brief Клас відвідувача музею
 * 
 * Представляє відвідувача музею з можливістю відстеження екскурсій.
 */
class Visitor : public IMuseumEntity {
private:
    int id_;                      // Унікальний ідентифікатор
    std::string name_;            // Повне ім'я
    std::string email_;           // Email
    std::string phone_;           // Телефон
    VisitorType type_;            // Тип відвідувача
    std::string registrationDate_;// Дата реєстрації
    std::vector<int> tourIds_;    // ID екскурсій, на які записаний
    int visitCount_;              // Кількість відвідувань
    
    static int nextId_;

public:
    /**
     * @brief Конструктор за замовчуванням
     */
    Visitor()
        : id_(++nextId_), name_(""), email_(""), phone_(""),
          type_(VisitorType::REGULAR), visitCount_(0) {
        time_t now = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        registrationDate_ = buf;
    }
    
    /**
     * @brief Параметризований конструктор
     */
    Visitor(const std::string& name, const std::string& email,
            const std::string& phone, VisitorType type = VisitorType::REGULAR)
        : id_(++nextId_), name_(name), email_(email), phone_(phone),
          type_(type), visitCount_(0) {
        time_t now = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        registrationDate_ = buf;
    }
    
    /**
     * @brief Конструктор з ID
     */
    Visitor(int id, const std::string& name, const std::string& email,
            const std::string& phone, VisitorType type,
            const std::string& registrationDate, int visitCount)
        : id_(id), name_(name), email_(email), phone_(phone),
          type_(type), registrationDate_(registrationDate),
          visitCount_(visitCount) {
        if (id >= nextId_) nextId_ = id + 1;
    }
    
    ~Visitor() override = default;
    
    Visitor(const Visitor&) = default;
    Visitor& operator=(const Visitor&) = default;
    Visitor(Visitor&&) noexcept = default;
    Visitor& operator=(Visitor&&) noexcept = default;
    
    // --- Реалізація інтерфейсу IMuseumEntity ---
    
    int getId() const override { return id_; }
    
    std::string getName() const override { return name_; }
    
    void setName(const std::string& name) override { name_ = name; }
    
    std::string getDescription() const override {
        return "Відвідувач: " + name_ + " (" + visitorTypeToString(type_) + ")";
    }
    
    bool isValid() const override {
        return !name_.empty() && !email_.empty();
    }
    
    std::string getInfo() const override {
        std::ostringstream oss;
        oss << "Відвідувач: " << name_ << "\n"
            << "Email: " << email_ << "\n"
            << "Телефон: " << phone_ << "\n"
            << "Тип: " << visitorTypeToString(type_) << "\n"
            << "Дата реєстрації: " << registrationDate_ << "\n"
            << "Кількість відвідувань: " << visitCount_;
        return oss.str();
    }
    
    std::string toJson() const override {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << id_ << ","
            << "\"name\":\"" << name_ << "\","
            << "\"email\":\"" << email_ << "\","
            << "\"phone\":\"" << phone_ << "\","
            << "\"type\":\"" << visitorTypeToApiString(type_) << "\","
            << "\"typeName\":\"" << visitorTypeToString(type_) << "\","
            << "\"registrationDate\":\"" << registrationDate_ << "\","
            << "\"visitCount\":" << visitCount_ << ","
            << "\"tourIds\":[";
        
        for (size_t i = 0; i < tourIds_.size(); ++i) {
            if (i > 0) oss << ",";
            oss << tourIds_[i];
        }
        oss << "]}";
        return oss.str();
    }
    
    // --- Специфічні методи відвідувача ---
    
    std::string getEmail() const { return email_; }
    void setEmail(const std::string& email) { email_ = email; }
    
    std::string getPhone() const { return phone_; }
    void setPhone(const std::string& phone) { phone_ = phone; }
    
    VisitorType getType() const { return type_; }
    void setType(VisitorType type) { type_ = type; }
    
    std::string getRegistrationDate() const { return registrationDate_; }
    
    int getVisitCount() const { return visitCount_; }
    void incrementVisitCount() { ++visitCount_; }
    
    /**
     * @brief Отримати знижку на основі типу відвідувача
     * @return Відсоток знижки (0-100)
     */
    double getDiscount() const {
        switch (type_) {
            case VisitorType::STUDENT: return 50.0;
            case VisitorType::PENSIONER: return 50.0;
            case VisitorType::CHILD: return 100.0; // Безкоштовно
            case VisitorType::VIP: return 0.0;     // Повна вартість, але привілеї
            case VisitorType::GROUP: return 20.0;
            default: return 0.0;
        }
    }
    
    // --- Методи роботи з екскурсіями ---
    
    void addTour(int tourId) {
        if (std::find(tourIds_.begin(), tourIds_.end(), tourId) == tourIds_.end()) {
            tourIds_.push_back(tourId);
        }
    }
    
    void removeTour(int tourId) {
        auto it = std::find(tourIds_.begin(), tourIds_.end(), tourId);
        if (it != tourIds_.end()) {
            tourIds_.erase(it);
        }
    }
    
    bool isRegisteredForTour(int tourId) const {
        return std::find(tourIds_.begin(), tourIds_.end(), tourId) != tourIds_.end();
    }
    
    const std::vector<int>& getTourIds() const { return tourIds_; }

private:
    static std::string escapeJson(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.length(); ++i) {
            unsigned char c = str[i];
            
            if (c == '"') {
                result += "\\\"";
            } else if (c == '\\') {
                result += "\\\\";
            } else if (c == '\n') {
                result += "\\n";
            } else if (c == '\r') {
                result += "\\r";
            } else if (c == '\t') {
                result += "\\t";
            } else if (c < 32) {
                // Управління символи
                char buf[7];
                snprintf(buf, sizeof(buf), "\\u%04x", (int)c);
                result += buf;
            } else if (c < 128) {
                // ASCII символи - просто додаємо
                result += c;
            } else {
                // UTF-8 символи - просто додаємо как є (браузер декодує)
                result += c;
            }
        }
        return result;
    }
};

inline int Visitor::nextId_ = 0;

#endif // VISITOR_HPP

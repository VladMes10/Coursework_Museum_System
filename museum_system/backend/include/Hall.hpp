/**
 * @file Hall.hpp
 * @brief Клас залу музею
 * 
 * Реалізує сутність виставкового залу.
 * Демонструє: агрегацію (зал містить колекцію експонатів), 
 * композицію з об'єктами-значеннями, поліморфізм.
 */

#ifndef HALL_HPP
#define HALL_HPP

#include "IMuseumEntity.hpp"
#include "Exhibit.hpp"
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
#include <cstdio>

/**
 * @brief Тип залу музею
 */
enum class HallType {
    PERMANENT,    // Постійна експозиція
    TEMPORARY,    // Тимчасова виставка
    RESTORATION,  // Реставраційний зал
    STORAGE       // Сховище
};

/**
 * @brief Конвертує тип залу в рядок
 */
inline std::string hallTypeToString(HallType type) {
    switch (type) {
        case HallType::PERMANENT: return "Постійна експозиція";
        case HallType::TEMPORARY: return "Тимчасова виставка";
        case HallType::RESTORATION: return "Реставраційний зал";
        case HallType::STORAGE: return "Сховище";
        default: return "Невідомо";
    }
}

/**
 * @brief Конвертує рядок у тип залу
 */
inline HallType stringToHallType(const std::string& str) {
    if (str == "PERMANENT" || str == "permanent" || str == "Постійна експозиція") return HallType::PERMANENT;
    if (str == "TEMPORARY" || str == "temporary" || str == "Тимчасова виставка") return HallType::TEMPORARY;
    if (str == "RESTORATION" || str == "restoration" || str == "Реставраційний зал") return HallType::RESTORATION;
    if (str == "STORAGE" || str == "storage" || str == "Сховище") return HallType::STORAGE;
    return HallType::PERMANENT;
}

/**
 * @brief Конвертує тип залу в рядок API
 */
inline std::string hallTypeToApiString(HallType type) {
    switch (type) {
        case HallType::PERMANENT: return "PERMANENT";
        case HallType::TEMPORARY: return "TEMPORARY";
        case HallType::RESTORATION: return "RESTORATION";
        case HallType::STORAGE: return "STORAGE";
        default: return "PERMANENT";
    }
}

/**
 * @brief Клас виставкового залу музею
 * 
 * Представляє зал музею з агрегацією експонатів.
 * Зал може містити багато експонатів (відношення агрегації).
 */
class Hall : public IMuseumEntity {
private:
    int id_;                      // Унікальний ідентифікатор
    std::string name_;            // Назва залу
    std::string description_;     // Опис залу
    int floor_;                   // Поверх
    int capacity_;                // Максимальна кількість експонатів
    HallType type_;               // Тип залу
    double area_;                 // Площа в кв. метрах
    bool isOpen_;                 // Чи відкритий для відвідування
    
    // Агрегація: зал містить посилання на експонати (не володіє ними)
    std::vector<int> exhibitIds_; // ID експонатів у залі
    
    static int nextId_;           // Лічильник ID

public:
    /**
     * @brief Конструктор за замовчуванням
     */
    Hall() 
        : id_(++nextId_), name_(""), description_(""), floor_(1),
          capacity_(50), type_(HallType::PERMANENT), area_(100.0), isOpen_(true) {}
    
    /**
     * @brief Параметризований конструктор
     */
    Hall(const std::string& name, const std::string& description,
         int floor, int capacity, HallType type = HallType::PERMANENT,
         double area = 100.0)
        : id_(++nextId_), name_(name), description_(description),
          floor_(floor), capacity_(capacity), type_(type),
          area_(area), isOpen_(true) {}
    
    /**
     * @brief Конструктор з ID (для завантаження з БД)
     */
    Hall(int id, const std::string& name, const std::string& description,
         int floor, int capacity, HallType type, double area, bool isOpen)
        : id_(id), name_(name), description_(description),
          floor_(floor), capacity_(capacity), type_(type),
          area_(area), isOpen_(isOpen) {
        if (id >= nextId_) nextId_ = id + 1;
    }
    
    ~Hall() override = default;
    
    Hall(const Hall&) = default;
    Hall& operator=(const Hall&) = default;
    Hall(Hall&&) noexcept = default;
    Hall& operator=(Hall&&) noexcept = default;
    
    // --- Реалізація інтерфейсу IMuseumEntity ---
    
    int getId() const override { return id_; }
    
    std::string getName() const override { return name_; }
    
    void setName(const std::string& name) override { name_ = name; }
    
    std::string getDescription() const override { return description_; }
    
    bool isValid() const override {
        return !name_.empty() && capacity_ > 0 && floor_ > 0;
    }
    
    std::string getInfo() const override {
        std::ostringstream oss;
        oss << "Зал: " << name_ << "\n"
            << "Поверх: " << floor_ << "\n"
            << "Тип: " << hallTypeToString(type_) << "\n"
            << "Площа: " << area_ << " кв.м\n"
            << "Місткість: " << capacity_ << " експонатів\n"
            << "Експонатів зараз: " << exhibitIds_.size() << "\n"
            << "Статус: " << (isOpen_ ? "Відкритий" : "Закритий");
        return oss.str();
    }
    
    std::string toJson() const override {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << id_ << ","
            << "\"name\":\"" << name_ << "\","
            << "\"description\":\"" << description_ << "\","
            << "\"floor\":" << floor_ << ","
            << "\"capacity\":" << capacity_ << ","
            << "\"type\":\"" << hallTypeToApiString(type_) << "\","
            << "\"typeName\":\"" << hallTypeToString(type_) << "\","
            << "\"area\":" << std::fixed << std::setprecision(1) << area_ << ","
            << "\"isOpen\":" << (isOpen_ ? "true" : "false") << ","
            << "\"exhibitCount\":" << exhibitIds_.size() << ","
            << "\"exhibitIds\":[";
        
        for (size_t i = 0; i < exhibitIds_.size(); ++i) {
            if (i > 0) oss << ",";
            oss << exhibitIds_[i];
        }
        oss << "]}";
        return oss.str();
    }
    
    // --- Специфічні методи залу ---
    
    int getFloor() const { return floor_; }
    void setFloor(int floor) { floor_ = floor; }
    
    int getCapacity() const { return capacity_; }
    void setCapacity(int capacity) { capacity_ = capacity; }
    
    HallType getType() const { return type_; }
    void setType(HallType type) { type_ = type; }
    
    double getArea() const { return area_; }
    void setArea(double area) { area_ = area; }
    
    bool getIsOpen() const { return isOpen_; }
    void setIsOpen(bool isOpen) { isOpen_ = isOpen; }
    
    void setDescription(const std::string& desc) { description_ = desc; }
    
    /**
     * @brief Відкриває зал для відвідування
     */
    void open() { isOpen_ = true; }
    
    /**
     * @brief Закриває зал
     */
    void close() { isOpen_ = false; }
    
    // --- Методи роботи з експонатами (агрегація) ---
    
    /**
     * @brief Додає експонат до залу
     * @param exhibitId ID експонату
     * @return true якщо експонат успішно додано
     */
    bool addExhibit(int exhibitId) {
        if (exhibitIds_.size() >= static_cast<size_t>(capacity_)) {
            return false; // Зал переповнений
        }
        if (std::find(exhibitIds_.begin(), exhibitIds_.end(), exhibitId) != exhibitIds_.end()) {
            return false; // Експонат вже є в залі
        }
        exhibitIds_.push_back(exhibitId);
        return true;
    }
    
    /**
     * @brief Видаляє експонат із залу
     * @param exhibitId ID експонату
     * @return true якщо експонат успішно видалено
     */
    bool removeExhibit(int exhibitId) {
        auto it = std::find(exhibitIds_.begin(), exhibitIds_.end(), exhibitId);
        if (it != exhibitIds_.end()) {
            exhibitIds_.erase(it);
            return true;
        }
        return false;
    }
    
    /**
     * @brief Перевіряє чи є експонат у залі
     */
    bool hasExhibit(int exhibitId) const {
        return std::find(exhibitIds_.begin(), exhibitIds_.end(), exhibitId) != exhibitIds_.end();
    }
    
    /**
     * @brief Повертає кількість експонатів у залі
     */
    size_t getExhibitCount() const { return exhibitIds_.size(); }
    
    /**
     * @brief Повертає ID всіх експонатів у залі
     */
    const std::vector<int>& getExhibitIds() const { return exhibitIds_; }
    
    /**
     * @brief Перевіряє чи є вільне місце в залі
     */
    bool hasSpace() const { return exhibitIds_.size() < static_cast<size_t>(capacity_); }
    
    /**
     * @brief Повертає кількість вільних місць
     */
    int getFreeSpace() const { return capacity_ - static_cast<int>(exhibitIds_.size()); }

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

inline int Hall::nextId_ = 0;

#endif // HALL_HPP

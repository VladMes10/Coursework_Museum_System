/**
 * @file Exhibit.hpp
 * @brief Клас експонату музею
 * 
 * Реалізує сутність експонату з повною інкапсуляцією даних.
 * Демонструє: успадкування від абстрактного класу, перевизначення методів.
 */

#ifndef EXHIBIT_HPP
#define EXHIBIT_HPP

#include "IMuseumEntity.hpp"
#include <string>
#include <ctime>
#include <sstream>
#include <cstdio>
#include <iomanip>
#include <iomanip>

/**
 * @brief Перелік категорій експонатів
 */
enum class ExhibitCategory {
    PAINTING,      // Живопис
    SCULPTURE,     // Скульптура
    ARTIFACT,      // Артефакт
    DOCUMENT,      // Документ
    PHOTOGRAPH,    // Фотографія
    JEWELRY,       // Ювелірні вироби
    WEAPON,        // Зброя
    CLOTHING,      // Одяг
    FURNITURE,     // Меблі
    OTHER          // Інше
};

/**
 * @brief Конвертує категорію в рядок для відображення
 * @param category Категорія експонату
 * @return Назва категорії українською
 */
inline std::string categoryToString(ExhibitCategory category) {
    switch (category) {
        case ExhibitCategory::PAINTING: return "Живопис";
        case ExhibitCategory::SCULPTURE: return "Скульптура";
        case ExhibitCategory::ARTIFACT: return "Артефакт";
        case ExhibitCategory::DOCUMENT: return "Документ";
        case ExhibitCategory::PHOTOGRAPH: return "Фотографія";
        case ExhibitCategory::JEWELRY: return "Ювелірні вироби";
        case ExhibitCategory::WEAPON: return "Зброя";
        case ExhibitCategory::CLOTHING: return "Одяг";
        case ExhibitCategory::FURNITURE: return "Меблі";
        default: return "Інше";
    }
}

/**
 * @brief Конвертує рядок у категорію
 * @param str Рядок з назвою категорії
 * @return Відповідна категорія
 */
inline ExhibitCategory stringToCategory(const std::string& str) {
    if (str == "PAINTING" || str == "painting" || str == "Живопис") return ExhibitCategory::PAINTING;
    if (str == "SCULPTURE" || str == "sculpture" || str == "Скульптура") return ExhibitCategory::SCULPTURE;
    if (str == "ARTIFACT" || str == "artifact" || str == "Артефакт") return ExhibitCategory::ARTIFACT;
    if (str == "DOCUMENT" || str == "document" || str == "Документ") return ExhibitCategory::DOCUMENT;
    if (str == "PHOTOGRAPH" || str == "photograph" || str == "Фотографія") return ExhibitCategory::PHOTOGRAPH;
    if (str == "JEWELRY" || str == "jewelry" || str == "Ювелірні вироби") return ExhibitCategory::JEWELRY;
    if (str == "WEAPON" || str == "weapon" || str == "Зброя") return ExhibitCategory::WEAPON;
    if (str == "CLOTHING" || str == "clothing" || str == "Одяг") return ExhibitCategory::CLOTHING;
    if (str == "FURNITURE" || str == "furniture" || str == "Меблі") return ExhibitCategory::FURNITURE;
    if (str == "OTHER" || str == "other" || str == "Інше") return ExhibitCategory::OTHER;
    return ExhibitCategory::OTHER;
}

/**
 * @brief Конвертує категорію в рядок для API
 */
inline std::string categoryToApiString(ExhibitCategory category) {
    switch (category) {
        case ExhibitCategory::PAINTING: return "PAINTING";
        case ExhibitCategory::SCULPTURE: return "SCULPTURE";
        case ExhibitCategory::ARTIFACT: return "ARTIFACT";
        case ExhibitCategory::DOCUMENT: return "DOCUMENT";
        case ExhibitCategory::PHOTOGRAPH: return "PHOTOGRAPH";
        case ExhibitCategory::JEWELRY: return "JEWELRY";
        case ExhibitCategory::WEAPON: return "WEAPON";
        case ExhibitCategory::CLOTHING: return "CLOTHING";
        case ExhibitCategory::FURNITURE: return "FURNITURE";
        default: return "OTHER";
    }
}

/**
 * @brief Клас експонату музею
 * 
 * Представляє окремий експонат з усіма його характеристиками.
 * Реалізує інтерфейс IMuseumEntity.
 */
class Exhibit : public IMuseumEntity {
private:
    // Інкапсульовані дані експонату
    int id_;                    // Унікальний ідентифікатор
    std::string name_;          // Назва експонату
    std::string description_;   // Опис експонату
    std::string author_;        // Автор/творець
    int creationYear_;          // Рік створення
    ExhibitCategory category_;  // Категорія
    double value_;              // Оціночна вартість
    std::string acquisitionDate_; // Дата надходження до музею
    int hallId_;                // ID залу, де знаходиться (0 - не призначено)
    std::string imageUrl_;      // URL зображення

    static int nextId_;         // Лічильник для генерації ID

public:
    /**
     * @brief Конструктор за замовчуванням
     */
    Exhibit() 
        : id_(++nextId_), name_(""), description_(""), author_("Невідомий"),
          creationYear_(0), category_(ExhibitCategory::OTHER), value_(0.0),
          acquisitionDate_(""), hallId_(0), imageUrl_("") {}
    
    /**
     * @brief Параметризований конструктор
     */
    Exhibit(const std::string& name, const std::string& description,
            const std::string& author, int creationYear,
            ExhibitCategory category, double value = 0.0)
        : id_(++nextId_), name_(name), description_(description),
          author_(author), creationYear_(creationYear),
          category_(category), value_(value), hallId_(0), imageUrl_("") {
        // Встановлюємо поточну дату як дату надходження
        time_t now = time(nullptr);
        char buf[11];
        strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&now));
        acquisitionDate_ = buf;
    }
    
    /**
     * @brief Конструктор з ID (для завантаження з БД)
     */
    Exhibit(int id, const std::string& name, const std::string& description,
            const std::string& author, int creationYear,
            ExhibitCategory category, double value, int hallId,
            const std::string& acquisitionDate, const std::string& imageUrl = "")
        : id_(id), name_(name), description_(description),
          author_(author), creationYear_(creationYear),
          category_(category), value_(value), hallId_(hallId),
          acquisitionDate_(acquisitionDate), imageUrl_(imageUrl) {
        if (id >= nextId_) nextId_ = id + 1;
    }
    
    // Деструктор за замовчуванням
    ~Exhibit() override = default;
    
    // Копіювання та переміщення
    Exhibit(const Exhibit&) = default;
    Exhibit& operator=(const Exhibit&) = default;
    Exhibit(Exhibit&&) noexcept = default;
    Exhibit& operator=(Exhibit&&) noexcept = default;
    
    // --- Реалізація інтерфейсу IMuseumEntity ---
    
    int getId() const override { return id_; }
    
    std::string getName() const override { return name_; }
    
    void setName(const std::string& name) override { name_ = name; }
    
    std::string getDescription() const override { return description_; }
    
    /**
     * @brief Перевіряє валідність даних експонату
     * @return true якщо назва не порожня та рік створення валідний
     */
    bool isValid() const override {
        return !name_.empty() && creationYear_ >= -5000 && creationYear_ <= 2100;
    }
    
    /**
     * @brief Отримує форматовану інформацію про експонат
     * @return Текстовий опис експонату
     */
    std::string getInfo() const override {
        std::ostringstream oss;
        oss << "Експонат: " << name_ << "\n"
            << "Автор: " << author_ << "\n"
            << "Рік створення: " << creationYear_ << "\n"
            << "Категорія: " << categoryToString(category_) << "\n"
            << "Опис: " << description_;
        return oss.str();
    }
    
    /**
     * @brief Серіалізує експонат у JSON
     * @return JSON рядок
     */
    std::string toJson() const override {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << id_ << ","
            << "\"name\":\"" << name_ << "\","
            << "\"description\":\"" << description_ << "\","
            << "\"author\":\"" << author_ << "\","
            << "\"creationYear\":" << creationYear_ << ","
            << "\"category\":\"" << categoryToApiString(category_) << "\","
            << "\"categoryName\":\"" << categoryToString(category_) << "\","
            << "\"value\":" << std::fixed << std::setprecision(2) << value_ << ","
            << "\"hallId\":" << hallId_ << ","
            << "\"acquisitionDate\":\"" << acquisitionDate_ << "\","
            << "\"imageUrl\":\"" << imageUrl_ << "\""
            << "}";
        return oss.str();
    }
    
    // --- Специфічні методи експонату ---
    
    std::string getAuthor() const { return author_; }
    void setAuthor(const std::string& author) { author_ = author; }
    
    int getCreationYear() const { return creationYear_; }
    void setCreationYear(int year) { creationYear_ = year; }
    
    ExhibitCategory getCategory() const { return category_; }
    void setCategory(ExhibitCategory category) { category_ = category; }
    
    double getValue() const { return value_; }
    void setValue(double value) { value_ = value; }
    
    std::string getAcquisitionDate() const { return acquisitionDate_; }
    void setAcquisitionDate(const std::string& date) { acquisitionDate_ = date; }
    
    int getHallId() const { return hallId_; }
    void setHallId(int hallId) { hallId_ = hallId; }
    
    std::string getImageUrl() const { return imageUrl_; }
    void setImageUrl(const std::string& url) { imageUrl_ = url; }
    
    void setDescription(const std::string& desc) { description_ = desc; }
    
    /**
     * @brief Перевіряє чи експонат призначено до залу
     * @return true якщо експонат має призначений зал
     */
    bool isAssignedToHall() const { return hallId_ > 0; }

private:
    /**
     * @brief Екранує спеціальні символи для JSON
     */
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

// Ініціалізація статичного лічильника
inline int Exhibit::nextId_ = 0;

#endif // EXHIBIT_HPP

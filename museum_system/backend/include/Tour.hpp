/**
 * @file Tour.hpp
 * @brief Клас екскурсії музею
 * 
 * Реалізує сутність екскурсії.
 * Демонструє: агрегацію (екскурсія включає зали та відвідувачів),
 * композицію, поліморфізм.
 */

#ifndef TOUR_HPP
#define TOUR_HPP

#include "IMuseumEntity.hpp"
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdio>

/**
 * @brief Статус екскурсії
 */
enum class TourStatus {
    SCHEDULED,   // Запланована
    IN_PROGRESS, // Триває
    COMPLETED,   // Завершена
    CANCELLED    // Скасована
};

/**
 * @brief Конвертує статус у рядок
 */
inline std::string tourStatusToString(TourStatus status) {
    switch (status) {
        case TourStatus::SCHEDULED: return "Запланована";
        case TourStatus::IN_PROGRESS: return "Триває";
        case TourStatus::COMPLETED: return "Завершена";
        case TourStatus::CANCELLED: return "Скасована";
        default: return "Невідомо";
    }
}

/**
 * @brief Конвертує рядок у статус
 */
inline TourStatus stringToTourStatus(const std::string& str) {
    if (str == "SCHEDULED" || str == "scheduled" || str == "Запланована") return TourStatus::SCHEDULED;
    if (str == "IN_PROGRESS" || str == "in_progress" || str == "Триває") return TourStatus::IN_PROGRESS;
    if (str == "COMPLETED" || str == "completed" || str == "Завершена") return TourStatus::COMPLETED;
    if (str == "CANCELLED" || str == "cancelled" || str == "Скасована") return TourStatus::CANCELLED;
    return TourStatus::SCHEDULED;
}

/**
 * @brief Конвертує статус у API рядок
 */
inline std::string tourStatusToApiString(TourStatus status) {
    switch (status) {
        case TourStatus::SCHEDULED: return "SCHEDULED";
        case TourStatus::IN_PROGRESS: return "IN_PROGRESS";
        case TourStatus::COMPLETED: return "COMPLETED";
        case TourStatus::CANCELLED: return "CANCELLED";
        default: return "SCHEDULED";
    }
}

/**
 * @brief Клас екскурсії музею
 * 
 * Представляє екскурсію з агрегацією залів та відвідувачів.
 * Екскурсія є центральною сутністю для організації відвідувань.
 */
class Tour : public IMuseumEntity {
private:
    int id_;                      // Унікальний ідентифікатор
    std::string name_;            // Назва екскурсії
    std::string description_;     // Опис екскурсії
    std::string guide_;           // Ім'я екскурсовода
    std::string dateTime_;        // Дата та час проведення
    int duration_;                // Тривалість у хвилинах
    double price_;                // Вартість
    int maxParticipants_;         // Максимальна кількість учасників
    TourStatus status_;           // Статус екскурсії
    
    // Агрегація: екскурсія включає зали та відвідувачів
    std::vector<int> hallIds_;    // ID залів маршруту
    std::vector<int> visitorIds_; // ID записаних відвідувачів
    
    static int nextId_;

public:
    /**
     * @brief Конструктор за замовчуванням
     */
    Tour()
        : id_(++nextId_), name_(""), description_(""), guide_(""),
          dateTime_(""), duration_(60), price_(0.0),
          maxParticipants_(20), status_(TourStatus::SCHEDULED) {}
    
    /**
     * @brief Параметризований конструктор
     */
    Tour(const std::string& name, const std::string& description,
         const std::string& guide, const std::string& dateTime,
         int duration, double price, int maxParticipants)
        : id_(++nextId_), name_(name), description_(description),
          guide_(guide), dateTime_(dateTime), duration_(duration),
          price_(price), maxParticipants_(maxParticipants),
          status_(TourStatus::SCHEDULED) {}
    
    /**
     * @brief Конструктор з ID
     */
    Tour(int id, const std::string& name, const std::string& description,
         const std::string& guide, const std::string& dateTime,
         int duration, double price, int maxParticipants, TourStatus status)
        : id_(id), name_(name), description_(description),
          guide_(guide), dateTime_(dateTime), duration_(duration),
          price_(price), maxParticipants_(maxParticipants),
          status_(status) {
        if (id >= nextId_) nextId_ = id + 1;
    }
    
    ~Tour() override = default;
    
    Tour(const Tour&) = default;
    Tour& operator=(const Tour&) = default;
    Tour(Tour&&) noexcept = default;
    Tour& operator=(Tour&&) noexcept = default;
    
    // --- Реалізація інтерфейсу IMuseumEntity ---
    
    int getId() const override { return id_; }
    
    std::string getName() const override { return name_; }
    
    void setName(const std::string& name) override { name_ = name; }
    
    std::string getDescription() const override { return description_; }
    
    bool isValid() const override {
        return !name_.empty() && !guide_.empty() && duration_ > 0;
    }
    
    std::string getInfo() const override {
        std::ostringstream oss;
        oss << "Екскурсія: " << name_ << "\n"
            << "Екскурсовод: " << guide_ << "\n"
            << "Дата та час: " << dateTime_ << "\n"
            << "Тривалість: " << duration_ << " хв\n"
            << "Вартість: " << std::fixed << std::setprecision(2) << price_ << " грн\n"
            << "Учасників: " << visitorIds_.size() << "/" << maxParticipants_ << "\n"
            << "Статус: " << tourStatusToString(status_);
        return oss.str();
    }
    
    std::string toJson() const override {
        std::ostringstream oss;
        oss << "{"
            << "\"id\":" << id_ << ","
            << "\"name\":\"" << name_ << "\","
            << "\"description\":\"" << description_ << "\","
            << "\"guide\":\"" << guide_ << "\","
            << "\"dateTime\":\"" << dateTime_ << "\","
            << "\"duration\":" << duration_ << ","
            << "\"price\":" << std::fixed << std::setprecision(2) << price_ << ","
            << "\"maxParticipants\":" << maxParticipants_ << ","
            << "\"currentParticipants\":" << visitorIds_.size() << ","
            << "\"status\":\"" << tourStatusToApiString(status_) << "\","
            << "\"statusName\":\"" << tourStatusToString(status_) << "\","
            << "\"hallIds\":[";
        
        for (size_t i = 0; i < hallIds_.size(); ++i) {
            if (i > 0) oss << ",";
            oss << hallIds_[i];
        }
        
        oss << "],\"visitorIds\":[";
        
        for (size_t i = 0; i < visitorIds_.size(); ++i) {
            if (i > 0) oss << ",";
            oss << visitorIds_[i];
        }
        
        oss << "]}";
        return oss.str();
    }
    
    // --- Специфічні методи екскурсії ---
    
    std::string getGuide() const { return guide_; }
    void setGuide(const std::string& guide) { guide_ = guide; }
    
    std::string getDateTime() const { return dateTime_; }
    void setDateTime(const std::string& dateTime) { dateTime_ = dateTime; }
    
    int getDuration() const { return duration_; }
    void setDuration(int duration) { duration_ = duration; }
    
    double getPrice() const { return price_; }
    void setPrice(double price) { price_ = price; }
    
    int getMaxParticipants() const { return maxParticipants_; }
    void setMaxParticipants(int max) { maxParticipants_ = max; }
    
    TourStatus getStatus() const { return status_; }
    void setStatus(TourStatus status) { status_ = status; }
    
    void setDescription(const std::string& desc) { description_ = desc; }
    
    // --- Управління статусом ---
    
    void start() { status_ = TourStatus::IN_PROGRESS; }
    void complete() { status_ = TourStatus::COMPLETED; }
    void cancel() { status_ = TourStatus::CANCELLED; }
    
    bool isActive() const {
        return status_ == TourStatus::SCHEDULED || 
               status_ == TourStatus::IN_PROGRESS;
    }
    
    // --- Методи роботи з залами ---
    
    void addHall(int hallId) {
        if (std::find(hallIds_.begin(), hallIds_.end(), hallId) == hallIds_.end()) {
            hallIds_.push_back(hallId);
        }
    }
    
    void removeHall(int hallId) {
        auto it = std::find(hallIds_.begin(), hallIds_.end(), hallId);
        if (it != hallIds_.end()) {
            hallIds_.erase(it);
        }
    }
    
    const std::vector<int>& getHallIds() const { return hallIds_; }
    
    void setHallIds(const std::vector<int>& ids) { hallIds_ = ids; }
    
    // --- Методи роботи з відвідувачами ---
    
    /**
     * @brief Записує відвідувача на екскурсію
     * @param visitorId ID відвідувача
     * @return true якщо запис успішний
     */
    bool addVisitor(int visitorId) {
        if (visitorIds_.size() >= static_cast<size_t>(maxParticipants_)) {
            return false; // Немає вільних місць
        }
        if (!isActive()) {
            return false; // Екскурсія не активна
        }
        if (std::find(visitorIds_.begin(), visitorIds_.end(), visitorId) != visitorIds_.end()) {
            return false; // Вже записаний
        }
        visitorIds_.push_back(visitorId);
        return true;
    }
    
    /**
     * @brief Скасовує запис відвідувача
     * @param visitorId ID відвідувача
     * @return true якщо скасування успішне
     */
    bool removeVisitor(int visitorId) {
        auto it = std::find(visitorIds_.begin(), visitorIds_.end(), visitorId);
        if (it != visitorIds_.end()) {
            visitorIds_.erase(it);
            return true;
        }
        return false;
    }
    
    bool hasVisitor(int visitorId) const {
        return std::find(visitorIds_.begin(), visitorIds_.end(), visitorId) != visitorIds_.end();
    }
    
    const std::vector<int>& getVisitorIds() const { return visitorIds_; }
    
    void setVisitorIds(const std::vector<int>& ids) { visitorIds_ = ids; }
    
    size_t getCurrentParticipants() const { return visitorIds_.size(); }
    
    bool hasSpace() const {
        return visitorIds_.size() < static_cast<size_t>(maxParticipants_);
    }
    
    int getAvailableSlots() const {
        return maxParticipants_ - static_cast<int>(visitorIds_.size());
    }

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

inline int Tour::nextId_ = 0;

#endif // TOUR_HPP

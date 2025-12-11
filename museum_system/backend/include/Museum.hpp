/**
 * @file Museum.hpp
 * @brief Головний клас музею - фасад системи
 * 
 * Реалізує патерн Фасад для управління всіма сутностями музею.
 * Демонструє: композицію, агрегацію, інкапсуляцію бізнес-логіки.
 */

#ifndef MUSEUM_HPP
#define MUSEUM_HPP

#include "Exhibit.hpp"
#include "Hall.hpp"
#include "Visitor.hpp"
#include "Tour.hpp"
#include <map>
#include <memory>
#include <vector>
#include <algorithm>
#include <functional>
#include <sstream>
#include <stdexcept>

/**
 * @brief Клас музею - головний контролер системи
 * 
 * Об'єднує всі сутності музею та надає методи для управління ними.
 * Реалізує відношення агрегації з усіма сутностями.
 */
class Museum {
private:
    std::string name_;             // Назва музею
    std::string address_;          // Адреса
    std::string workingHours_;     // Години роботи
    
    // Колекції сутностей (агрегація)
    std::map<int, std::shared_ptr<Exhibit>> exhibits_;
    std::map<int, std::shared_ptr<Hall>> halls_;
    std::map<int, std::shared_ptr<Visitor>> visitors_;
    std::map<int, std::shared_ptr<Tour>> tours_;

public:
    /**
     * @brief Конструктор музею
     */
    Museum(const std::string& name = "Національний музей",
           const std::string& address = "м. Київ, вул. Музейна, 1",
           const std::string& workingHours = "10:00 - 18:00")
        : name_(name), address_(address), workingHours_(workingHours) {}
    
    ~Museum() = default;
    
    // --- Основна інформація про музей ---
    
    std::string getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }
    
    std::string getAddress() const { return address_; }
    void setAddress(const std::string& address) { address_ = address; }
    
    std::string getWorkingHours() const { return workingHours_; }
    void setWorkingHours(const std::string& hours) { workingHours_ = hours; }
    
    // ========== УПРАВЛІННЯ ЕКСПОНАТАМИ ==========
    
    /**
     * @brief Додає новий експонат до музею
     * @param exhibit Вказівник на експонат
     * @return ID доданого експонату
     */
    int addExhibit(std::shared_ptr<Exhibit> exhibit) {
        if (!exhibit || !exhibit->isValid()) {
            throw std::invalid_argument("Невалідні дані експонату");
        }
        exhibits_[exhibit->getId()] = exhibit;
        return exhibit->getId();
    }
    
    /**
     * @brief Створює та додає новий експонат
     */
    int createExhibit(const std::string& name, const std::string& description,
                      const std::string& author, int creationYear,
                      ExhibitCategory category, double value = 0.0) {
        auto exhibit = std::make_shared<Exhibit>(name, description, author, 
                                                  creationYear, category, value);
        return addExhibit(exhibit);
    }
    
    /**
     * @brief Отримує експонат за ID
     */
    std::shared_ptr<Exhibit> getExhibit(int id) const {
        auto it = exhibits_.find(id);
        return (it != exhibits_.end()) ? it->second : nullptr;
    }
    
    /**
     * @brief Оновлює дані експонату
     */
    bool updateExhibit(int id, const std::string& name, const std::string& description,
                       const std::string& author, int creationYear,
                       ExhibitCategory category, double value) {
        auto exhibit = getExhibit(id);
        if (!exhibit) return false;
        
        exhibit->setName(name);
        exhibit->setDescription(description);
        exhibit->setAuthor(author);
        exhibit->setCreationYear(creationYear);
        exhibit->setCategory(category);
        exhibit->setValue(value);
        return true;
    }
    
    /**
     * @brief Видаляє експонат
     */
    bool removeExhibit(int id) {
        auto exhibit = getExhibit(id);
        if (!exhibit) return false;
        
        // Видаляємо з залу, якщо призначено
        if (exhibit->getHallId() > 0) {
            auto hall = getHall(exhibit->getHallId());
            if (hall) {
                hall->removeExhibit(id);
            }
        }
        
        exhibits_.erase(id);
        return true;
    }
    
    /**
     * @brief Отримує всі експонати
     */
    std::vector<std::shared_ptr<Exhibit>> getAllExhibits() const {
        std::vector<std::shared_ptr<Exhibit>> result;
        for (const auto& pair : exhibits_) {
            result.push_back(pair.second);
        }
        return result;
    }
    
    /**
     * @brief Отримує експонати за категорією
     */
    std::vector<std::shared_ptr<Exhibit>> getExhibitsByCategory(ExhibitCategory category) const {
        std::vector<std::shared_ptr<Exhibit>> result;
        for (const auto& pair : exhibits_) {
            if (pair.second->getCategory() == category) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
    
    /**
     * @brief Отримує експонати залу
     */
    std::vector<std::shared_ptr<Exhibit>> getExhibitsByHall(int hallId) const {
        std::vector<std::shared_ptr<Exhibit>> result;
        for (const auto& pair : exhibits_) {
            if (pair.second->getHallId() == hallId) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
    
    /**
     * @brief Призначає експонат до залу
     */
    bool assignExhibitToHall(int exhibitId, int hallId) {
        auto exhibit = getExhibit(exhibitId);
        auto hall = getHall(hallId);
        
        if (!exhibit || !hall) return false;
        
        // Видаляємо з попереднього залу
        if (exhibit->getHallId() > 0) {
            auto oldHall = getHall(exhibit->getHallId());
            if (oldHall) {
                oldHall->removeExhibit(exhibitId);
            }
        }
        
        // Додаємо до нового залу
        if (hall->addExhibit(exhibitId)) {
            exhibit->setHallId(hallId);
            return true;
        }
        return false;
    }
    
    /**
     * @brief Видаляє експонат із залу
     */
    bool removeExhibitFromHall(int exhibitId) {
        auto exhibit = getExhibit(exhibitId);
        if (!exhibit || exhibit->getHallId() == 0) return false;
        
        auto hall = getHall(exhibit->getHallId());
        if (hall) {
            hall->removeExhibit(exhibitId);
        }
        exhibit->setHallId(0);
        return true;
    }
    
    // ========== УПРАВЛІННЯ ЗАЛАМИ ==========
    
    /**
     * @brief Додає зал до музею
     */
    int addHall(std::shared_ptr<Hall> hall) {
        if (!hall || !hall->isValid()) {
            throw std::invalid_argument("Невалідні дані залу");
        }
        halls_[hall->getId()] = hall;
        return hall->getId();
    }
    
    /**
     * @brief Створює та додає новий зал
     */
    int createHall(const std::string& name, const std::string& description,
                   int floor, int capacity, HallType type, double area) {
        auto hall = std::make_shared<Hall>(name, description, floor, 
                                           capacity, type, area);
        return addHall(hall);
    }
    
    /**
     * @brief Отримує зал за ID
     */
    std::shared_ptr<Hall> getHall(int id) const {
        auto it = halls_.find(id);
        return (it != halls_.end()) ? it->second : nullptr;
    }
    
    /**
     * @brief Оновлює дані залу
     */
    bool updateHall(int id, const std::string& name, const std::string& description,
                    int floor, int capacity, HallType type, double area, bool isOpen) {
        auto hall = getHall(id);
        if (!hall) return false;
        
        hall->setName(name);
        hall->setDescription(description);
        hall->setFloor(floor);
        hall->setCapacity(capacity);
        hall->setType(type);
        hall->setArea(area);
        hall->setIsOpen(isOpen);
        return true;
    }
    
    /**
     * @brief Видаляє зал
     */
    bool removeHall(int id) {
        auto hall = getHall(id);
        if (!hall) return false;
        
        // Видаляємо всі експонати з залу
        for (int exhibitId : hall->getExhibitIds()) {
            auto exhibit = getExhibit(exhibitId);
            if (exhibit) {
                exhibit->setHallId(0);
            }
        }
        
        // Видаляємо зал з усіх екскурсій
        for (auto& pair : tours_) {
            pair.second->removeHall(id);
        }
        
        halls_.erase(id);
        return true;
    }
    
    /**
     * @brief Отримує всі зали
     */
    std::vector<std::shared_ptr<Hall>> getAllHalls() const {
        std::vector<std::shared_ptr<Hall>> result;
        for (const auto& pair : halls_) {
            result.push_back(pair.second);
        }
        return result;
    }
    
    /**
     * @brief Отримує відкриті зали
     */
    std::vector<std::shared_ptr<Hall>> getOpenHalls() const {
        std::vector<std::shared_ptr<Hall>> result;
        for (const auto& pair : halls_) {
            if (pair.second->getIsOpen()) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
    
    // ========== УПРАВЛІННЯ ВІДВІДУВАЧАМИ ==========
    
    /**
     * @brief Реєструє нового відвідувача
     */
    int addVisitor(std::shared_ptr<Visitor> visitor) {
        if (!visitor || !visitor->isValid()) {
            throw std::invalid_argument("Невалідні дані відвідувача");
        }
        visitors_[visitor->getId()] = visitor;
        return visitor->getId();
    }
    
    /**
     * @brief Створює та реєструє нового відвідувача
     */
    int createVisitor(const std::string& name, const std::string& email,
                      const std::string& phone, VisitorType type) {
        auto visitor = std::make_shared<Visitor>(name, email, phone, type);
        return addVisitor(visitor);
    }
    
    /**
     * @brief Отримує відвідувача за ID
     */
    std::shared_ptr<Visitor> getVisitor(int id) const {
        auto it = visitors_.find(id);
        return (it != visitors_.end()) ? it->second : nullptr;
    }
    
    /**
     * @brief Оновлює дані відвідувача
     */
    bool updateVisitor(int id, const std::string& name, const std::string& email,
                       const std::string& phone, VisitorType type) {
        auto visitor = getVisitor(id);
        if (!visitor) return false;
        
        visitor->setName(name);
        visitor->setEmail(email);
        visitor->setPhone(phone);
        visitor->setType(type);
        return true;
    }
    
    /**
     * @brief Видаляє відвідувача
     */
    bool removeVisitor(int id) {
        auto visitor = getVisitor(id);
        if (!visitor) return false;
        
        // Видаляємо з усіх екскурсій
        for (auto& pair : tours_) {
            pair.second->removeVisitor(id);
        }
        
        visitors_.erase(id);
        return true;
    }
    
    /**
     * @brief Отримує всіх відвідувачів
     */
    std::vector<std::shared_ptr<Visitor>> getAllVisitors() const {
        std::vector<std::shared_ptr<Visitor>> result;
        for (const auto& pair : visitors_) {
            result.push_back(pair.second);
        }
        return result;
    }
    
    // ========== УПРАВЛІННЯ ЕКСКУРСІЯМИ ==========
    
    /**
     * @brief Додає екскурсію
     */
    int addTour(std::shared_ptr<Tour> tour) {
        if (!tour || !tour->isValid()) {
            throw std::invalid_argument("Невалідні дані екскурсії");
        }
        tours_[tour->getId()] = tour;
        return tour->getId();
    }
    
    /**
     * @brief Організовує нову екскурсію
     * @note Основний метод для організації екскурсій (вимога завдання)
     */
    int organizeTour(const std::string& name, const std::string& description,
                     const std::string& guide, const std::string& dateTime,
                     int duration, double price, int maxParticipants,
                     const std::vector<int>& hallIds = {}) {
        auto tour = std::make_shared<Tour>(name, description, guide,
                                           dateTime, duration, price, maxParticipants);
        
        // Додаємо зали до маршруту
        for (int hallId : hallIds) {
            if (getHall(hallId)) {
                tour->addHall(hallId);
            }
        }
        
        return addTour(tour);
    }
    
    /**
     * @brief Отримує екскурсію за ID
     */
    std::shared_ptr<Tour> getTour(int id) const {
        auto it = tours_.find(id);
        return (it != tours_.end()) ? it->second : nullptr;
    }
    
    /**
     * @brief Оновлює дані екскурсії
     */
    bool updateTour(int id, const std::string& name, const std::string& description,
                    const std::string& guide, const std::string& dateTime,
                    int duration, double price, int maxParticipants) {
        auto tour = getTour(id);
        if (!tour) return false;
        
        tour->setName(name);
        tour->setDescription(description);
        tour->setGuide(guide);
        tour->setDateTime(dateTime);
        tour->setDuration(duration);
        tour->setPrice(price);
        tour->setMaxParticipants(maxParticipants);
        return true;
    }
    
    /**
     * @brief Видаляє екскурсію
     */
    bool removeTour(int id) {
        auto tour = getTour(id);
        if (!tour) return false;
        
        // Видаляємо записи відвідувачів
        for (int visitorId : tour->getVisitorIds()) {
            auto visitor = getVisitor(visitorId);
            if (visitor) {
                visitor->removeTour(id);
            }
        }
        
        tours_.erase(id);
        return true;
    }
    
    /**
     * @brief Отримує всі екскурсії
     */
    std::vector<std::shared_ptr<Tour>> getAllTours() const {
        std::vector<std::shared_ptr<Tour>> result;
        for (const auto& pair : tours_) {
            result.push_back(pair.second);
        }
        return result;
    }
    
    /**
     * @brief Отримує активні екскурсії
     */
    std::vector<std::shared_ptr<Tour>> getActiveTours() const {
        std::vector<std::shared_ptr<Tour>> result;
        for (const auto& pair : tours_) {
            if (pair.second->isActive()) {
                result.push_back(pair.second);
            }
        }
        return result;
    }
    
    /**
     * @brief Записує відвідувача на екскурсію
     */
    bool registerVisitorForTour(int visitorId, int tourId) {
        auto visitor = getVisitor(visitorId);
        auto tour = getTour(tourId);
        
        if (!visitor || !tour) return false;
        
        if (tour->addVisitor(visitorId)) {
            visitor->addTour(tourId);
            return true;
        }
        return false;
    }
    
    /**
     * @brief Скасовує запис відвідувача на екскурсію
     */
    bool unregisterVisitorFromTour(int visitorId, int tourId) {
        auto visitor = getVisitor(visitorId);
        auto tour = getTour(tourId);
        
        if (!visitor || !tour) return false;
        
        if (tour->removeVisitor(visitorId)) {
            visitor->removeTour(tourId);
            return true;
        }
        return false;
    }
    
    /**
     * @brief Додає зал до маршруту екскурсії
     */
    bool addHallToTour(int tourId, int hallId) {
        auto tour = getTour(tourId);
        auto hall = getHall(hallId);
        
        if (!tour || !hall) return false;
        
        tour->addHall(hallId);
        return true;
    }
    
    /**
     * @brief Видаляє зал з маршруту екскурсії
     */
    bool removeHallFromTour(int tourId, int hallId) {
        auto tour = getTour(tourId);
        if (!tour) return false;
        
        tour->removeHall(hallId);
        return true;
    }
    
    // ========== СТАТИСТИКА ТА ЗВІТИ ==========
    
    /**
     * @brief Отримує статистику музею
     */
    std::string getStatisticsJson() const {
        std::ostringstream oss;
        
        // Підрахунок активних екскурсій
        int activeTours = 0;
        int totalParticipants = 0;
        for (const auto& pair : tours_) {
            if (pair.second->isActive()) {
                activeTours++;
                totalParticipants += pair.second->getCurrentParticipants();
            }
        }
        
        // Підрахунок експонатів по категоріях
        std::map<ExhibitCategory, int> categoryCount;
        for (const auto& pair : exhibits_) {
            categoryCount[pair.second->getCategory()]++;
        }
        
        // Загальна вартість експонатів
        double totalValue = 0;
        for (const auto& pair : exhibits_) {
            totalValue += pair.second->getValue();
        }
        
        oss << "{"
            << "\"totalExhibits\":" << exhibits_.size() << ","
            << "\"totalHalls\":" << halls_.size() << ","
            << "\"totalVisitors\":" << visitors_.size() << ","
            << "\"totalTours\":" << tours_.size() << ","
            << "\"activeTours\":" << activeTours << ","
            << "\"totalParticipants\":" << totalParticipants << ","
            << "\"totalExhibitValue\":" << std::fixed << std::setprecision(2) << totalValue << ","
            << "\"categoryStats\":{";
        
        bool first = true;
        for (const auto& pair : categoryCount) {
            if (!first) oss << ",";
            oss << "\"" << categoryToApiString(pair.first) << "\":" << pair.second;
            first = false;
        }
        
        oss << "}}";
        return oss.str();
    }
    
    /**
     * @brief Серіалізує всю інформацію про музей у JSON
     */
    std::string toJson() const {
        std::ostringstream oss;
        oss << "{"
            << "\"name\":\"" << escapeJson(name_) << "\","
            << "\"address\":\"" << escapeJson(address_) << "\","
            << "\"workingHours\":\"" << escapeJson(workingHours_) << "\","
            << "\"statistics\":" << getStatisticsJson()
            << "}";
        return oss.str();
    }

private:
    static std::string escapeJson(const std::string& str) {
        std::string result;
        for (char c : str) {
            switch (c) {
                case '"': result += "\\\""; break;
                case '\\': result += "\\\\"; break;
                case '\n': result += "\\n"; break;
                case '\r': result += "\\r"; break;
                case '\t': result += "\\t"; break;
                default: result += c;
            }
        }
        return result;
    }
};

#endif // MUSEUM_HPP

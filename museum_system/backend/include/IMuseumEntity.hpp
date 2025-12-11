/**
 * @file IMuseumEntity.hpp
 * @brief Абстрактний базовий клас для всіх сутностей музею
 * 
 * Визначає контракт для всіх об'єктів музейної системи.
 * Демонструє принципи: інкапсуляція, поліморфізм, абстракція.
 */

#ifndef IMUSEUM_ENTITY_HPP
#define IMUSEUM_ENTITY_HPP

#include <string>
#include <memory>

/**
 * @brief Інтерфейс для серіалізації об'єктів у JSON
 * 
 * Чистий віртуальний клас, що визначає контракт серіалізації.
 */
class IJsonSerializable {
public:
    virtual ~IJsonSerializable() = default;
    
    /**
     * @brief Серіалізує об'єкт у JSON рядок
     * @return JSON представлення об'єкта
     */
    virtual std::string toJson() const = 0;
};

/**
 * @brief Абстрактний базовий клас для сутностей музею
 * 
 * Визначає спільний інтерфейс для всіх музейних об'єктів.
 * Використовує принцип абстракції для стабільного контракту.
 */
class IMuseumEntity : public IJsonSerializable {
public:
    virtual ~IMuseumEntity() = default;
    
    /**
     * @brief Отримати унікальний ідентифікатор сутності
     * @return ID сутності
     */
    virtual int getId() const = 0;
    
    /**
     * @brief Отримати назву сутності
     * @return Назва
     */
    virtual std::string getName() const = 0;
    
    /**
     * @brief Встановити назву сутності
     * @param name Нова назва
     */
    virtual void setName(const std::string& name) = 0;
    
    /**
     * @brief Отримати опис сутності
     * @return Текстовий опис
     */
    virtual std::string getDescription() const = 0;
    
    /**
     * @brief Валідація даних сутності
     * @return true якщо дані коректні
     */
    virtual bool isValid() const = 0;
    
    /**
     * @brief Отримати інформацію про сутність
     * @return Форматований рядок з інформацією
     */
    virtual std::string getInfo() const = 0;
};

#endif // IMUSEUM_ENTITY_HPP

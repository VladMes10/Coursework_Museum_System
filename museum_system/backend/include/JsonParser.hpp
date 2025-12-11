/**
 * @file JsonParser.hpp
 * @brief Простий парсер JSON
 * 
 * Легкий парсер JSON для обробки запитів.
 */

#ifndef JSON_PARSER_HPP
#define JSON_PARSER_HPP

#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <stdexcept>

/**
 * @brief Простий клас для парсингу JSON
 */
class JsonParser {
public:
    /**
     * @brief Отримує рядкове значення з JSON
     */
    static std::string getString(const std::string& json, const std::string& key) {
        std::string searchKey = "\"" + key + "\"";
        size_t keyPos = json.find(searchKey);
        if (keyPos == std::string::npos) return "";
        
        size_t colonPos = json.find(':', keyPos);
        if (colonPos == std::string::npos) return "";
        
        size_t startQuote = json.find('"', colonPos);
        if (startQuote == std::string::npos) return "";
        
        size_t endQuote = findEndQuote(json, startQuote + 1);
        if (endQuote == std::string::npos) return "";
        
        return unescapeJson(json.substr(startQuote + 1, endQuote - startQuote - 1));
    }
    
    /**
     * @brief Отримує числове значення з JSON
     */
    static int getInt(const std::string& json, const std::string& key) {
        std::string searchKey = "\"" + key + "\"";
        size_t keyPos = json.find(searchKey);
        if (keyPos == std::string::npos) return 0;
        
        size_t colonPos = json.find(':', keyPos);
        if (colonPos == std::string::npos) return 0;
        
        // Пропускаємо пробіли
        size_t valueStart = colonPos + 1;
        while (valueStart < json.length() && 
               (json[valueStart] == ' ' || json[valueStart] == '\t')) {
            valueStart++;
        }
        
        // Читаємо число
        std::string numStr;
        while (valueStart < json.length() && 
               (isdigit(json[valueStart]) || json[valueStart] == '-')) {
            numStr += json[valueStart++];
        }
        
        try {
            return std::stoi(numStr);
        } catch (...) {
            return 0;
        }
    }
    
    /**
     * @brief Отримує дробове значення з JSON
     */
    static double getDouble(const std::string& json, const std::string& key) {
        std::string searchKey = "\"" + key + "\"";
        size_t keyPos = json.find(searchKey);
        if (keyPos == std::string::npos) return 0.0;
        
        size_t colonPos = json.find(':', keyPos);
        if (colonPos == std::string::npos) return 0.0;
        
        // Пропускаємо пробіли
        size_t valueStart = colonPos + 1;
        while (valueStart < json.length() && 
               (json[valueStart] == ' ' || json[valueStart] == '\t')) {
            valueStart++;
        }
        
        // Читаємо число
        std::string numStr;
        while (valueStart < json.length() && 
               (isdigit(json[valueStart]) || json[valueStart] == '-' || json[valueStart] == '.')) {
            numStr += json[valueStart++];
        }
        
        try {
            return std::stod(numStr);
        } catch (...) {
            return 0.0;
        }
    }
    
    /**
     * @brief Отримує булеве значення з JSON
     */
    static bool getBool(const std::string& json, const std::string& key) {
        std::string searchKey = "\"" + key + "\"";
        size_t keyPos = json.find(searchKey);
        if (keyPos == std::string::npos) return false;
        
        size_t colonPos = json.find(':', keyPos);
        if (colonPos == std::string::npos) return false;
        
        // Пропускаємо пробіли
        size_t valueStart = colonPos + 1;
        while (valueStart < json.length() && 
               (json[valueStart] == ' ' || json[valueStart] == '\t')) {
            valueStart++;
        }
        
        return json.substr(valueStart, 4) == "true";
    }
    
    /**
     * @brief Отримує масив цілих чисел з JSON
     */
    static std::vector<int> getIntArray(const std::string& json, const std::string& key) {
        std::vector<int> result;
        
        std::string searchKey = "\"" + key + "\"";
        size_t keyPos = json.find(searchKey);
        if (keyPos == std::string::npos) return result;
        
        size_t arrayStart = json.find('[', keyPos);
        if (arrayStart == std::string::npos) return result;
        
        size_t arrayEnd = json.find(']', arrayStart);
        if (arrayEnd == std::string::npos) return result;
        
        std::string arrayStr = json.substr(arrayStart + 1, arrayEnd - arrayStart - 1);
        std::istringstream iss(arrayStr);
        std::string token;
        
        while (std::getline(iss, token, ',')) {
            // Видаляємо пробіли
            token.erase(0, token.find_first_not_of(" \t"));
            token.erase(token.find_last_not_of(" \t") + 1);
            
            if (!token.empty()) {
                try {
                    result.push_back(std::stoi(token));
                } catch (...) {}
            }
        }
        
        return result;
    }
    
    /**
     * @brief Перевіряє чи є ключ у JSON
     */
    static bool hasKey(const std::string& json, const std::string& key) {
        std::string searchKey = "\"" + key + "\"";
        return json.find(searchKey) != std::string::npos;
    }

private:
    /**
     * @brief Знаходить закриваючу лапку
     */
    static size_t findEndQuote(const std::string& str, size_t start) {
        for (size_t i = start; i < str.length(); ++i) {
            if (str[i] == '"' && (i == 0 || str[i-1] != '\\')) {
                return i;
            }
        }
        return std::string::npos;
    }
    
    /**
     * @brief Видаляє екранування JSON
     */
    static std::string unescapeJson(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.length(); ++i) {
            if (str[i] == '\\' && i + 1 < str.length()) {
                switch (str[i + 1]) {
                    case '"': result += '"'; ++i; break;
                    case '\\': result += '\\'; ++i; break;
                    case 'n': result += '\n'; ++i; break;
                    case 'r': result += '\r'; ++i; break;
                    case 't': result += '\t'; ++i; break;
                    default: result += str[i];
                }
            } else {
                result += str[i];
            }
        }
        return result;
    }
};

#endif // JSON_PARSER_HPP

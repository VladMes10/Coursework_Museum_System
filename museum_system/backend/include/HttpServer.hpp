/**
 * @file HttpServer.hpp
 * @brief Простий HTTP сервер для REST API
 * 
 * Легкий HTTP сервер на основі сокетів.
 * Демонструє: інкапсуляцію мережевої логіки, поліморфізм обробників.
 * Підтримує Windows та POSIX системи.
 */

#ifndef HTTP_SERVER_HPP
#define HTTP_SERVER_HPP

#include <string>
#include <map>
#include <functional>
#include <sstream>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <iostream>
#include <cstring>

// Крос-платформна підтримка сокетів
#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <mstcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
    #define SOCKET_CLOSE closesocket
    #define SOCKET_ERROR_CODE WSAGetLastError()
    #ifndef TCP_NODELAY
        #define TCP_NODELAY 1
    #endif
#else
    #include <unistd.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <netinet/tcp.h>
    #include <arpa/inet.h>
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
    #define SOCKET_CLOSE close
    #define SOCKET_ERROR_CODE errno
#endif

/**
 * @brief Структура HTTP запиту
 */
struct HttpRequest {
    std::string method;      // GET, POST, PUT, DELETE
    std::string path;        // Шлях запиту
    std::string query;       // Query параметри
    std::map<std::string, std::string> headers;
    std::string body;        // Тіло запиту
    std::map<std::string, std::string> params; // Розпарсені параметри
    
    /**
     * @brief Отримує параметр з query string
     */
    std::string getQueryParam(const std::string& name) const {
        auto it = params.find(name);
        return (it != params.end()) ? it->second : "";
    }
};

/**
 * @brief Структура HTTP відповіді
 */
struct HttpResponse {
    int statusCode = 200;
    std::string statusText = "OK";
    std::map<std::string, std::string> headers;
    std::string body;
    
    HttpResponse() {
        headers["Content-Type"] = "application/json; charset=utf-8";
        headers["Access-Control-Allow-Origin"] = "*";
        headers["Access-Control-Allow-Methods"] = "GET, POST, PUT, DELETE, OPTIONS";
        headers["Access-Control-Allow-Headers"] = "Content-Type";
        headers["Connection"] = "close";
    }
    
    /**
     * @brief Формує HTTP відповідь у вигляді рядка
     */
    std::string toString() const {
        std::ostringstream oss;
        oss << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
        
        for (const auto& header : headers) {
            oss << header.first << ": " << header.second << "\r\n";
        }
        
        oss << "Content-Length: " << body.length() << "\r\n";
        oss << "\r\n";
        oss << body;
        
        return oss.str();
    }
    
    /**
     * @brief Встановлює JSON відповідь
     */
    void setJson(const std::string& json) {
        body = json;
        headers["Content-Type"] = "application/json; charset=utf-8";
    }
    
    /**
     * @brief Встановлює помилку
     */
    void setError(int code, const std::string& message) {
        statusCode = code;
        statusText = message;
        body = "{\"error\":\"" + message + "\"}";
    }
};

/**
 * @brief Тип обробника маршруту
 */
using RouteHandler = std::function<void(const HttpRequest&, HttpResponse&)>;

/**
 * @brief HTTP сервер
 */
class HttpServer {
private:
    int port_;
    SOCKET serverSocket_;
    std::atomic<bool> running_;
    std::map<std::string, RouteHandler> routes_;
    std::mutex routesMutex_;
    std::vector<std::thread> workerThreads_;
#ifdef _WIN32
    bool wsaInitialized_;
#endif

public:
    /**
     * @brief Конструктор сервера
     * @param port Порт для прослуховування
     */
    explicit HttpServer(int port = 8080) 
        : port_(port), serverSocket_(INVALID_SOCKET), running_(false)
#ifdef _WIN32
        , wsaInitialized_(false)
#endif
    {
#ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0) {
            wsaInitialized_ = true;
        }
#endif
    }
    
    ~HttpServer() {
        stop();
#ifdef _WIN32
        if (wsaInitialized_) {
            WSACleanup();
        }
#endif
    }
    
    /**
     * @brief Реєструє обробник маршруту
     * @param method HTTP метод (GET, POST, etc.)
     * @param path Шлях
     * @param handler Функція-обробник
     */
    void route(const std::string& method, const std::string& path, RouteHandler handler) {
        std::lock_guard<std::mutex> lock(routesMutex_);
        routes_[method + " " + path] = handler;
    }
    
    /**
     * @brief GET запит
     */
    void get(const std::string& path, RouteHandler handler) {
        route("GET", path, handler);
    }
    
    /**
     * @brief POST запит
     */
    void post(const std::string& path, RouteHandler handler) {
        route("POST", path, handler);
    }
    
    /**
     * @brief PUT запит
     */
    void put(const std::string& path, RouteHandler handler) {
        route("PUT", path, handler);
    }
    
    /**
     * @brief DELETE запит
     */
    void del(const std::string& path, RouteHandler handler) {
        route("DELETE", path, handler);
    }
    
    /**
     * @brief Запускає сервер
     */
    bool start() {
#ifdef _WIN32
        if (!wsaInitialized_) {
            std::cerr << "Помилка ініціалізації Winsock" << std::endl;
            return false;
        }
#endif
        serverSocket_ = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket_ == INVALID_SOCKET) {
            std::cerr << "Помилка створення сокета" << std::endl;
            return false;
        }
        
        // Дозволяємо перевикористання порту
        int opt = 1;
#ifdef _WIN32
        setsockopt(serverSocket_, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
        // Вимикаємо алгоритм Nagle для швидшої відповіді
        setsockopt(serverSocket_, IPPROTO_TCP, TCP_NODELAY, (const char*)&opt, sizeof(opt));
#else
        setsockopt(serverSocket_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        setsockopt(serverSocket_, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt));
#endif
        
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port_);
        
        if (bind(serverSocket_, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            std::cerr << "Помилка прив'язки до порту " << port_ << std::endl;
            SOCKET_CLOSE(serverSocket_);
            return false;
        }
        
        if (listen(serverSocket_, SOMAXCONN) == SOCKET_ERROR) {
            std::cerr << "Помилка прослуховування" << std::endl;
            SOCKET_CLOSE(serverSocket_);
            return false;
        }
        
        running_ = true;
        std::cout << "Сервер запущено на порту " << port_ << std::endl;
        
        // Основний цикл обробки запитів
        while (running_) {
            sockaddr_in clientAddr{};
            socklen_t clientLen = sizeof(clientAddr);
            
            SOCKET clientSocket = accept(serverSocket_, (sockaddr*)&clientAddr, &clientLen);
            if (clientSocket == INVALID_SOCKET) {
                if (running_) {
                    std::cerr << "Помилка прийняття з'єднання" << std::endl;
                }
                continue;
            }
            
            // Обробляємо запит у окремому потоці
            std::thread(&HttpServer::handleClient, this, clientSocket).detach();
        }
        
        return true;
    }
    
    /**
     * @brief Зупиняє сервер
     */
    void stop() {
        running_ = false;
        if (serverSocket_ != INVALID_SOCKET) {
            SOCKET_CLOSE(serverSocket_);
            serverSocket_ = INVALID_SOCKET;
        }
    }
    
    bool isRunning() const { return running_; }

private:
    /**
     * @brief Обробляє клієнтське з'єднання
     */
    void handleClient(SOCKET clientSocket) {
        // Вимикаємо Nagle для швидкої відповіді
        int opt = 1;
#ifdef _WIN32
        setsockopt(clientSocket, IPPROTO_TCP, TCP_NODELAY, (const char*)&opt, sizeof(opt));
#else
        setsockopt(clientSocket, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt));
#endif
        
        std::string requestStr;
        char buffer[4096];
        int totalRead = 0;
        int contentLength = -1;
        int headerEnd = -1;
        
        // Читаємо заголовки та тіло
        while (true) {
            memset(buffer, 0, sizeof(buffer));
            int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (bytesRead <= 0) {
                break;
            }
            
            requestStr.append(buffer, bytesRead);
            totalRead += bytesRead;
            
            // Шукаємо кінець заголовків
            if (headerEnd < 0) {
                size_t pos = requestStr.find("\r\n\r\n");
                if (pos != std::string::npos) {
                    headerEnd = static_cast<int>(pos + 4);
                    
                    // Витягуємо Content-Length
                    std::string lowerHeaders = requestStr.substr(0, headerEnd);
                    for (auto& c : lowerHeaders) c = tolower(c);
                    size_t clPos = lowerHeaders.find("content-length:");
                    if (clPos != std::string::npos) {
                        size_t valStart = clPos + 15;
                        while (valStart < lowerHeaders.size() && lowerHeaders[valStart] == ' ') valStart++;
                        size_t valEnd = lowerHeaders.find("\r\n", valStart);
                        if (valEnd != std::string::npos) {
                            try {
                                contentLength = std::stoi(lowerHeaders.substr(valStart, valEnd - valStart));
                            } catch (...) {
                                contentLength = 0;
                            }
                        }
                    } else {
                        contentLength = 0;
                    }
                }
            }
            
            // Перевіряємо чи отримали все тіло
            if (headerEnd >= 0) {
                int bodyReceived = totalRead - headerEnd;
                if (bodyReceived >= contentLength) {
                    break;
                }
            }
            
            // Захист від занадто великих запитів
            if (totalRead > 65536) {
                break;
            }
        }
        
        if (requestStr.empty()) {
            SOCKET_CLOSE(clientSocket);
            return;
        }
        
        HttpRequest request = parseRequest(requestStr);
        HttpResponse response;
        
        // Обробка OPTIONS для CORS
        if (request.method == "OPTIONS") {
            response.statusCode = 200;
            response.body = "";
        } else {
            // Шукаємо обробник маршруту
            RouteHandler handler = findHandler(request.method, request.path);
            
            if (handler) {
                try {
                    handler(request, response);
                } catch (const std::exception& e) {
                    response.setError(500, std::string("Внутрішня помилка: ") + e.what());
                }
            } else {
                response.setError(404, "Маршрут не знайдено");
            }
        }
        
        std::string responseStr = response.toString();
        send(clientSocket, responseStr.c_str(), static_cast<int>(responseStr.length()), 0);
        SOCKET_CLOSE(clientSocket);
    }
    
    /**
     * @brief Парсить HTTP запит
     */
    HttpRequest parseRequest(const std::string& requestStr) {
        HttpRequest request;
        std::istringstream iss(requestStr);
        std::string line;
        
        // Перший рядок: метод, шлях, версія
        if (std::getline(iss, line)) {
            std::istringstream lineStream(line);
            std::string version;
            lineStream >> request.method >> request.path >> version;
            
            // Розбираємо query параметри
            size_t queryPos = request.path.find('?');
            if (queryPos != std::string::npos) {
                request.query = request.path.substr(queryPos + 1);
                request.path = request.path.substr(0, queryPos);
                parseQueryParams(request.query, request.params);
            }
        }
        
        // Заголовки
        while (std::getline(iss, line) && line != "\r" && !line.empty()) {
            if (line.back() == '\r') line.pop_back();
            size_t colonPos = line.find(':');
            if (colonPos != std::string::npos) {
                std::string key = line.substr(0, colonPos);
                std::string value = line.substr(colonPos + 1);
                // Видаляємо пробіли
                while (!value.empty() && value[0] == ' ') value.erase(0, 1);
                request.headers[key] = value;
            }
        }
        
        // Тіло запиту
        std::string body;
        while (std::getline(iss, line)) {
            body += line + "\n";
        }
        if (!body.empty() && body.back() == '\n') body.pop_back();
        request.body = body;
        
        return request;
    }
    
    /**
     * @brief Парсить query параметри
     */
    void parseQueryParams(const std::string& query, std::map<std::string, std::string>& params) {
        std::istringstream iss(query);
        std::string param;
        
        while (std::getline(iss, param, '&')) {
            size_t eqPos = param.find('=');
            if (eqPos != std::string::npos) {
                std::string key = param.substr(0, eqPos);
                std::string value = urlDecode(param.substr(eqPos + 1));
                params[key] = value;
            }
        }
    }
    
    /**
     * @brief Декодує URL-кодування
     */
    std::string urlDecode(const std::string& str) {
        std::string result;
        for (size_t i = 0; i < str.length(); ++i) {
            if (str[i] == '%' && i + 2 < str.length()) {
                int value;
                std::istringstream iss(str.substr(i + 1, 2));
                if (iss >> std::hex >> value) {
                    result += static_cast<char>(value);
                    i += 2;
                } else {
                    result += str[i];
                }
            } else if (str[i] == '+') {
                result += ' ';
            } else {
                result += str[i];
            }
        }
        return result;
    }
    
    /**
     * @brief Шукає обробник для маршруту
     */
    RouteHandler findHandler(const std::string& method, const std::string& path) {
        std::lock_guard<std::mutex> lock(routesMutex_);
        
        // Точний збіг
        std::string key = method + " " + path;
        auto it = routes_.find(key);
        if (it != routes_.end()) {
            return it->second;
        }
        
        // Шукаємо з параметрами шляху (наприклад /api/exhibits/1)
        for (const auto& route : routes_) {
            if (matchRoute(route.first, method + " " + path)) {
                return route.second;
            }
        }
        
        return nullptr;
    }
    
    /**
     * @brief Перевіряє відповідність маршруту
     */
    bool matchRoute(const std::string& pattern, const std::string& path) {
        // Простий збіг для шляхів з ID
        // Наприклад: "GET /api/exhibits/:id" збігається з "GET /api/exhibits/123"
        
        std::vector<std::string> patternParts = splitPath(pattern);
        std::vector<std::string> pathParts = splitPath(path);
        
        if (patternParts.size() != pathParts.size()) {
            return false;
        }
        
        for (size_t i = 0; i < patternParts.size(); ++i) {
            if (patternParts[i] != pathParts[i] && patternParts[i][0] != ':') {
                return false;
            }
        }
        
        return true;
    }
    
    /**
     * @brief Розбиває шлях на частини
     */
    std::vector<std::string> splitPath(const std::string& path) {
        std::vector<std::string> parts;
        std::istringstream iss(path);
        std::string part;
        
        while (std::getline(iss, part, '/')) {
            if (!part.empty()) {
                parts.push_back(part);
            }
        }
        
        return parts;
    }
};

#endif // HTTP_SERVER_HPP

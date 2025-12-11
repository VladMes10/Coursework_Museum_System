/**
 * @file main.cpp
 * @brief Головний файл сервера музейної системи
 * 
 * Точка входу для C++ бекенду.
 * Налаштовує REST API та ініціалізує тестові дані.
 */

#include <iostream>
#include <memory>
#include <csignal>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "Museum.hpp"
#include "HttpServer.hpp"
#include "JsonParser.hpp"

// Глобальний вказівник на сервер для обробки сигналів
HttpServer* globalServer = nullptr;

/**
 * @brief Обробник сигналу завершення
 */
void signalHandler(int signum) {
    std::cout << "\nОтримано сигнал завершення. Зупинка сервера..." << std::endl;
    if (globalServer) {
        globalServer->stop();
    }
    exit(signum);
}

#ifdef _WIN32
/**
 * @brief Обробник консольних подій Windows
 */
BOOL WINAPI consoleHandler(DWORD signal) {
    if (signal == CTRL_C_EVENT || signal == CTRL_BREAK_EVENT || signal == CTRL_CLOSE_EVENT) {
        std::cout << "\nОтримано сигнал завершення. Зупинка сервера..." << std::endl;
        if (globalServer) {
            globalServer->stop();
        }
        return TRUE;
    }
    return FALSE;
}
#endif

/**
 * @brief Ініціалізує музей тестовими даними
 */
void initializeTestData(Museum& museum) {
    std::cout << "Ініціалізація тестових даних..." << std::endl;
    
    // ========== СТВОРЕННЯ ЗАЛІВ ==========
    int hall1 = museum.createHall(
        "Зал українського живопису",
        "Колекція творів видатних українських художників XIX-XX століття",
        1, 30, HallType::PERMANENT, 250.0
    );
    
    int hall2 = museum.createHall(
        "Зал скульптури",
        "Скульптурні композиції різних епох та стилів",
        1, 20, HallType::PERMANENT, 180.0
    );
    
    int hall3 = museum.createHall(
        "Зал археологічних знахідок",
        "Артефакти Трипільської культури та скіфського періоду",
        2, 50, HallType::PERMANENT, 300.0
    );
    
    int hall4 = museum.createHall(
        "Тимчасова виставка: Сучасне мистецтво",
        "Роботи сучасних українських митців",
        2, 25, HallType::TEMPORARY, 150.0
    );
    
    int hall5 = museum.createHall(
        "Зал документів та фотографій",
        "Історичні документи та фотоматеріали",
        3, 40, HallType::PERMANENT, 200.0
    );
    
    int hall6 = museum.createHall(
        "Зал козацької слави",
        "Експозиція присвячена історії українського козацтва",
        3, 35, HallType::PERMANENT, 220.0
    );
    
    // ========== СТВОРЕННЯ ЕКСПОНАТІВ ==========
    
    // Живопис
    auto e1 = std::make_shared<Exhibit>(
        "Козак Мамай", 
        "Народна картина, символ українського козацтва. Зображує козака з бандурою.",
        "Невідомий майстер", 1750, ExhibitCategory::PAINTING, 500000.0
    );
    e1->setImageUrl("/static/images/mamay.jpg");
    museum.addExhibit(e1);
    museum.assignExhibitToHall(e1->getId(), hall1);
    
    auto e2 = std::make_shared<Exhibit>(
        "Катерина",
        "Знаменита картина Тараса Шевченка, написана олією на полотні",
        "Тарас Шевченко", 1842, ExhibitCategory::PAINTING, 2500000.0
    );
    e2->setImageUrl("/static/images/kateryna.jpg");
    museum.addExhibit(e2);
    museum.assignExhibitToHall(e2->getId(), hall1);
    
    auto e3 = std::make_shared<Exhibit>(
        "Запорожці пишуть листа турецькому султану",
        "Монументальне полотно, присвячене козацькій вольниці",
        "Ілля Рєпін", 1891, ExhibitCategory::PAINTING, 15000000.0
    );
    museum.addExhibit(e3);
    museum.assignExhibitToHall(e3->getId(), hall1);
    
    // Скульптура
    auto e4 = std::make_shared<Exhibit>(
        "Скіфська баба",
        "Кам'яна антропоморфна стела скіфського періоду",
        "Невідомий скульптор", -500, ExhibitCategory::SCULPTURE, 750000.0
    );
    museum.addExhibit(e4);
    museum.assignExhibitToHall(e4->getId(), hall2);
    
    auto e5 = std::make_shared<Exhibit>(
        "Бюст Лесі Українки",
        "Бронзовий бюст видатної української поетеси",
        "Галина Кальченко", 1971, ExhibitCategory::SCULPTURE, 180000.0
    );
    museum.addExhibit(e5);
    museum.assignExhibitToHall(e5->getId(), hall2);
    
    // Артефакти
    auto e6 = std::make_shared<Exhibit>(
        "Трипільський глечик",
        "Керамічний глечик з характерним орнаментом Трипільської культури",
        "Трипільські майстри", -4000, ExhibitCategory::ARTIFACT, 450000.0
    );
    museum.addExhibit(e6);
    museum.assignExhibitToHall(e6->getId(), hall3);
    
    auto e7 = std::make_shared<Exhibit>(
        "Золота пектораль",
        "Копія знаменитої скіфської пекторалі з кургану Товста Могила",
        "Скіфські ювеліри", -350, ExhibitCategory::JEWELRY, 50000000.0
    );
    museum.addExhibit(e7);
    museum.assignExhibitToHall(e7->getId(), hall3);
    
    auto e8 = std::make_shared<Exhibit>(
        "Скіфський меч-акінак",
        "Бойова зброя скіфського воїна з характерним навершям",
        "Скіфські ковалі", -400, ExhibitCategory::WEAPON, 350000.0
    );
    museum.addExhibit(e8);
    museum.assignExhibitToHall(e8->getId(), hall3);
    
    // Документи
    auto e9 = std::make_shared<Exhibit>(
        "Універсал Богдана Хмельницького",
        "Копія історичного документу про автономію козацької держави",
        "Богдан Хмельницький", 1649, ExhibitCategory::DOCUMENT, 1000000.0
    );
    museum.addExhibit(e9);
    museum.assignExhibitToHall(e9->getId(), hall5);
    
    auto e10 = std::make_shared<Exhibit>(
        "Фото Михайла Грушевського",
        "Оригінальна фотографія першого президента УНР",
        "Фотограф невідомий", 1917, ExhibitCategory::PHOTOGRAPH, 75000.0
    );
    museum.addExhibit(e10);
    museum.assignExhibitToHall(e10->getId(), hall5);
    
    // Козацькі артефакти
    auto e11 = std::make_shared<Exhibit>(
        "Козацька шабля",
        "Бойова шабля запорозького козака XVII століття",
        "Український коваль", 1650, ExhibitCategory::WEAPON, 280000.0
    );
    museum.addExhibit(e11);
    museum.assignExhibitToHall(e11->getId(), hall6);
    
    auto e12 = std::make_shared<Exhibit>(
        "Гетьманська булава",
        "Символ влади українських гетьманів",
        "Невідомий майстер", 1700, ExhibitCategory::ARTIFACT, 1200000.0
    );
    museum.addExhibit(e12);
    museum.assignExhibitToHall(e12->getId(), hall6);
    
    auto e13 = std::make_shared<Exhibit>(
        "Козацький жупан",
        "Святковий одяг заможного козака",
        "Український кравець", 1720, ExhibitCategory::CLOTHING, 95000.0
    );
    museum.addExhibit(e13);
    museum.assignExhibitToHall(e13->getId(), hall6);
    
    // Сучасне мистецтво
    auto e14 = std::make_shared<Exhibit>(
        "Абстракція: Степ",
        "Сучасна інтерпретація українського пейзажу",
        "Олександр Петренко", 2020, ExhibitCategory::PAINTING, 45000.0
    );
    museum.addExhibit(e14);
    museum.assignExhibitToHall(e14->getId(), hall4);
    
    auto e15 = std::make_shared<Exhibit>(
        "Інсталяція: Пам'ять",
        "Мультимедійна інсталяція про збереження культурної спадщини",
        "Марія Коваленко", 2023, ExhibitCategory::OTHER, 120000.0
    );
    museum.addExhibit(e15);
    museum.assignExhibitToHall(e15->getId(), hall4);
    
    // ========== СТВОРЕННЯ ВІДВІДУВАЧІВ ==========
    museum.createVisitor("Іван Петренко", "ivan.petrenko@email.com", "+380501234567", VisitorType::REGULAR);
    museum.createVisitor("Марія Коваленко", "maria.kovalenko@email.com", "+380672345678", VisitorType::STUDENT);
    museum.createVisitor("Олег Сидоренко", "oleg.sydorenko@email.com", "+380933456789", VisitorType::PENSIONER);
    museum.createVisitor("Анна Бондар", "anna.bondar@email.com", "+380504567890", VisitorType::VIP);
    museum.createVisitor("Петро Мельник", "petro.melnyk@email.com", "+380675678901", VisitorType::REGULAR);
    museum.createVisitor("Олена Шевченко", "olena.shevchenko@email.com", "+380936789012", VisitorType::STUDENT);
    museum.createVisitor("Школа №15", "school15@email.com", "+380447890123", VisitorType::GROUP);
    museum.createVisitor("Дмитро Ткаченко", "dmytro.tkachenko@email.com", "+380508901234", VisitorType::CHILD);
    
    // ========== СТВОРЕННЯ ЕКСКУРСІЙ ==========
    std::vector<int> tour1Halls = {hall1, hall2};
    museum.organizeTour(
        "Українське мистецтво",
        "Подорож світом мистецтва",
        "Ольга Іваненко", "2025-12-15 10:00", 90, 150.0, 25, tour1Halls
    );
    
    std::vector<int> tour2Halls = {hall3};
    museum.organizeTour(
        "Археологія України",
        "Знахідки з давніх часів",
        "Андрій Козаченко", "2025-12-15 14:00", 60, 120.0, 20, tour2Halls
    );
    
    std::vector<int> tour3Halls = {hall5, hall6};
    museum.organizeTour(
        "Історія козацтва",
        "Дізнайтеся про славетну історію українського козацтва",
        "Тарас Гриценко", "2025-12-16 11:00", 75, 130.0, 30, tour3Halls
    );
    
    std::vector<int> tour4Halls = {hall4};
    int tour4 = museum.organizeTour(
        "Сучасне українське мистецтво",
        "Огляд робіт сучасних українських митців",
        "Наталія Кравченко", "2025-12-17 15:00", 45, 100.0, 15, tour4Halls
    );
    
    std::vector<int> tour5Halls = {hall1, hall2, hall3, hall5, hall6};
    museum.organizeTour(
        "Повний тур музеєм",
        "Комплексна екскурсія всіма залами музею",
        "Олександр Бондаренко", "2025-12-18 10:00", 180, 250.0, 20, tour5Halls
    );
    
    // Реєструємо деяких відвідувачів на екскурсії
    museum.registerVisitorForTour(1, 1);
    museum.registerVisitorForTour(2, 1);
    museum.registerVisitorForTour(3, 2);
    museum.registerVisitorForTour(4, 3);
    museum.registerVisitorForTour(5, tour4);
    
    std::cout << "Тестові дані успішно завантажено!" << std::endl;
    std::cout << "  - Залів: " << museum.getAllHalls().size() << std::endl;
    std::cout << "  - Експонатів: " << museum.getAllExhibits().size() << std::endl;
    std::cout << "  - Відвідувачів: " << museum.getAllVisitors().size() << std::endl;
    std::cout << "  - Екскурсій: " << museum.getAllTours().size() << std::endl;
}

/**
 * @brief Налаштовує REST API маршрути
 */
void setupRoutes(HttpServer& server, Museum& museum) {
    
    // ========== ЗАГАЛЬНА ІНФОРМАЦІЯ ==========
    
    server.get("/api/museum", [&museum](const HttpRequest&, HttpResponse& res) {
        res.setJson(museum.toJson());
    });
    
    server.get("/api/statistics", [&museum](const HttpRequest&, HttpResponse& res) {
        res.setJson(museum.getStatisticsJson());
    });
    
    // ========== ЕКСПОНАТИ ==========
    
    // Отримати всі експонати
    server.get("/api/exhibits", [&museum](const HttpRequest& req, HttpResponse& res) {
        auto exhibits = museum.getAllExhibits();
        
        // Фільтрація за категорією
        std::string category = req.getQueryParam("category");
        if (!category.empty()) {
            ExhibitCategory cat = stringToCategory(category);
            std::vector<std::shared_ptr<Exhibit>> filtered;
            for (const auto& e : exhibits) {
                if (e->getCategory() == cat) {
                    filtered.push_back(e);
                }
            }
            exhibits = filtered;
        }
        
        // Фільтрація за залом
        std::string hallIdStr = req.getQueryParam("hallId");
        if (!hallIdStr.empty()) {
            int hallId = std::stoi(hallIdStr);
            std::vector<std::shared_ptr<Exhibit>> filtered;
            for (const auto& e : exhibits) {
                if (e->getHallId() == hallId) {
                    filtered.push_back(e);
                }
            }
            exhibits = filtered;
        }
        
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < exhibits.size(); ++i) {
            if (i > 0) oss << ",";
            oss << exhibits[i]->toJson();
        }
        oss << "]";
        res.setJson(oss.str());
    });
    
    // Отримати експонат за ID
    server.get("/api/exhibits/get", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID експонату");
            return;
        }
        
        int id = std::stoi(idStr);
        auto exhibit = museum.getExhibit(id);
        
        if (exhibit) {
            res.setJson(exhibit->toJson());
        } else {
            res.setError(404, "Експонат не знайдено");
        }
    });
    
    // Створити експонат
    server.post("/api/exhibits", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        std::string author = JsonParser::getString(req.body, "author");
        int creationYear = JsonParser::getInt(req.body, "creationYear");
        std::string categoryStr = JsonParser::getString(req.body, "category");
        double value = JsonParser::getDouble(req.body, "value");
        
        if (name.empty()) {
            res.setError(400, "Назва експонату обов'язкова");
            return;
        }
        
        ExhibitCategory category = stringToCategory(categoryStr);
        
        try {
            int id = museum.createExhibit(name, description, author, creationYear, category, value);
            
            // Призначаємо до залу якщо вказано
            if (JsonParser::hasKey(req.body, "hallId")) {
                int hallId = JsonParser::getInt(req.body, "hallId");
                if (hallId > 0) {
                    museum.assignExhibitToHall(id, hallId);
                }
            }
            
            auto exhibit = museum.getExhibit(id);
            res.setJson(exhibit->toJson());
        } catch (const std::exception& e) {
            res.setError(400, e.what());
        }
    });
    
    // Оновити експонат
    server.put("/api/exhibits", [&museum](const HttpRequest& req, HttpResponse& res) {
        int id = JsonParser::getInt(req.body, "id");
        if (id <= 0) {
            res.setError(400, "Невалідний ID");
            return;
        }
        
        auto exhibit = museum.getExhibit(id);
        if (!exhibit) {
            res.setError(404, "Експонат не знайдено");
            return;
        }
        
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        std::string author = JsonParser::getString(req.body, "author");
        int creationYear = JsonParser::getInt(req.body, "creationYear");
        std::string categoryStr = JsonParser::getString(req.body, "category");
        double value = JsonParser::getDouble(req.body, "value");
        
        ExhibitCategory category = stringToCategory(categoryStr);
        
        museum.updateExhibit(id, name, description, author, creationYear, category, value);
        
        // Оновлюємо зал якщо вказано
        if (JsonParser::hasKey(req.body, "hallId")) {
            int hallId = JsonParser::getInt(req.body, "hallId");
            if (hallId > 0) {
                museum.assignExhibitToHall(id, hallId);
            } else {
                museum.removeExhibitFromHall(id);
            }
        }
        
        exhibit = museum.getExhibit(id);
        res.setJson(exhibit->toJson());
    });
    
    // Видалити експонат
    server.del("/api/exhibits", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID експонату");
            return;
        }
        
        int id = std::stoi(idStr);
        if (museum.removeExhibit(id)) {
            res.setJson("{\"success\":true,\"message\":\"Експонат видалено\"}");
        } else {
            res.setError(404, "Експонат не знайдено");
        }
    });
    
    // ========== ЗАЛИ ==========
    
    // Отримати всі зали
    server.get("/api/halls", [&museum](const HttpRequest&, HttpResponse& res) {
        auto halls = museum.getAllHalls();
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < halls.size(); ++i) {
            if (i > 0) oss << ",";
            oss << halls[i]->toJson();
        }
        oss << "]";
        res.setJson(oss.str());
    });
    
    // Отримати зал за ID
    server.get("/api/halls/get", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID залу");
            return;
        }
        
        int id = std::stoi(idStr);
        auto hall = museum.getHall(id);
        
        if (hall) {
            res.setJson(hall->toJson());
        } else {
            res.setError(404, "Зал не знайдено");
        }
    });
    
    // Створити зал
    server.post("/api/halls", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        int floor = JsonParser::getInt(req.body, "floor");
        int capacity = JsonParser::getInt(req.body, "capacity");
        std::string typeStr = JsonParser::getString(req.body, "type");
        double area = JsonParser::getDouble(req.body, "area");
        
        if (name.empty()) {
            res.setError(400, "Назва залу обов'язкова");
            return;
        }
        
        if (floor <= 0) floor = 1;
        if (capacity <= 0) capacity = 50;
        if (area <= 0) area = 100.0;
        
        HallType type = stringToHallType(typeStr);
        
        try {
            int id = museum.createHall(name, description, floor, capacity, type, area);
            auto hall = museum.getHall(id);
            res.setJson(hall->toJson());
        } catch (const std::exception& e) {
            res.setError(400, e.what());
        }
    });
    
    // Оновити зал
    server.put("/api/halls", [&museum](const HttpRequest& req, HttpResponse& res) {
        int id = JsonParser::getInt(req.body, "id");
        if (id <= 0) {
            res.setError(400, "Невалідний ID");
            return;
        }
        
        auto hall = museum.getHall(id);
        if (!hall) {
            res.setError(404, "Зал не знайдено");
            return;
        }
        
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        int floor = JsonParser::getInt(req.body, "floor");
        int capacity = JsonParser::getInt(req.body, "capacity");
        std::string typeStr = JsonParser::getString(req.body, "type");
        double area = JsonParser::getDouble(req.body, "area");
        bool isOpen = JsonParser::getBool(req.body, "isOpen");
        
        HallType type = stringToHallType(typeStr);
        
        museum.updateHall(id, name, description, floor, capacity, type, area, isOpen);
        
        hall = museum.getHall(id);
        res.setJson(hall->toJson());
    });
    
    // Видалити зал
    server.del("/api/halls", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID залу");
            return;
        }
        
        int id = std::stoi(idStr);
        if (museum.removeHall(id)) {
            res.setJson("{\"success\":true,\"message\":\"Зал видалено\"}");
        } else {
            res.setError(404, "Зал не знайдено");
        }
    });
    
    // ========== ВІДВІДУВАЧІ ==========
    
    // Отримати всіх відвідувачів
    server.get("/api/visitors", [&museum](const HttpRequest&, HttpResponse& res) {
        auto visitors = museum.getAllVisitors();
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < visitors.size(); ++i) {
            if (i > 0) oss << ",";
            oss << visitors[i]->toJson();
        }
        oss << "]";
        res.setJson(oss.str());
    });
    
    // Отримати відвідувача за ID
    server.get("/api/visitors/get", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID відвідувача");
            return;
        }
        
        int id = std::stoi(idStr);
        auto visitor = museum.getVisitor(id);
        
        if (visitor) {
            res.setJson(visitor->toJson());
        } else {
            res.setError(404, "Відвідувача не знайдено");
        }
    });
    
    // Створити відвідувача
    server.post("/api/visitors", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string name = JsonParser::getString(req.body, "name");
        std::string email = JsonParser::getString(req.body, "email");
        std::string phone = JsonParser::getString(req.body, "phone");
        std::string typeStr = JsonParser::getString(req.body, "type");
        
        if (name.empty() || email.empty()) {
            res.setError(400, "Ім'я та email обов'язкові");
            return;
        }
        
        VisitorType type = stringToVisitorType(typeStr);
        
        try {
            int id = museum.createVisitor(name, email, phone, type);
            auto visitor = museum.getVisitor(id);
            res.setJson(visitor->toJson());
        } catch (const std::exception& e) {
            res.setError(400, e.what());
        }
    });
    
    // Оновити відвідувача
    server.put("/api/visitors", [&museum](const HttpRequest& req, HttpResponse& res) {
        int id = JsonParser::getInt(req.body, "id");
        if (id <= 0) {
            res.setError(400, "Невалідний ID");
            return;
        }
        
        auto visitor = museum.getVisitor(id);
        if (!visitor) {
            res.setError(404, "Відвідувача не знайдено");
            return;
        }
        
        std::string name = JsonParser::getString(req.body, "name");
        std::string email = JsonParser::getString(req.body, "email");
        std::string phone = JsonParser::getString(req.body, "phone");
        std::string typeStr = JsonParser::getString(req.body, "type");
        
        VisitorType type = stringToVisitorType(typeStr);
        
        museum.updateVisitor(id, name, email, phone, type);
        
        visitor = museum.getVisitor(id);
        res.setJson(visitor->toJson());
    });
    
    // Видалити відвідувача
    server.del("/api/visitors", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID відвідувача");
            return;
        }
        
        int id = std::stoi(idStr);
        if (museum.removeVisitor(id)) {
            res.setJson("{\"success\":true,\"message\":\"Відвідувача видалено\"}");
        } else {
            res.setError(404, "Відвідувача не знайдено");
        }
    });
    
    // ========== ЕКСКУРСІЇ ==========
    
    // Отримати всі екскурсії
    server.get("/api/tours", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string activeOnly = req.getQueryParam("active");
        
        std::vector<std::shared_ptr<Tour>> tours;
        if (activeOnly == "true") {
            tours = museum.getActiveTours();
        } else {
            tours = museum.getAllTours();
        }
        
        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < tours.size(); ++i) {
            if (i > 0) oss << ",";
            oss << tours[i]->toJson();
        }
        oss << "]";
        res.setJson(oss.str());
    });
    
    // Отримати екскурсію за ID
    server.get("/api/tours/get", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID екскурсії");
            return;
        }
        
        int id = std::stoi(idStr);
        auto tour = museum.getTour(id);
        
        if (tour) {
            res.setJson(tour->toJson());
        } else {
            res.setError(404, "Екскурсію не знайдено");
        }
    });
    
    // Створити екскурсію
    server.post("/api/tours", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        std::string guide = JsonParser::getString(req.body, "guide");
        std::string dateTime = JsonParser::getString(req.body, "dateTime");
        int duration = JsonParser::getInt(req.body, "duration");
        double price = JsonParser::getDouble(req.body, "price");
        int maxParticipants = JsonParser::getInt(req.body, "maxParticipants");
        std::vector<int> hallIds = JsonParser::getIntArray(req.body, "hallIds");
        
        if (name.empty() || guide.empty()) {
            res.setError(400, "Назва та екскурсовод обов'язкові");
            return;
        }
        
        if (duration <= 0) duration = 60;
        if (maxParticipants <= 0) maxParticipants = 20;
        
        try {
            int id = museum.organizeTour(name, description, guide, dateTime,
                                         duration, price, maxParticipants, hallIds);
            auto tour = museum.getTour(id);
            res.setJson(tour->toJson());
        } catch (const std::exception& e) {
            res.setError(400, e.what());
        }
    });
    
    // Оновити екскурсію
    server.put("/api/tours", [&museum](const HttpRequest& req, HttpResponse& res) {
        int id = JsonParser::getInt(req.body, "id");
        if (id <= 0) {
            res.setError(400, "Невалідний ID");
            return;
        }
        
        auto tour = museum.getTour(id);
        if (!tour) {
            res.setError(404, "Екскурсію не знайдено");
            return;
        }
        
        std::string name = JsonParser::getString(req.body, "name");
        std::string description = JsonParser::getString(req.body, "description");
        std::string guide = JsonParser::getString(req.body, "guide");
        std::string dateTime = JsonParser::getString(req.body, "dateTime");
        int duration = JsonParser::getInt(req.body, "duration");
        double price = JsonParser::getDouble(req.body, "price");
        int maxParticipants = JsonParser::getInt(req.body, "maxParticipants");
        
        museum.updateTour(id, name, description, guide, dateTime, duration, price, maxParticipants);
        
        // Оновлюємо зали якщо вказано
        if (JsonParser::hasKey(req.body, "hallIds")) {
            std::vector<int> hallIds = JsonParser::getIntArray(req.body, "hallIds");
            // Очищаємо старі зали
            for (int hallId : tour->getHallIds()) {
                tour->removeHall(hallId);
            }
            // Додаємо нові
            for (int hallId : hallIds) {
                museum.addHallToTour(id, hallId);
            }
        }
        
        // Оновлюємо статус якщо вказано
        if (JsonParser::hasKey(req.body, "status")) {
            std::string statusStr = JsonParser::getString(req.body, "status");
            tour->setStatus(stringToTourStatus(statusStr));
        }
        
        tour = museum.getTour(id);
        res.setJson(tour->toJson());
    });
    
    // Видалити екскурсію
    server.del("/api/tours", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::string idStr = req.getQueryParam("id");
        if (idStr.empty()) {
            res.setError(400, "Не вказано ID екскурсії");
            return;
        }
        
        int id = std::stoi(idStr);
        if (museum.removeTour(id)) {
            res.setJson("{\"success\":true,\"message\":\"Екскурсію видалено\"}");
        } else {
            res.setError(404, "Екскурсію не знайдено");
        }
    });
    
    // Записати відвідувача на екскурсію
    server.post("/api/tours/register", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::cout << "DEBUG: /api/tours/register body: " << req.body << std::endl;
        int tourId = JsonParser::getInt(req.body, "tourId");
        int visitorId = JsonParser::getInt(req.body, "visitorId");
        
        if (tourId <= 0 || visitorId <= 0) {
            res.setError(400, "Невалідні ID");
            return;
        }
        
        if (museum.registerVisitorForTour(visitorId, tourId)) {
            res.setJson("{\"success\":true,\"message\":\"Відвідувача записано на екскурсію\"}");
        } else {
            res.setError(400, "Не вдалося записати на екскурсію");
        }
    });
    
    // Скасувати запис на екскурсію
    server.post("/api/tours/unregister", [&museum](const HttpRequest& req, HttpResponse& res) {
        std::cout << "DEBUG: /api/tours/unregister body: " << req.body << std::endl;
        int tourId = JsonParser::getInt(req.body, "tourId");
        int visitorId = JsonParser::getInt(req.body, "visitorId");
        
        if (tourId <= 0 || visitorId <= 0) {
            res.setError(400, "Невалідні ID");
            return;
        }
        
        if (museum.unregisterVisitorFromTour(visitorId, tourId)) {
            res.setJson("{\"success\":true,\"message\":\"Запис скасовано\"}");
        } else {
            res.setError(400, "Не вдалося скасувати запис");
        }
    });
    
    std::cout << "REST API маршрути налаштовано" << std::endl;
}

/**
 * @brief Головна функція
 */
int main(int argc, char* argv[]) {
    int port = 8080;
    
    // Парсинг аргументів командного рядка
    if (argc > 1) {
        try {
            port = std::stoi(argv[1]);
        } catch (...) {
            std::cerr << "Невалідний порт, використовується 8080" << std::endl;
        }
    }
    
    std::cout << "========================================" << std::endl;
    std::cout << "  Інформаційна система музею v1.0" << std::endl;
    std::cout << "  C++ Backend Server" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Створюємо музей
    Museum museum("Національний історичний музей України",
                  "м. Київ, вул. Володимирська, 2",
                  "10:00 - 18:00 (Пн - вихідний)");
    
    // Ініціалізуємо тестові дані
    initializeTestData(museum);
    
    // Створюємо HTTP сервер
    HttpServer server(port);
    globalServer = &server;
    
    // Налаштовуємо обробник сигналів
#ifdef _WIN32
    SetConsoleCtrlHandler(consoleHandler, TRUE);
    // Встановлення кодової сторінки для UTF-8 виводу
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#else
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);
#endif
    
    // Налаштовуємо маршрути
    setupRoutes(server, museum);
    
    std::cout << "========================================" << std::endl;
    std::cout << "Запуск сервера на порту " << port << "..." << std::endl;
    std::cout << "API доступний за адресою: http://localhost:" << port << "/api" << std::endl;
    std::cout << "Для зупинки натисніть Ctrl+C" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Запускаємо сервер
    if (!server.start()) {
        std::cerr << "Не вдалося запустити сервер!" << std::endl;
        return 1;
    }
    
    return 0;
}

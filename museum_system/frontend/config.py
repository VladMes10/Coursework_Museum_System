# -*- coding: utf-8 -*-
"""
Конфігурація системи
"""

# Бекенд - використовуємо 127.0.0.1 замість localhost для швидшого з'єднання
BACKEND_URL = "http://127.0.0.1:8080"
API_BASE_URL = f"{BACKEND_URL}/api"

# Flask
FLASK_HOST = "0.0.0.0"
FLASK_PORT = 5000
FRONTEND_PORT = 5000  # Аліас для сумісності
DEBUG_MODE = False  # Production mode
SECRET_KEY = "museum_secret_key_2025_secure"

# Таймаут запитів
REQUEST_TIMEOUT = 10  # Збільшено до 10 секунд для стабільного з'єднання

# Адмін (для простоти - статичні дані)
ADMIN_USERNAME = "admin"
ADMIN_PASSWORD = "admin123"

# Ціни квитків
TICKET_PRICES = {
    'regular': 150,
    'student': 75,
    'pensioner': 50,
    'child': 30,
    'vip': 300,
    'group': 100,  # за особу
    # uppercase версії для сумісності з API
    'REGULAR': 150,
    'STUDENT': 75,
    'PENSIONER': 50,
    'CHILD': 30,
    'VIP': 300,
    'GROUP': 100
}

# Категорії експонатів
EXHIBIT_CATEGORIES = [
    ('PAINTING', 'Живопис'),
    ('SCULPTURE', 'Скульптура'),
    ('ARTIFACT', 'Артефакт'),
    ('DOCUMENT', 'Документ'),
    ('PHOTOGRAPH', 'Фотографія'),
    ('JEWELRY', 'Ювелірні вироби'),
    ('WEAPON', 'Зброя'),
    ('CLOTHING', 'Одяг'),
    ('OTHER', 'Інше')
]

# Типи залів
HALL_TYPES = [
    ('PERMANENT', 'Постійна експозиція'),
    ('TEMPORARY', 'Тимчасова виставка'),
    ('INTERACTIVE', 'Інтерактивний'),
    ('RESTORATION', 'Реставраційний')
]

# Типи відвідувачів
VISITOR_TYPES = [
    ('REGULAR', 'Звичайний'),
    ('STUDENT', 'Студент'),
    ('PENSIONER', 'Пенсіонер'),
    ('CHILD', 'Дитина'),
    ('VIP', 'VIP'),
    ('GROUP', 'Група')
]

# Статуси екскурсій
TOUR_STATUSES = [
    ('SCHEDULED', 'Заплановано'),
    ('IN_PROGRESS', 'Триває'),
    ('COMPLETED', 'Завершено'),
    ('CANCELLED', 'Скасовано')
]

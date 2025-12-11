# -*- coding: utf-8 -*-
"""
Допоміжні функції
"""

from config import EXHIBIT_CATEGORIES, HALL_TYPES, VISITOR_TYPES, TOUR_STATUSES, TICKET_PRICES
from datetime import datetime


def get_category_name(code: str) -> str:
    for c, name in EXHIBIT_CATEGORIES:
        if c == code:
            return name
    return code


def get_hall_type_name(code: str) -> str:
    for c, name in HALL_TYPES:
        if c == code:
            return name
    return code


def get_visitor_type_name(code: str) -> str:
    for c, name in VISITOR_TYPES:
        if c == code:
            return name
    return code


def get_tour_status_name(code: str) -> str:
    for c, name in TOUR_STATUSES:
        if c == code:
            return name
    return code


def get_ticket_price(visitor_type: str) -> int:
    return TICKET_PRICES.get(visitor_type.lower(), TICKET_PRICES['regular'])


def format_price(price: float) -> str:
    if price == 0:
        return "Безкоштовно"
    return f"{price:,.0f} грн".replace(",", " ")


def format_duration(minutes: int) -> str:
    if minutes < 60:
        return f"{minutes} хв"
    hours = minutes // 60
    mins = minutes % 60
    if mins == 0:
        return f"{hours} год"
    return f"{hours} год {mins} хв"


def format_datetime(dt_str: str) -> str:
    try:
        dt = datetime.strptime(dt_str, "%Y-%m-%d %H:%M")
        return dt.strftime("%d.%m.%Y о %H:%M")
    except:
        return dt_str


def enrich_exhibit(exhibit: dict) -> dict:
    # Нормалізуємо category до нижнього регістру
    if exhibit.get('category'):
        exhibit['category'] = exhibit['category'].lower()
    exhibit['categoryName'] = get_category_name(exhibit.get('category', ''))
    if exhibit.get('value'):
        exhibit['valueFormatted'] = format_price(exhibit['value'])
    return exhibit


def enrich_hall(hall: dict) -> dict:
    # Нормалізуємо type до нижнього регістру
    if hall.get('type'):
        hall['type'] = hall['type'].lower()
    hall['typeName'] = get_hall_type_name(hall.get('type', ''))
    return hall


def enrich_visitor(visitor: dict) -> dict:
    visitor['typeName'] = get_visitor_type_name(visitor.get('type', ''))
    visitor['ticketPrice'] = get_ticket_price(visitor.get('type', 'regular'))
    return visitor


def enrich_tour(tour: dict) -> dict:
    tour['statusName'] = get_tour_status_name(tour.get('status', ''))
    tour['durationFormatted'] = format_duration(tour.get('duration', 0))
    tour['priceFormatted'] = format_price(tour.get('price', 0))
    if tour.get('dateTime'):
        tour['dateTimeFormatted'] = format_datetime(tour['dateTime'])
    return tour

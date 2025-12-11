# -*- coding: utf-8 -*-
"""
Маршрути для роботи з залами
"""

from flask import Blueprint, render_template, request, redirect, url_for, flash
from api_client import hall_api, exhibit_api
from utils import enrich_hall, enrich_exhibit
from config import HALL_TYPES

halls_bp = Blueprint('halls', __name__, url_prefix='/halls')


@halls_bp.route('/')
def list_halls():
    """Список всіх залів"""
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    all_exhibits = exhibit_api.get_all()
    
    # Підрахунок експонатів для кожного залу
    for hall in halls:
        hall['exhibitCount'] = len([e for e in all_exhibits if e.get('hallId') == hall.get('id')])
    
    # Сортування за назвою
    halls = sorted(halls, key=lambda x: x.get('name', ''))
    
    # Підрахунок загальної кількості
    total_count = len(halls)
    total_exhibits = len(all_exhibits)
    
    # Унікальні поверхи
    floors = len(set(h.get('floor', 1) for h in halls)) if halls else 0
    
    return render_template('halls/list.html', halls=halls, total_count=total_count, total_exhibits=total_exhibits, floors=floors)


@halls_bp.route('/<int:hall_id>')
def hall_detail(hall_id):
    """Детальна інформація про зал"""
    hall = hall_api.get_by_id(hall_id)
    if not hall:
        flash('Зал не знайдено', 'error')
        return redirect(url_for('halls.list_halls'))
    
    hall = enrich_hall(hall)
    
    exhibits = [enrich_exhibit(e) for e in exhibit_api.get_by_hall(hall_id)]
    
    return render_template('halls/detail.html', hall=hall, exhibits=exhibits)


@halls_bp.route('/create', methods=['GET', 'POST'])
def create_hall():
    """Створення нового залу"""
    if request.method == 'POST':
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'type': int(request.form.get('type', 0)),
            'floor': int(request.form.get('floor', 1)),
            'area': float(request.form.get('area', 0)),
            'capacity': int(request.form.get('capacity', 50)),
            'isOpen': request.form.get('isOpen') == 'on'
        }
        
        result = hall_api.create(data)
        if result:
            flash('Зал успішно створено!', 'success')
            return redirect(url_for('halls.list_halls'))
        else:
            flash('Помилка створення залу', 'error')
    
    return render_template(
        'halls/form.html',
        action='create',
        hall=None,
        hall_types=HALL_TYPES
    )


@halls_bp.route('/<int:hall_id>/edit', methods=['GET', 'POST'])
def edit_hall(hall_id):
    """Редагування залу"""
    hall = hall_api.get_by_id(hall_id)
    if not hall:
        flash('Зал не знайдено', 'error')
        return redirect(url_for('halls.list_halls'))
    
    if request.method == 'POST':
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'type': int(request.form.get('type', 0)),
            'floor': int(request.form.get('floor', 1)),
            'area': float(request.form.get('area', 0)),
            'capacity': int(request.form.get('capacity', 50)),
            'isOpen': request.form.get('isOpen') == 'on'
        }
        
        result = hall_api.update(hall_id, data)
        if result:
            flash('Зал успішно оновлено!', 'success')
            return redirect(url_for('halls.hall_detail', hall_id=hall_id))
        else:
            flash('Помилка оновлення залу', 'error')
    
    return render_template(
        'halls/form.html',
        action='edit',
        hall=hall,
        hall_types=HALL_TYPES
    )


@halls_bp.route('/<int:hall_id>/delete', methods=['POST'])
def delete_hall(hall_id):
    """Видалення залу"""
    if hall_api.delete(hall_id):
        flash('Зал успішно видалено!', 'success')
    else:
        flash('Помилка видалення залу', 'error')
    return redirect(url_for('halls.list_halls'))

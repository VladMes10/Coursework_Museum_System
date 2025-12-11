# -*- coding: utf-8 -*-
"""
Маршрути для роботи з експонатами
"""

from flask import Blueprint, render_template, request, redirect, url_for, flash
from api_client import exhibit_api, hall_api
from utils import enrich_exhibit, enrich_hall
from config import EXHIBIT_TYPES

exhibits_bp = Blueprint('exhibits', __name__, url_prefix='/exhibits')


@exhibits_bp.route('/')
def list_exhibits():
    """Список всіх експонатів"""
    exhibits = [enrich_exhibit(e) for e in exhibit_api.get_all()]
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    
    # Сортування за назвою
    exhibits = sorted(exhibits, key=lambda x: x.get('name', ''))
    
    # Підрахунок кількості
    total_count = len(exhibits)
    
    return render_template('exhibits/list.html', exhibits=exhibits, halls=halls, total_count=total_count)


@exhibits_bp.route('/<int:exhibit_id>')
def exhibit_detail(exhibit_id):
    """Детальна інформація про експонат"""
    exhibit = exhibit_api.get_by_id(exhibit_id)
    if not exhibit:
        flash('Експонат не знайдено', 'error')
        return redirect(url_for('exhibits.list_exhibits'))
    
    exhibit = enrich_exhibit(exhibit)
    
    hall = None
    if exhibit.get('hallId'):
        hall = hall_api.get_by_id(exhibit['hallId'])
        if hall:
            hall = enrich_hall(hall)
    
    return render_template('exhibits/detail.html', exhibit=exhibit, hall=hall)


@exhibits_bp.route('/create', methods=['GET', 'POST'])
def create_exhibit():
    """Створення нового експоната"""
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    
    if request.method == 'POST':
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'type': int(request.form.get('type', 0)),
            'creationYear': int(request.form.get('year', 0)),
            'author': request.form.get('author', ''),
            'hallId': int(request.form.get('hallId', 0)) or None,
            'value': float(request.form.get('value', 0)),
            'category': request.form.get('category', ''),
            'acquisitionDate': request.form.get('acquisitionDate', ''),
            'imageUrl': request.form.get('imageUrl', '')
        }
        
        result = exhibit_api.create(data)
        if result:
            flash('Експонат успішно створено!', 'success')
            return redirect(url_for('exhibits.list_exhibits'))
        else:
            flash('Помилка створення експоната', 'error')
    
    return render_template(
        'exhibits/form.html',
        action='create',
        exhibit=None,
        halls=halls,
        exhibit_types=EXHIBIT_TYPES
    )


@exhibits_bp.route('/<int:exhibit_id>/edit', methods=['GET', 'POST'])
def edit_exhibit(exhibit_id):
    """Редагування експоната"""
    exhibit = exhibit_api.get_by_id(exhibit_id)
    if not exhibit:
        flash('Експонат не знайдено', 'error')
        return redirect(url_for('exhibits.list_exhibits'))
    
    halls = [enrich_hall(h) for h in hall_api.get_all()]
    
    if request.method == 'POST':
        data = {
            'name': request.form.get('name'),
            'description': request.form.get('description', ''),
            'type': int(request.form.get('type', 0)),
            'creationYear': int(request.form.get('year', 0)),
            'author': request.form.get('author', ''),
            'hallId': int(request.form.get('hallId', 0)) or None,
            'value': float(request.form.get('value', 0)),
            'category': request.form.get('category', ''),
            'acquisitionDate': request.form.get('acquisitionDate', ''),
            'imageUrl': request.form.get('imageUrl', '')
        }
        
        result = exhibit_api.update(exhibit_id, data)
        if result:
            flash('Експонат успішно оновлено!', 'success')
            return redirect(url_for('exhibits.exhibit_detail', exhibit_id=exhibit_id))
        else:
            flash('Помилка оновлення експоната', 'error')
    
    return render_template(
        'exhibits/form.html',
        action='edit',
        exhibit=exhibit,
        halls=halls,
        exhibit_types=EXHIBIT_TYPES
    )


@exhibits_bp.route('/<int:exhibit_id>/delete', methods=['POST'])
def delete_exhibit(exhibit_id):
    """Видалення експоната"""
    if exhibit_api.delete(exhibit_id):
        flash('Експонат успішно видалено!', 'success')
    else:
        flash('Помилка видалення експоната', 'error')
    return redirect(url_for('exhibits.list_exhibits'))

# -*- coding: utf-8 -*-
"""
Маршрути для роботи з відвідувачами
"""

from flask import Blueprint, render_template, request, redirect, url_for, flash
from api_client import visitor_api
from utils import enrich_visitor
from config import VISITOR_TYPES

visitors_bp = Blueprint('visitors', __name__, url_prefix='/visitors')


@visitors_bp.route('/')
def list_visitors():
    """Список всіх відвідувачів"""
    visitors = [enrich_visitor(v) for v in visitor_api.get_all()]
    
    # Сортування за ім'ям
    visitors = sorted(visitors, key=lambda x: x.get('name', ''))
    
    # Підрахунок кількості
    total_count = len(visitors)
    
    return render_template('visitors/list.html', visitors=visitors, total_count=total_count)


@visitors_bp.route('/<int:visitor_id>')
def visitor_detail(visitor_id):
    """Детальна інформація про відвідувача"""
    visitor = visitor_api.get_by_id(visitor_id)
    if not visitor:
        flash('Відвідувача не знайдено', 'error')
        return redirect(url_for('visitors.list_visitors'))
    
    visitor = enrich_visitor(visitor)
    return render_template('visitors/detail.html', visitor=visitor)


@visitors_bp.route('/create', methods=['GET', 'POST'])
def create_visitor():
    """Створення нового відвідувача"""
    if request.method == 'POST':
        visitor_type = request.form.get('visitorType', 'REGULAR')
        
        # Маппінг з UI типів на типи API
        type_mapping = {
            'individual': 'REGULAR',
            'group': 'GROUP',
            'vip': 'VIP',
            'student': 'STUDENT',
            'pensioner': 'PENSIONER',
            'child': 'CHILD'
        }
        api_type = type_mapping.get(visitor_type.lower(), 'REGULAR')
        
        data = {
            'name': request.form.get('name'),
            'email': request.form.get('email', ''),
            'phone': request.form.get('phone', ''),
            'type': api_type
        }
        
        if api_type == 'GROUP':
            data['groupSize'] = int(request.form.get('groupSize', 1))
            data['organizationName'] = request.form.get('organizationName', '')
        elif api_type == 'VIP':
            data['membershipLevel'] = request.form.get('membershipLevel', 'gold')
        
        result = visitor_api.create(data)
        if result:
            flash('Відвідувача успішно зареєстровано!', 'success')
            return redirect(url_for('visitors.list_visitors'))
        else:
            flash('Помилка реєстрації відвідувача', 'error')
    
    return render_template(
        'visitors/form.html',
        action='create',
        visitor=None,
        visitor_types=VISITOR_TYPES
    )


@visitors_bp.route('/<int:visitor_id>/edit', methods=['GET', 'POST'])
def edit_visitor(visitor_id):
    """Редагування відвідувача"""
    visitor = visitor_api.get_by_id(visitor_id)
    if not visitor:
        flash('Відвідувача не знайдено', 'error')
        return redirect(url_for('visitors.list_visitors'))
    
    if request.method == 'POST':
        visitor_type = request.form.get('visitorType', visitor.get('type', 'individual'))
        
        # Маппінг з UI типів на типи API
        type_mapping = {
            'individual': 'REGULAR',
            'group': 'GROUP',
            'vip': 'VIP',
            'student': 'STUDENT',
            'pensioner': 'PENSIONER',
            'child': 'CHILD'
        }
        api_type = type_mapping.get(visitor_type.lower(), 'REGULAR')
        
        data = {
            'name': request.form.get('name'),
            'email': request.form.get('email', ''),
            'phone': request.form.get('phone', ''),
            'type': api_type
        }
        
        if api_type == 'GROUP':
            data['groupSize'] = int(request.form.get('groupSize', 1))
            data['organizationName'] = request.form.get('organizationName', '')
        elif api_type == 'VIP':
            data['membershipLevel'] = request.form.get('membershipLevel', 'gold')
        
        result = visitor_api.update(visitor_id, data)
        if result:
            flash('Дані відвідувача оновлено!', 'success')
            return redirect(url_for('visitors.visitor_detail', visitor_id=visitor_id))
        else:
            flash('Помилка оновлення даних', 'error')
    
    return render_template(
        'visitors/form.html',
        action='edit',
        visitor=visitor,
        visitor_types=VISITOR_TYPES
    )


@visitors_bp.route('/<int:visitor_id>/delete', methods=['POST'])
def delete_visitor(visitor_id):
    """Видалення відвідувача"""
    if visitor_api.delete(visitor_id):
        flash('Відвідувача видалено!', 'success')
    else:
        flash('Помилка видалення', 'error')
    return redirect(url_for('visitors.list_visitors'))
